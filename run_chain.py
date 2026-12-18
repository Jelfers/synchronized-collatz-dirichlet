#!/usr/bin/env python3
"""Chain runner: 20B then 50B dirichlet_populations jobs on the Droplet.

Submits each job via the compute API (muse token, read from the secrets
file at runtime, never printed), polls to verified, saves result JSON
next to this script. State file makes the script safe to re-run: it
never submits a duplicate for a stage whose job id is recorded.
"""
import json
import re
import time
import urllib.request
from pathlib import Path

HERE = Path(__file__).parent
STATE = HERE / "run_chain_state.json"
API = "https://amusesocial.net/compute/v1"

tok = re.search(r"muse token \(compute API, scopes read\+submit\): (\S+)",
                Path("/home/hatch/workspace/compute-infra-secrets/tokens.txt")
                .read_text()).group(1)


def call(method, path, body=None):
    data = json.dumps(body).encode() if body is not None else None
    last = None
    for attempt in range(10):
        try:
            req = urllib.request.Request(
                API + path, data=data, method=method,
                headers={"Authorization": "Bearer " + tok,
                         "Content-Type": "application/json"})
            with urllib.request.urlopen(req, timeout=60) as r:
                return json.load(r)
        except Exception as e:
            last = e
            print(f"api retry {attempt}: {type(e).__name__}", flush=True)
            time.sleep(15)
    raise last


def load_state():
    if STATE.exists():
        return json.loads(STATE.read_text())
    return {}


def save_state(st):
    STATE.write_text(json.dumps(st, indent=1))


def run_stage(st, name, limit):
    key = f"job_{name}"
    if key not in st:
        resp = call("POST", "/jobs", {
            "engine": "dirichlet_populations",
            "params": {"limit": limit, "cache_mb": 250, "block": 10000000,
                       "proximity": True,
                       "_limits": {"cpu_seconds": 21600, "memory_mb": 2200}}})
        st[key] = resp["job_id"]
        save_state(st)
        print(f"{name}: submitted job {st[key]}", flush=True)
    jid = st[key]
    while True:
        job = call("GET", f"/jobs/{jid}")
        status = job.get("status")
        print(f"{name}: status={status}", flush=True)
        if status == "verified":
            break
        if status in ("failed", "error", "cancelled"):
            print(f"{name}: TERMINAL BAD STATUS {status}", flush=True)
            st[f"error_{name}"] = status
            save_state(st)
            return False
        time.sleep(60)
    res = call("GET", f"/jobs/{jid}/result")
    result = res.get("result", res)
    (HERE / f"run{name}_result.json").write_text(json.dumps(result, indent=1))
    st[f"done_{name}"] = True
    save_state(st)
    print(f"{name}: VERIFIED K={result['K']} A={result['A']} "
          f"B={result['B']} C={result['C']}", flush=True)
    return True


def main():
    st = load_state()
    if run_stage(st, "20b", 20000000000):
        run_stage(st, "50b", 50000000000)
    print("CHAIN DONE", flush=True)


if __name__ == "__main__":
    main()
