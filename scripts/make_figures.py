#!/usr/bin/env python3
"""Figures for the Synchronized Collatz / alternating Dirichlet dataset.
Reads data/checkpoints.txt and data/per_integer_10m.csv.gz, writes PNGs to figures/.
"""
import gzip, csv, math, os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

base = os.path.join(os.path.dirname(__file__), "..")
ck = []
with open(os.path.join(base, "data", "checkpoints.txt")) as f:
    for line in f:
        parts = dict(p.split("=") for p in line.split()[1:])
        ck.append({k: int(v) for k, v in parts.items()})

Ns = [c["N"] for c in ck]
plt.figure(figsize=(7, 4))
for key, lab in [("A", "A (at 1)"), ("B", "B (at 2)"), ("C", "C (at 4)")]:
    plt.plot(Ns, [c[key] for c in ck], marker="o", label=lab)
plt.axhline(0, color="black", linewidth=0.8)
plt.xscale("log"); plt.xlabel("N"); plt.ylabel("signed terminal population")
plt.title("Signed terminal populations at the first stabilized phase K(N)")
plt.legend(); plt.tight_layout()
plt.savefig(os.path.join(base, "figures", "populations.png"), dpi=150)
plt.close()

plt.figure(figsize=(7, 4))
for i, (num, den, lab) in enumerate([("C", "A", "sigma0 = log2|C/A|"),
                                     ("A", "B", "sigma1 = log2|A/B|"),
                                     ("B", "C", "sigma2 = log2|B/C|")]):
    xs, ys = [], []
    for c in ck:
        if c[num] != 0 and c[den] != 0:
            xs.append(c["N"]); ys.append(math.log2(abs(c[num] / c[den])))
    plt.plot(xs, ys, marker="o", label=lab)
plt.axhline(0.5, color="red", linestyle="--", linewidth=1, label="critical line Re(s) = 1/2")
plt.axhline(0, color="black", linewidth=0.8)
plt.xscale("log"); plt.xlabel("N"); plt.ylabel("sigma")
plt.title("Real coordinates of the second-factor roots (sum is 0 at each N)")
plt.legend(); plt.tight_layout()
plt.savefig(os.path.join(base, "figures", "sigma.png"), dpi=150)
plt.close()

steps_hist = [0] * 800
cyc_share = {1: 0, 2: 0, 4: 0}
with gzip.open(os.path.join(base, "data", "per_integer_10m.csv.gz"), "rt") as f:
    r = csv.reader(f); next(r)
    for row in r:
        s = int(row[1]); v = int(row[2])
        if s < len(steps_hist): steps_hist[s] += 1
        cyc_share[v] += 1
plt.figure(figsize=(7, 4))
plt.bar(range(len(steps_hist)), steps_hist, width=1.0)
plt.xlabel("steps to first reach {1, 2, 4}"); plt.ylabel("count of n <= 10^7")
plt.title("Stopping steps to the Collatz cycle, n = 1..10^7")
plt.tight_layout()
plt.savefig(os.path.join(base, "figures", "stopping_steps.png"), dpi=150)
plt.close()
print("cycle value shares:", cyc_share)
print("figures written")
