#!/usr/bin/env python3
# Queue 704's probes (doc/core/SPEC.md §19.3; tools/oneshot/oneshot.sh builds them into .tmp/oneshot and runs this): the
# runner. Each configuration run REPS times, the configurations interleaved (run r of every one before run r+1 of any), every
# process under taskset -c ${ONESHOT_CPUS:-0-3}, an 8 GiB address-space limit and GOMEMLIMIT; /proc/loadavg read before each
# run. One JSON line a run into OUT.
#
#   run.py OUT switch|rr|mem|enter [--reps R] [--routes a,b] [--gmp 1,2] [--n 1,1000] [--depth 0]
import json, os, resource, subprocess, sys, time, re

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "../.."))
B = os.environ.get("ONESHOT_DIR", os.path.join(ROOT, ".tmp/oneshot"))
PP = os.path.join(ROOT, ".tmp/si/psyntax.pp.ss")
LIB = os.path.join(ROOT, "scheme/lib")
GOFIB = os.path.join(B, "gofib")
PROBE = os.path.join(B, "probe")
OI = os.environ.get("ONESHOT_OI", os.path.join(ROOT, ".tmp/oi/bin/oi"))
OILIB = os.environ.get("ONESHOT_OILIB", os.path.join(ROOT, ".tmp/oi/lib"))
GEN_AE = os.path.join(B, "Gen.ae")
GEN_SPS = os.path.join(HERE, "gen.sps")
UNITS = os.path.join(B, "units")

# round trips per timed loop, chosen so each loop takes about 1 s or more on this host (arm64)
TOTAL = {"go-pull": 20000000, "go-chan": 5000000, "go-oichan": 5000000, "cr7-coro": 2000000, "cr7-heap": 1000000,
         "oi": 1000000, "si": 3000000}
ROUTES = list(TOTAL)
# cr7-coro0 (queue 711): the coroutine route with a new Go coroutine a prompt, as before the pool: ONESHOT_PROBE0's probe (one
# built before the pool) when set, else the probe with PROBE_CONTROL=no-pool; so the pool's before and after run interleaved.
# Not among the default routes
TOTAL["cr7-coro0"] = TOTAL["cr7-coro"]
# cr7-eval (queue 735): the evaluator's own route, the probe run with no --one-shot (what managedrun runs a unit on): the
# coroutines before 735, the heap since (704-1 (b), the user 2026-12-18), so one route name measures both commits' probes with
# the same inputs. Not among the default routes
TOTAL["cr7-eval"] = 2000000
# cr7-eval0: the same with ONESHOT_PROBE0's probe (one built before a change), so the evaluator's route before and after it run
# interleaved
TOTAL["cr7-eval0"] = TOTAL["cr7-eval"]
# handlers entered and left (enter: a prompt or match_with, nothing performed; the Go routes a fiber started and run to its end)
ENTER = {"go-pull": 7000000, "go-chan": 4000000, "cr7-coro": 2000000, "cr7-coro0": 2000000, "cr7-heap": 10000000,
         "cr7-eval": 10000000, "cr7-eval0": 10000000, "oi": 1000000}


def limits():
    resource.setrlimit(resource.RLIMIT_AS, (8 << 30, 8 << 30))


def unit(kind, n, m, depth):
    os.makedirs(UNITS, exist_ok=True)
    p = os.path.join(UNITS, f"{kind}-{n}-{m}-{depth}.core")
    if not os.path.exists(p):
        args = [kind] + ([str(m)] if kind in ("switch", "enter") else [str(n)] if kind == "mem" else [str(n), str(m)])
        with open(p, "w") as f:
            subprocess.run([sys.executable, os.path.join(HERE, "gen-core.py")] + args + ["--depth", str(depth)], stdout=f,
                           check=True)
    return p


