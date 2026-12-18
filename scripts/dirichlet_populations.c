/*
 * dirichlet_populations.c — single-pass absolute-phase computation of the
 * signed terminal populations for synchronized Collatz dynamics.
 *
 * For N up to the given limit, computes exactly:
 *   tau(n)   = steps for the unaccelerated Collatz map T to first reach {1,2,4}
 *   K(N)     = max_{n<=N} tau(n), and the n attaining it
 *   A,B,C    = sums of (-1)^(n-1) over n<=N grouped by T^{K(N)}(n) in {1,2,4}
 * plus the same populations normalized to the first click >= K(N) divisible
 * by 3, the unsigned populations, and the running closest approach of the
 * three logarithmic zero coordinates sigma_j = log2|cyclic ratio| to 1/2,
 * tracked at every even population size with exact integer screening.
 *
 * Method (per the optimization design reviewed 2026-12-18):
 *   - Absolute phase: with cycle order cyc = [1,4,2] and p(v) the index of
 *     the terminal value v in cyc, each n contributes to counter
 *     q(n) = (p(T^{tau(n)}(n)) - tau(n)) mod 3.  The terminal value at any
 *     click k >= tau(n) is cyc[(q(n)+k) mod 3], so populations at the first
 *     stabilized click K(N) (or any later click) are a rotation of the
 *     three counters — no second pass and no knowledge of K(N) in advance.
 *   - Trajectories: runs of even steps are stripped with count-trailing-
 *     zeros (powers of two stop at 4, never pass through the terminal set),
 *     each odd step is fused with the forced halving that follows, and
 *     stopping time + terminal phase are memoized for odd integers in a
 *     packed 16-bit cache (steps<<2 | phase; steps > 16383 not cached).
 *   - Overflow of 3x+1 in uint64 is checked explicitly and aborts the run.
 *   - State is checkpointed atomically (tmp file + rename) every block;
 *     --resume continues from the last completed block.  The cache is not
 *     saved; losing it costs speed, not correctness.
 *
 * Build: gcc -O3 -march=native -o dirichlet_populations dirichlet_populations.c -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

static const int CYC[3] = {1, 4, 2}; /* cycle order: T(CYC[i]) = CYC[(i+1)%3] */

static int phase_of(int v) { return v == 1 ? 0 : (v == 4 ? 1 : 2); }

/* ---------------- cache ---------------- */
static uint16_t *cache = NULL;      /* index: odd x >> 1, for x < cache_lim */
static uint64_t cache_lim = 0;
#define CACHE_UNKNOWN 0xFFFFu

/* ---------------- state ---------------- */
typedef struct {
    uint64_t magic;          /* 0x444952504F5031 "DIRPOP1" */
    uint64_t limit;
    uint64_t next_n;         /* first n not yet processed */
    int64_t  signed_cnt[3];  /* by absolute phase q */
    uint64_t unsigned_cnt[3];
    uint32_t K;
    uint64_t argmax;
    /* proximity record: best (smallest) M = max(r^2/2, 2/r^2) as P/Q */
    unsigned __int128 bestP, bestQ;
    uint64_t best_m;         /* population size at record */
    int32_t  best_j;         /* phase 0,1,2 or -1 if none */
    int64_t  bestA, bestB, bestC;
    uint64_t checksum;
} State;

static uint64_t fnv(const void *buf, size_t len, uint64_t h) {
    const unsigned char *p = (const unsigned char *)buf;
    for (size_t i = 0; i < len; i++) { h ^= p[i]; h *= 1099511628211ULL; }
    return h;
}

static int state_save(const char *path, const State *st) {
    char tmp[4096];
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    State out = *st;
    out.checksum = 0;
    out.checksum = fnv(&out, sizeof out, 1469598103934665603ULL);
    FILE *f = fopen(tmp, "wb");
    if (!f) return -1;
    fwrite(&out, sizeof out, 1, f);
    fflush(f);
    fclose(f);
    rename(tmp, path);
    return 0;
}

static int state_load(const char *path, State *st) {
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    State in;
    if (fread(&in, sizeof in, 1, f) != 1) { fclose(f); return -1; }
    fclose(f);
    uint64_t want = in.checksum;
    in.checksum = 0;
    if (fnv(&in, sizeof in, 1469598103934665603ULL) != want) return -1;
    if (in.magic != 0x444952504F5031ULL) return -1;
    *st = in;
    return 0;
}

/* ---------------- exact compare of P1/Q1 vs P2/Q2 (P,Q < 2^68) ----------
 * Splits each operand into 36-bit limbs; returns -1, 0, 1. */
