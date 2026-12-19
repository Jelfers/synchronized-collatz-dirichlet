#!/usr/bin/env python3
"""Golden Ratio / constant proximity analysis over every retained checkpoint
of the synchronized Collatz-Dirichlet terminal-population runs.

Data: data/checkpoints.txt (decades to 10^7, first-stabilization only),
data/checkpoints_10b.txt, data/checkpoints_20b.txt, data/checkpoints_50b.txt
(10^7-spaced blocks; union by N, cross-file consistency asserted).

For every checkpoint and both conventions (first-stabilization A,B,C and
phase-normalized An,Bn,Cn), all six ordered ratios X/Y (X != Y, Y != 0) are
formed, signed and absolute. Distances to each target constant are recorded.

Targets: phi, 1/phi, phi^2, sqrt(2), log2(3), log2(phi); Fibonacci ratios
F_{k+1}/F_k and Lucas ratios L_{k+1}/L_k for k = 2..16 (a dependent family
converging to phi, flagged as such); controls sqrt(3), e, pi (irrational)
and 3/2, 5/3, 7/5, 4/3 (rational).

Null model: R simulated experiments, each with the same number of
checkpoints; each simulated triple draws Y, Z independently from the pooled
observed components and sets X = -Y-Z, enforcing A+B+C = 0 with matched
magnitudes. The null distribution of each target's minimum distance gives
the percentile of the observed minimum. Proximity alone is not evidence;
this script only measures and compares against the null.

Output: analysis/golden_ratio_results.csv
"""
import csv, math, random, re, sys
import numpy as np

ROOT = "."
random.seed(20261218)

# ---------- load checkpoints ----------
def load_kv(path):
    out = {}
    for line in open(path):
        if line.startswith("#") or "=" not in line:
            continue
        d = dict(re.findall(r"(\w+)=(-?\d+)", line))
        u = re.search(r"U=\((\d+),(\d+),(\d+)\)", line)
        n = int(d["N"])
        out[n] = dict(N=n, K=int(d["K"]), argmax=int(d["argmax"]),
                      A=int(d["A"]), B=int(d["B"]), C=int(d["C"]),
                      An=int(d["An"]), Bn=int(d["Bn"]), Cn=int(d["Cn"]),
                      U=(int(u.group(1)), int(u.group(2)), int(u.group(3))))
    return out

def load_ws(path):
    out = {}
    for line in open(path):
        if line.startswith("#") or not line.strip():
            continue
        v = line.split()
        n = int(v[0])
        out[n] = dict(N=n, K=int(v[1]), argmax=int(v[2]),
                      A=int(v[3]), B=int(v[4]), C=int(v[5]),
                      An=int(v[6]), Bn=int(v[7]), Cn=int(v[8]),
                      U=(int(v[9]), int(v[10]), int(v[11])))
    return out

def load_decades(path):
    out = {}
    for line in open(path):
        m = re.match(r"checkpoint N=(\d+) K=(\d+) A=(-?\d+) B=(-?\d+) C=(-?\d+)", line)
        if m:
            n = int(m.group(1))
            out[n] = dict(N=n, K=int(m.group(2)), argmax=None,
                          A=int(m.group(3)), B=int(m.group(4)), C=int(m.group(5)),
                          An=None, Bn=None, Cn=None, U=None)
    return out

cps = {}
for loader, path in ((load_ws, "data/checkpoints_10b.txt"),
                     (load_kv, "data/checkpoints_20b.txt"),
                     (load_kv, "data/checkpoints_50b.txt")):
    for n, cp in loader(path).items():
        if n in cps:
            old = cps[n]
            assert (old["A"], old["B"], old["C"], old["An"], old["Bn"], old["Cn"]) == \
                   (cp["A"], cp["B"], cp["C"], cp["An"], cp["Bn"], cp["Cn"]), f"conflict at {n}"
        else:
            cps[n] = cp
for n, cp in load_decades("data/checkpoints.txt").items():
    cps.setdefault(n, cp)
Ns = sorted(cps)
print(f"checkpoints: {len(Ns)} (N from {Ns[0]} to {Ns[-1]})")