def cmd(route, op, n, m, depth):
    """the command, and for the core and si routes and oi the kind's arguments; m: round trips (switch), rounds (rr)"""
    if route.startswith("go-"):
        mode = route[3:]
        mm = m * n if op == "rr" else m
        return [GOFIB, "-mode", mode, "-op", "create" if op == "enter" else op, "-n", str(n), "-m", str(mm), "-depth", str(depth)]
    if route.startswith("cr7-"):
        probe = os.environ.get("ONESHOT_PROBE0") or PROBE if route in ("cr7-coro0", "cr7-eval0") else PROBE
        if route in ("cr7-eval", "cr7-eval0"):
            return [probe, "core", unit(op, n, m, depth), "x"]
        return [probe, "core", "--one-shot", route[4:8], unit(op, n, m, depth), "x"]
    if route == "oi":
        return [OI, "run", OILIB, GEN_AE, "--", op, str(n), str(m), str(depth)]
    if route == "si":
        return [PROBE, "si", "--pp", PP, "--lib", LIB, GEN_SPS, op, str(n), str(m), str(depth)]
    raise ValueError(route)


def parse(route, out, err):
    r = {}
    txt = out + "\n" + err
    if route.startswith("go-"):
        for kv in re.findall(r"(\w+)=([^\s]+)", out):
            r[kv[0]] = kv[1]
        if "wall_s" in r:
            r["wall_us"] = float(r["wall_s"]) * 1e6
            r["cpu_ms"] = float(r["cpu_s"]) * 1e3
            r["count"] = int(r.get("m", 0))
        return r
    t = re.findall(r"^T (\d+) (\d+) (\d+)", txt, re.M)
    if t:
        r["wall_us"], r["cpu_ms"], r["count"] = float(t[-1][0]), float(t[-1][1]), int(t[-1][2])
    ms = [dict((k, int(v)) for k, v in re.findall(r"(\w+)=(\d+)", l)) for l in re.findall(r"^[MR] .*$", txt, re.M)]
    r["measures"] = ms
    return r


def main():
    out = sys.argv[1]
    op = sys.argv[2]
    a = sys.argv[3:]
    opt = {"--reps": "5", "--routes": ",".join(ROUTES), "--gmp": "2", "--n": "1", "--depth": "0"}
    for i in range(0, len(a), 2):
        opt[a[i]] = a[i + 1]
    reps = int(opt["--reps"])
    routes = opt["--routes"].split(",")
    gmps = [int(x) for x in opt["--gmp"].split(",")]
    ns = [int(x) for x in opt["--n"].split(",")]
    depth = int(opt["--depth"])
    confs = []
    for n in ns:
        for route in routes:
            for g in gmps:
                if op == "switch":
                    m = TOTAL[route]
                elif op == "enter":
                    m = ENTER[route]
                elif op == "rr":
                    m = max(1, TOTAL[route] // n)
                else:
                    m = 0
                confs.append((route, g, n, m))
    with open(out, "a") as f:
        for rep in range(reps):
            for route, g, n, m in confs:
                env = dict(os.environ, GOMAXPROCS=str(g), GOMEMLIMIT="6GiB")
                if route == "cr7-coro0" and not os.environ.get("ONESHOT_PROBE0"):
                    env["PROBE_CONTROL"] = "no-pool"
                c = ["taskset", "-c", os.environ.get("ONESHOT_CPUS", "0-3")] + cmd(route, op, n, m, depth)
                with open("/proc/loadavg") as lf:
                    load = lf.read().split()[:3]
                t0 = time.time()
                p = subprocess.run(c, env=env, capture_output=True, text=True, preexec_fn=limits, cwd=B, timeout=1800)
                el = time.time() - t0
                r = parse(route, p.stdout, p.stderr)
                r.update(route=route, op=op, n=n, m=m, depth=depth, gmp=g, rep=rep, rc=p.returncode, load=load,
                         proc_s=round(el, 3), utc=time.strftime("%H:%M:%SZ", time.gmtime(t0)))
                if p.returncode != 0:
                    r["err"] = p.stderr[-400:]
                f.write(json.dumps(r) + "\n")
                f.flush()
                print(route, op, n, m, g, rep, r.get("wall_us"), r.get("cpu_ms"), p.returncode, " ".join(load), flush=True)


main()