static int cmp_frac(unsigned __int128 P1, unsigned __int128 Q1,
                    unsigned __int128 P2, unsigned __int128 Q2) {
    /* compare P1*Q2 vs P2*Q1, each < 2^136 */
    unsigned __int128 a = P1, b = Q2, c = P2, d = Q1;
    uint64_t a1 = (uint64_t)(a >> 36), a0 = (uint64_t)a & 0xFFFFFFFFFULL;
    uint64_t b1 = (uint64_t)(b >> 36), b0 = (uint64_t)b & 0xFFFFFFFFFULL;
    uint64_t c1 = (uint64_t)(c >> 36), c0 = (uint64_t)c & 0xFFFFFFFFFULL;
    uint64_t d1 = (uint64_t)(d >> 36), d0 = (uint64_t)d & 0xFFFFFFFFFULL;
    /* product X = x1*y1 * 2^72 + (x1*y0 + x0*y1) * 2^36 + x0*y0, kept as
       (hi, lo) with lo < 2^72 represented in __int128 and hi the rest. */
    unsigned __int128 ab_hi = (unsigned __int128)a1 * b1;
    unsigned __int128 ab_mid = (unsigned __int128)a1 * b0 + (unsigned __int128)a0 * b1;
    unsigned __int128 ab_lo = (unsigned __int128)a0 * b0;
    unsigned __int128 cd_hi = (unsigned __int128)c1 * d1;
    unsigned __int128 cd_mid = (unsigned __int128)c1 * d0 + (unsigned __int128)c0 * d1;
    unsigned __int128 cd_lo = (unsigned __int128)c0 * d0;
    /* fold mid and lo into (hi, lo72): value = hi*2^72 + mid*2^36 + lo */
    unsigned __int128 ab_lo72 = ab_lo + ((ab_mid & 0xFFFFFFFFFULL) << 36);
    unsigned __int128 ab_hi2 = ab_hi + (ab_mid >> 36) + (ab_lo72 >> 72);
    ab_lo72 &= (((unsigned __int128)1 << 72) - 1);
    unsigned __int128 cd_lo72 = cd_lo + ((cd_mid & 0xFFFFFFFFFULL) << 36);
    unsigned __int128 cd_hi2 = cd_hi + (cd_mid >> 36) + (cd_lo72 >> 72);
    cd_lo72 &= (((unsigned __int128)1 << 72) - 1);
    if (ab_hi2 != cd_hi2) return ab_hi2 < cd_hi2 ? -1 : 1;
    if (ab_lo72 != cd_lo72) return ab_lo72 < cd_lo72 ? -1 : 1;
    return 0;
}

/* ---------------- trajectory ---------------- */
#define PATH_MAX 16384
static uint64_t path_x[PATH_MAX];
static uint32_t path_d[PATH_MAX];

static unsigned ctz128(unsigned __int128 x) {
    uint64_t lo = (uint64_t)x;
    if (lo) return __builtin_ctzll(lo);
    return 64 + __builtin_ctzll((uint64_t)(x >> 64));
}

/* Trajectory values use unsigned __int128: the least integer whose
   Collatz trajectory exceeds 2^64 - 1 is n = 12327829503 (peak
   20722398914405051728, tau = 541), so 64-bit arithmetic first becomes
   insufficient inside the 20-billion range. 128 bits covers every
   excursion in the ranges computed here by an enormous margin; a
   defensive guard at 2^120 aborts rather than wrap. */
/* Returns tau(n); sets *q_out to the absolute phase. */
static uint32_t trajectory(uint64_t n, int *q_out, int fast) {
    unsigned __int128 x = n;
    uint32_t d = 0;
    int plen = 0;
    uint32_t tau_hit = 0;
    int p_hit = 0;
    for (;;) {
        if (x == 1) { p_hit = 0; break; }
        if (x == 4) { p_hit = 1; break; }
        if (x == 2) { p_hit = 2; break; }
        if (x & 1) {
            if (cache && x < cache_lim) {
                uint64_t x64 = (uint64_t)x;
                uint16_t e = cache[x64 >> 1];
                if (e != CACHE_UNKNOWN) {
                    tau_hit = e >> 2;
                    p_hit = e & 3;
                    break;
                }
                if (plen < PATH_MAX) { path_x[plen] = x64; path_d[plen] = d; plen++; }
            }
            if (x > (((unsigned __int128)1 << 120) - 1) / 3) {
                fprintf(stderr, "OVERFLOW (128-bit guard) at n=%llu\n",
                        (unsigned long long)n);
                exit(3);
            }
            x = 3 * x + 1;
            d++;
            if (!fast) continue;
            /* fused: the result is even; strip its factors of two */
            {
                unsigned sh = ctz128(x);
                if ((x >> sh) == 1) sh -= 2;      /* power of two: stop at 4 */
                x >>= sh;
                d += sh;
            }
            continue;
        } else {
            if (fast) {
                unsigned sh = ctz128(x);
                if ((x >> sh) == 1) sh -= 2;      /* power of two: stop at 4 */
                x >>= sh;
                d += sh;
            } else {
                x >>= 1;
                d++;
            }
        }
    }
    uint32_t tau = d + tau_hit;
    /* cache the odd values seen on the path (their terminal value is the
       same; their tau is tau minus the steps already taken to reach them) */
    for (int i = 0; i < plen; i++) {
        uint32_t t = tau - path_d[i];
        if (t <= 16383)
            cache[path_x[i] >> 1] = (uint16_t)((t << 2) | (unsigned)p_hit);
    }
    int q = (p_hit - (int)(tau % 3)) % 3;
    if (q < 0) q += 3;
    *q_out = q;
    return tau;
}

