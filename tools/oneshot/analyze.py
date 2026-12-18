#!/usr/bin/env python3
# Queue 704's probes: the tables from run.py's JSON lines (markdown on stdout). analyze.py [RUNS_DIR]
import json, sys, statistics as st
from collections import defaultdict

ORDER = ["go-pull", "go-chan", "go-oichan", "cr7-eval0", "cr7-eval", "cr7-coro", "cr7-coro0", "cr7-heap", "oi", "si"]


def load(paths):
    rs = []
    for p in paths:
        try:
            with open(p) as f:
                rs += [json.loads(l) for l in f if l.strip()]
        except FileNotFoundError:
            pass
    return [r for r in rs if r.get("rc") == 0]


def loads(rs):
    ls = [float(r["load"][0]) for r in rs]
    return f"{min(ls):.2f}-{max(ls):.2f}"


def trips(r):
    if r["op"] == "rr":
        return r["n"] * r["m"] if not r["route"].startswith("go-") else r["n"] * r["m"]
    return r["m"]


def alloc_cols(r):
    ms = r.get("measures") or []
    if r["route"] in ("cr7-eval0", "cr7-eval", "cr7-coro", "cr7-coro0", "cr7-heap", "si") and len(ms) >= 2:
        a, b = ms[0], ms[1]
        t = trips(r)
        return (b["totalalloc"] - a["totalalloc"]) / t, (b["mallocs"] - a["mallocs"]) / t, (b["heap"] - a["heap"]) / t
    return None


def timing(paths, title):
    rs = load(paths)
    g = defaultdict(list)
    for r in rs:
        g[(r["route"], r["gmp"], r["n"])].append(r)
    print(f"\n#### {title}\n")
    print("| route | GOMAXPROCS | live fibers | round trips a run | runs | least wall a round trip | its CPU a round trip | "
          "a switch (half) | median wall a round trip | load (1 min) | allocated a round trip | retained a round trip |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|")
    for k in sorted(g, key=lambda k: (k[2], ORDER.index(k[0]), k[1])):
        v = g[k]
        t = trips(v[0])
        best = min(v, key=lambda r: r["wall_us"])
        w = best["wall_us"] * 1000 / t
        c = best["cpu_ms"] * 1e6 / t
        med = st.median(r["wall_us"] for r in v) * 1000 / t
        al = alloc_cols(best)
        alt = f"{al[0]:.0f} B, {al[1]:.1f} objects" if al else "-"
        ret = f"{al[2]:.0f} B" if al else "-"
        print(f"| {k[0]} | {k[1]} | {k[2]:,} | {t:,} | {len(v)} | {w:.0f} ns | {c:.0f} ns | {w / 2:.0f} ns | {med:.0f} ns | "
              f"{loads(v)} | {alt} | {ret} |")


def mem(paths, title):
    rs = load(paths)
    g = defaultdict(list)
    for r in rs:
        g[(r["route"], r["n"], r["depth"])].append(r)
    print(f"\n#### {title}\n")
    print("| route | depth | suspended fibers | runs | Go heap a fiber | stacks a fiber | heap+stacks a fiber | RSS a fiber | "
          "creation a fiber (least wall, its CPU) | load (1 min) |")
    print("|---|---|---|---|---|---|---|---|---|---|")
    for k in sorted(g, key=lambda k: (k[2], ORDER.index(k[0]), k[1])):
        v = g[k]
        hs, ss, rss = [], [], []
        for r in v:
            if r["route"].startswith("go-"):
                hs.append(float(r["heap_b"]))
                ss.append(float(r["stack_b"]))
                rss.append(float(r["rss_b"]))
            else:
                ms = r["measures"]
                a, b = ms[0], ms[1]
                n = r["n"]
                if r["route"] == "oi":
                    hs.append((b["live_b"] - a["live_b"]) / n)
                    ss.append(float("nan"))
                else:
                    hs.append((b["heap"] - a["heap"]) / n)
                    ss.append((b["stack"] - a["stack"]) / n)
                rss.append((b["rss"] - a["rss"]) / n)
        h, s, rr = st.median(hs), st.median(ss), st.median(rss)
        cr = "-"
        tv = [r for r in v if "wall_us" in r]
        if tv:
            best = min(tv, key=lambda r: r["wall_us"])
            cr = f"{best['wall_us'] * 1000 / k[1]:.0f} ns, {best['cpu_ms'] * 1e6 / k[1]:.0f} ns"
        sstr = "-" if s != s else f"{s:,.0f} B"
        hsstr = "-" if s != s else f"{h + s:,.0f} B"
        # si's RSS falls while the run goes on (the heap psyntax's boot used is given back), so its difference says nothing
        rstr = "-" if k[0] == "si" else f"{rr:,.0f} B"
        print(f"| {k[0]} | {k[2]} | {k[1]:,} | {len(v)} | {h:,.0f} B | {sstr} | {hsstr} | {rstr} | {cr} | {loads(v)} |")


def enter(paths):
    rs = load(paths)
    g = defaultdict(list)
    for r in rs:
        g[r["route"]].append(r)
    print("\n#### A handler entered and left, nothing performed (enter)\n")
    print("| route | GOMAXPROCS | handlers a run | runs | least wall each | its CPU each | median wall each | load (1 min) |")
    print("|---|---|---|---|---|---|---|---|")
    for k in sorted(g, key=ORDER.index):
        v = g[k]
        best = min(v, key=lambda r: r["wall_us"])
        m = v[0]["m"]
        print(f"| {k} | {v[0]['gmp']} | {m:,} | {len(v)} | {best['wall_us'] * 1000 / m:.0f} ns | {best['cpu_ms'] * 1e6 / m:.0f} ns | "
              f"{st.median(r['wall_us'] for r in v) * 1000 / m:.0f} ns | {loads(v)} |")


R = sys.argv[1] if len(sys.argv) > 1 else "runs"
timing([f"{R}/switch.jsonl", f"{R}/switch-gmp.jsonl"], "Time a round trip, one fiber (switch)")
timing([f"{R}/rr.jsonl"], "Time a round trip among N live fibers, round robin (rr)")
mem([f"{R}/mem-d0.jsonl", f"{R}/mem-d20.jsonl"], "Memory a suspended fiber (mem)")
enter([f"{R}/enter.jsonl"])
