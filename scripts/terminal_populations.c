/* Synchronized Collatz transformation: terminal population dataset.
   For each n in [1, LIM], iterate the standard Collatz map until the value
   first lies in {1,2,4}; record the stopping steps and the cycle value hit.
   Also track, for the phase-aligned stabilization: let K(N) be the maximum
   stopping steps over n <= N; the terminal value of n at phase K(N) is the
   cycle value advanced by (K(N) - steps(n)) mod 3 along 1->4->2->1.
   Outputs:
     data/per_integer.csv.gz is produced by the caller via stdout rows if
     ROWS=1; by default only checkpoint aggregates are printed:
     N, K(N), A, B, C (signed populations at phase K(N)), with A+B+C = 0.
   Signs: operand n (1-based) carries (-1)^(n-1). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static inline uint64_t collatz_next(uint64_t x){ return (x & 1) ? 3*x + 1 : x/2; }
static inline int is_cycle(uint64_t x){ return x==1 || x==2 || x==4; }
/* advance a cycle value t steps along 1->4->2->1 */
static uint64_t advance(uint64_t v, uint64_t t){
  t %= 3;
  while (t--){ v = (v==1)?4 : (v==4)?2 : 1; }
  return v;
}
int main(int argc, char** argv){
  long LIM = (argc > 1) ? atol(argv[1]) : 10000000L;
  int rows = (argc > 2) ? atoi(argv[2]) : 0;
  uint32_t *steps = malloc(sizeof(uint32_t)*(LIM+1));
  uint8_t *cyc = malloc(sizeof(uint8_t)*(LIM+1));
  if (!steps || !cyc){ fprintf(stderr, "alloc failed\n"); return 1; }
  if (rows) printf("n,steps,cycle_value\n");
  long checkpoints[] = {10,100,1000,10000,100000,1000000,10000000};
  int ncp = sizeof(checkpoints)/sizeof(checkpoints[0]), cpi = 0;
  uint32_t K = 0;
  for (long n = 1; n <= LIM; n++){
    uint64_t x = (uint64_t)n; uint32_t s = 0;
    while (!is_cycle(x)){ x = collatz_next(x); s++; }
    steps[n] = s; cyc[n] = (uint8_t)x;
    if (s > K) K = s;
    if (rows) printf("%ld,%u,%u\n", n, s, (unsigned)x);
    if (cpi < ncp && n == checkpoints[cpi]){
      long long A=0,B=0,C=0;
      for (long m = 1; m <= n; m++){
        uint64_t v = advance(cyc[m], (uint64_t)(K - steps[m]));
        long long sign = (m % 2 == 1) ? 1 : -1;
        if (v==1) A += sign; else if (v==2) B += sign; else C += sign;
      }
      printf("checkpoint N=%ld K=%u A=%lld B=%lld C=%lld sum=%lld\n", n, K, A, B, C, A+B+C);
      cpi++;
    }
  }
  return 0;
}