/* populations at click k from the absolute-phase counters */
static void populations_at(const State *st, uint64_t k,
                           int64_t s_out[3], uint64_t u_out[3]) {
    /* coefficient order: A = value 1 (cyc idx 0), B = value 2 (idx 2),
       C = value 4 (idx 1) */
    int r = (int)(k % 3);
    int qA = ((0 - r) % 3 + 3) % 3;
    int qB = ((2 - r) % 3 + 3) % 3;
    int qC = ((1 - r) % 3 + 3) % 3;
    s_out[0] = st->signed_cnt[qA];
    s_out[1] = st->signed_cnt[qB];
    s_out[2] = st->signed_cnt[qC];
    if (u_out) {
        u_out[0] = st->unsigned_cnt[qA];
        u_out[1] = st->unsigned_cnt[qB];
        u_out[2] = st->unsigned_cnt[qC];
    }
}

static void u128_str(unsigned __int128 v, char *buf) {
    char rev[48];
    int i = 0;
    if (v == 0) { strcpy(buf, "0"); return; }
    while (v) { rev[i++] = '0' + (int)(v % 10); v /= 10; }
    int j = 0;
    while (i) buf[j++] = rev[--i];
    buf[j] = 0;
}

/* proximity screening at even population m: ratios |C/A|, |A/B|, |B/C| */
static void proximity_update(State *st, uint64_t m) {
    int64_t s[3];
    populations_at(st, st->K, s, NULL);
    int64_t A = s[0], B = s[1], C = s[2];
    if (A == 0 || B == 0 || C == 0) return;
    int64_t num[3] = {C, A, B};
    int64_t den[3] = {A, B, C};
    for (int j = 0; j < 3; j++) {
        unsigned __int128 u = num[j] < 0 ? (unsigned __int128)(-(num[j] + 1)) + 1
                                         : (unsigned __int128)num[j];
        unsigned __int128 v = den[j] < 0 ? (unsigned __int128)(-(den[j] + 1)) + 1
                                         : (unsigned __int128)den[j];
        /* M = max(u^2/(2v^2), 2v^2/u^2) as exact fraction P/Q */
        unsigned __int128 u2 = u * u, v2 = v * v;
        unsigned __int128 P, Q;
        if (u2 >= 2 * v2) { P = u2;     Q = 2 * v2; }
        else              { P = 2 * v2; Q = u2;     }
        int take = 0;
        if (st->best_j < 0) take = 1;
        else {
            long double cand = (long double)P / (long double)Q;
            long double best = (long double)st->bestP / (long double)st->bestQ;
            if (cand < best * (1.0L - 1e-12L)) take = 1;
            else if (cand <= best * (1.0L + 1e-12L))
                take = cmp_frac(P, Q, st->bestP, st->bestQ) < 0;
        }
        if (take) {
            st->bestP = P; st->bestQ = Q;
            st->best_m = m; st->best_j = j;
            st->bestA = A; st->bestB = B; st->bestC = C;
        }
    }
}

