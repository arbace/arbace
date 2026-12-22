#!/usr/bin/env python3
# Queue 711's retention check (704-4, doc/core/SPEC.md §19.8; tools/oneshot/oneshot.sh retain runs it): one generator resumed M
# times while it lives keeps the live heap flat, on the core's evaluator's two routes and on si. Each run's measures (the probe's
# "M heap=..." lines): the live heap before the loop and at its end, the generator live; retained a resume = their difference
# over M. The rows:
#
#   cr7-heap         gen-core.py switch M, --one-shot heap (si's heap frames: the route 704 found keeping ~650 B a resume)
#   cr7-heap-cell    gen-core.py switchc M, --one-shot heap (the record kept in a cell, not the loop's parameter)
#   cr7-coro         gen-core.py switch M on iter.Pull's route
#   si               gen.sps switch on si (call/cc's full continuations)
#   cr7-heap-scheme  gen.sps lowered onto the core (bin/core-kernel scheme's lowering of si's --aot-dump: :multi captures)
#   control          cr7-heap with PROBE_CONTROL=keep-used (a used :one continuation keeps its frames, as before 711): it must
#                    retain, else the check cannot see the defect
#
# Flat: under FLAT bytes a resume (default 16); the control: over KEEP (default 256). Exit 1 on a failure.
#   retain.py DIR M   (DIR: .tmp/oneshot, holding probe, units/, scm/gen.core)
import os, re, resource, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "../.."))
PP = os.path.join(ROOT, ".tmp/si/psyntax.pp.ss")
LIB = os.path.join(ROOT, "scheme/lib")
FLAT = int(os.environ.get("RETAIN_FLAT", "16"))
KEEP = int(os.environ.get("RETAIN_KEEP", "256"))


def limits():
    resource.setrlimit(resource.RLIMIT_AS, (8 << 30, 8 << 30))


def main():
    d, m = sys.argv[1], int(sys.argv[2])
    probe = os.path.join(d, "probe")
    units = os.path.join(d, "units")
    os.makedirs(units, exist_ok=True)
    for k in ("switch", "switchc"):
        p = os.path.join(units, f"retain-{k}-{m}.core")
        if not os.path.exists(p):
            with open(p, "w") as f:
                subprocess.run([sys.executable, os.path.join(HERE, "gen-core.py"), k, str(m)], stdout=f, check=True)
    u = lambda k: os.path.join(units, f"retain-{k}-{m}.core")
    sargs = ["switch", "1", str(m), "0"]
    rows = [
        ("cr7-heap", [probe, "core", "--one-shot", "heap", u("switch"), "x"], {}, "flat"),
        ("cr7-heap-cell", [probe, "core", "--one-shot", "heap", u("switchc"), "x"], {}, "flat"),
        ("cr7-coro", [probe, "core", "--one-shot", "coro", u("switch"), "x"], {}, "flat"),
        ("si", [probe, "si", "--pp", PP, "--lib", LIB, os.path.join(HERE, "gen.sps")] + sargs, {}, "flat"),
        ("cr7-heap-scheme", [probe, "core", "--pp", PP, "--lib", LIB, os.path.join(d, "scm/gen.core"), "gen.sps"] + sargs, {}, "flat"),
        ("control", [probe, "core", "--one-shot", "heap", u("switch"), "x"], {"PROBE_CONTROL": "keep-used"}, "keep"),
    ]
    cpus = os.environ.get("ONESHOT_CPUS", "0-3")
    fails = 0
    for name, cmd, env, want in rows:
        e = dict(os.environ, GOMAXPROCS=os.environ.get("GOMAXPROCS", "2"), GOMEMLIMIT="6GiB", **env)
        r = subprocess.run(["taskset", "-c", cpus] + cmd, env=e, capture_output=True, text=True, preexec_fn=limits)
        heaps = [int(x) for x in re.findall(r"^M heap=(\d+)", r.stderr, re.M)]
        t = re.search(r"^T (\d+) (\d+) (\d+)", r.stdout, re.M)
        if r.returncode != 0 or len(heaps) < 2 or not t:
            print(f"   FAIL {name}: status {r.returncode}, {len(heaps)} measures ({r.stderr[-200:]!r})")
            fails += 1
            continue
        per = (heaps[1] - heaps[0]) / m
        ns = int(t.group(1)) * 1000 / int(t.group(3))
        good = per < FLAT if want == "flat" else per > KEEP
        fails += not good
        what = f"retains {per:.1f} B a resume over {m:,} ({heaps[0] >> 20} MiB before, {heaps[1] >> 20} MiB at the loop's end), {ns:.0f} ns a round trip"
        print(f"   {'ok  ' if good else 'FAIL'} {name}: {what}{' (the control: must retain)' if want == 'keep' else ''}")
    print(f"oneshot retain: {len(rows)} judged, {fails} failed")
    sys.exit(1 if fails else 0)


main()