# ---------- targets ----------
phi = (1 + math.sqrt(5)) / 2
targets = {
    "phi": phi, "1/phi": 1 / phi, "phi^2": phi ** 2,
    "sqrt2": math.sqrt(2), "log2(3)": math.log2(3), "log2(phi)": math.log2(phi),
    "sqrt3 (control)": math.sqrt(3), "e (control)": math.e, "pi (control)": math.pi,
    "3/2 (control)": 1.5, "5/3 (control)": 5 / 3, "7/5 (control)": 1.4,
    "4/3 (control)": 4 / 3,
}
F = [1, 1]
while len(F) < 18: F.append(F[-1] + F[-2])
L = [2, 1]
while len(L) < 18: L.append(L[-1] + L[-2])
for k in range(2, 17):
    targets[f"F{k+1}/F{k}"] = F[k] / F[k - 1]
    targets[f"L{k+1}/L{k}"] = L[k] / L[k - 1]
TNAMES = list(targets)
TVALS = np.array([targets[t] for t in TNAMES])

# ---------- observed ratios ----------
def ratio_block(A, B, C):
    vals = {"A": A, "B": B, "C": C}
    out = []
    for x in "ABC":
        for y in "ABC":
            if x != y and vals[y] != 0:
                out.append((f"{x}/{y}", vals[x] / vals[y]))
    return out

best = {}          # target -> (dist, N, ratio_name, convention, signed_value)
running = {}       # target -> list of (N, dist) record lows in N order
pool = []          # observed components for the null model
n_ratio_evals = 0
for n in Ns:
    cp = cps[n]
    convs = [("stab", cp["A"], cp["B"], cp["C"])]
    if cp["An"] is not None:
        convs.append(("norm", cp["An"], cp["Bn"], cp["Cn"]))
    for conv, A, B, C in convs:
        assert A + B + C == 0
        pool += [A, B, C]
        for name, r in ratio_block(A, B, C):
            for form, v in (("signed", r), ("abs", abs(r))):
                n_ratio_evals += 1
                d = np.abs(TVALS - v)
                for ti, t in enumerate(TNAMES):
                    dist = float(d[ti])
                    key = t
                    if key not in best or dist < best[key][0]:
                        best[key] = (dist, n, f"{name}({form})", conv, v)
                    if key not in running:
                        running[key] = []
                    if not running[key] or dist < running[key][-1][1]:
                        running[key].append((n, dist))

print(f"ratio evaluations (observed): {n_ratio_evals} per target; "
      f"total comparisons = {n_ratio_evals * len(TNAMES)}")

# ---------- null model ----------
pool_np = np.array(pool, dtype=np.float64)
R = 40
n_cps = len(Ns)
null_min = {t: [] for t in TNAMES}
rng = np.random.default_rng(20261218)
for rep in range(R):
    mins = np.full(len(TNAMES), np.inf)
    for _ in range(n_cps):
        y, z = rng.choice(pool_np, size=2)
        x = -y - z
        trip = np.array([x, y, z])
        for i in range(3):
            for j in range(3):
                if i != j and trip[j] != 0:
                    v = trip[i] / trip[j]
                    for form_v in (v, abs(v)):
                        mins = np.minimum(mins, np.abs(TVALS - form_v))
    for ti, t in enumerate(TNAMES):
        null_min[t].append(float(mins[ti]))
    if (rep + 1) % 10 == 0:
        print(f"null rep {rep + 1}/{R}", file=sys.stderr)

# ---------- report ----------
rows = []
for t in TNAMES:
    dist, n, rname, conv, v = best[t]
    nm = np.array(null_min[t])
    pct = float((nm > dist).mean() * 100)  # % of null runs whose best was worse
    recs = running[t]
    early = min(d for nn, d in recs if nn <= 10**9) if any(nn <= 10**9 for nn, _ in recs) else float("nan")
    rows.append(dict(target=t, target_value=f"{targets[t]:.12f}", best_dist=f"{dist:.6e}",
                     best_relative=f"{dist / targets[t]:.6e}", at_N=n, ratio=rname,
                     convention=conv, ratio_value=f"{v:.12f}",
                     null_median_min=f"{np.median(nm):.6e}",
                     null_percentile=f"{pct:.1f}",
                     record_lows=len(recs),
                     best_dist_up_to_1e9=f"{early:.6e}"))
with open("analysis/golden_ratio_results.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0]))
    w.writeheader(); w.writerows(rows)
for r in rows:
    print(f"{r['target']:>16}  best {r['best_dist']}  at N={r['at_N']}  {r['ratio']} ({r['convention']})"
          f"  null-median {r['null_median_min']}  pct {r['null_percentile']}")
print("wrote analysis/golden_ratio_results.csv")