static double now_s(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main(int argc, char **argv) {
    uint64_t limit = 10000000ULL;
    uint64_t block = 10000000ULL;
    uint64_t cache_mb = 250;
    int fast = 1, proximity = 1, fresh = 0;
    const char *dir = ".";
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--limit") && i + 1 < argc) limit = strtoull(argv[++i], 0, 10);
        else if (!strcmp(argv[i], "--block") && i + 1 < argc) block = strtoull(argv[++i], 0, 10);
        else if (!strcmp(argv[i], "--cache-mb") && i + 1 < argc) cache_mb = strtoull(argv[++i], 0, 10);
        else if (!strcmp(argv[i], "--dir") && i + 1 < argc) dir = argv[++i];
        else if (!strcmp(argv[i], "--plain")) fast = 0;
        else if (!strcmp(argv[i], "--no-proximity")) proximity = 0;
        else if (!strcmp(argv[i], "--fresh")) fresh = 1;
        else { fprintf(stderr, "unknown arg %s\n", argv[i]); return 2; }
    }

    if (cache_mb) {
        uint64_t entries = cache_mb * 1024ULL * 1024ULL / 2ULL;
        cache = malloc(entries * sizeof(uint16_t));
        if (!cache) { fprintf(stderr, "cache alloc failed\n"); return 2; }
        memset(cache, 0xFF, entries * sizeof(uint16_t));
        cache_lim = entries * 2;
    }

    char state_path[4096], ckpt_path[4096], prog_path[4096];
    snprintf(state_path, sizeof state_path, "%s/state.bin", dir);
    snprintf(ckpt_path, sizeof ckpt_path, "%s/checkpoints.txt", dir);
    snprintf(prog_path, sizeof prog_path, "%s/progress.json", dir);

    State st;
    memset(&st, 0, sizeof st);
    st.magic = 0x444952504F5031ULL;
    st.limit = limit;
    st.next_n = 1;
    st.best_j = -1;
    if (!fresh && state_load(state_path, &st) == 0) {
        if (st.limit != limit) {
            fprintf(stderr, "state limit %llu != requested %llu; use --fresh\n",
                    (unsigned long long)st.limit, (unsigned long long)limit);
            return 2;
        }
        fprintf(stderr, "resumed at n=%llu\n", (unsigned long long)st.next_n);
    }

    FILE *ck = fopen(ckpt_path, "a");
    if (!ck) { fprintf(stderr, "cannot open checkpoints file\n"); return 2; }

    double t0 = now_s();
    uint64_t n = st.next_n;
    while (n <= limit) {
        uint64_t block_end = n + block - 1;
        if (block_end > limit) block_end = limit;
        for (; n <= block_end; n++) {
            int q;
            uint32_t tau = trajectory(n, &q, fast);
            int64_t sign = (n & 1) ? 1 : -1;
            st.signed_cnt[q] += sign;
            st.unsigned_cnt[q] += 1;
            if (tau > st.K) { st.K = tau; st.argmax = n; }
            if (proximity && !(n & 1)) proximity_update(&st, n);
        }
        st.next_n = n;
        state_save(state_path, &st);
        /* research checkpoint line at this block boundary */
        int64_t sK[3], sN[3];
        uint64_t uK[3];
        populations_at(&st, st.K, sK, uK);
        uint64_t kN = st.K + ((3 - (st.K % 3)) % 3);
        populations_at(&st, kN, sN, NULL);
        char bp[64], bq[64];
        u128_str(st.bestP, bp); u128_str(st.bestQ, bq);
        long double dist = st.best_j >= 0
            ? 0.5L * log2l((long double)st.bestP / (long double)st.bestQ)
            : -1.0L;
        fprintf(ck,
            "N=%llu K=%u argmax=%llu A=%lld B=%lld C=%lld "
            "An=%lld Bn=%lld Cn=%lld U1=%llu U2=%llu U4=%llu "
            "prox_m=%llu prox_j=%d prox_dist=%.12Lf proxA=%lld proxB=%lld proxC=%lld "
            "proxM=%s/%s elapsed=%.1f\n",
            (unsigned long long)(n - 1), st.K, (unsigned long long)st.argmax,
            (long long)sK[0], (long long)sK[1], (long long)sK[2],
            (long long)sN[0], (long long)sN[1], (long long)sN[2],
            (unsigned long long)uK[0], (unsigned long long)uK[1],
            (unsigned long long)uK[2],
            (unsigned long long)st.best_m, st.best_j, dist,
            (long long)st.bestA, (long long)st.bestB, (long long)st.bestC,
            bp, bq, now_s() - t0);
        fflush(ck);
        FILE *pf = fopen(prog_path, "w");
        if (pf) {
            fprintf(pf, "{\"completed\": %llu, \"limit\": %llu, \"K\": %u}\n",
                    (unsigned long long)(n - 1), (unsigned long long)limit, st.K);
            fclose(pf);
        }
    }
    fclose(ck);
    printf("DONE N=%llu K=%u argmax=%llu elapsed=%.1fs\n",
           (unsigned long long)limit, st.K, (unsigned long long)st.argmax,
           now_s() - t0);
    return 0;
}
