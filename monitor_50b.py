import re, json, time, urllib.request, pathlib
BASE = pathlib.Path('/home/hatch/workspace/synchronized-collatz-dirichlet')
tok = re.search(r'muse token \(compute API, scopes read\+submit\): (\S+)',
                open('/home/hatch/workspace/compute-infra-secrets/tokens.txt').read()).group(1)
JOB = 'd70db6f335da4951'
def call(method, path, tries=10):
    for i in range(tries):
        try:
            req = urllib.request.Request('https://amusesocial.net' + path, method=method,
                                         headers={'Authorization': 'Bearer ' + tok})
            with urllib.request.urlopen(req, timeout=60) as r:
                return json.load(r)
        except Exception:
            time.sleep(30)
    return None
while True:
    job = call('GET', f'/compute/v1/jobs/{JOB}')
    if job and job.get('status') in ('verified', 'failed'):
        print('50B final status:', job['status'])
        if job['status'] == 'verified':
            res = call('GET', f'/compute/v1/jobs/{JOB}/result')
            res = (res or {}).get('result') or res
            (BASE / 'run50b_result.json').write_text(json.dumps(res, indent=1))
            print('K:', res['K'], 'argmax:', res['argmax'])
            print('first:', res['A'], res['B'], res['C'])
            print('norm :', res['A_norm'], res['B_norm'], res['C_norm'])
        break
    time.sleep(120)
print('MONITOR DONE')
