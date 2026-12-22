#!/usr/bin/env python3
# Queue 704's probes (tools/oneshot/oneshot.sh): core units (doc/core/SPEC.md §18, §19) of a generator on :one captures, run by the core's evaluator
# (go/arbace/coremanaged) on the one-shot route (iter.Pull) or the heap route (--one-shot heap). The shape is
# test/core/kernel/managed-oneshot.core's: a yield a capture :one whose region aborts to the prompt carrying %k and the value,
# next a prompt whose region resumes %k (tail), so one coroutine is one generator.
#
#   gen-core.py switch M        one generator, M round trips (a resume and a suspend each), timed in the unit
#   gen-core.py mem N           N generators started and left suspended at their first yield (measured before and after)
#   gen-core.py enter M         M prompts of the one-shot tag whose region returns at once (a handler entered and left)
#   gen-core.py rr N R          N generators live, R rounds over all of them (N*R round trips), the rounds timed in the unit
#   gen-core.py pool            the pool's control (queue 711): a continuation of an ended region resumed after its worker
#                               was reused must trap
#   gen-core.py ... --depth D   each generator calls D nested non-tail frames before it starts yielding
#
# The unit prints "T wall_us cpu_ms count" for the timed part, and calls probe-measure (tools/oneshot/probe.go's primitive) where
# the heap is measured.
import sys

ids = [1]
consts = {}


def nid():
    ids[0] += 1
    return ids[0]


def const(res, datum):
    k = consts.setdefault(datum, len(consts))
    return ("op", [res], "core.const", [], None, {"datum": datum, "k": k})


def op(res, name, args, regions=None, attrs=None):
    return ("op", res, name, args, regions, attrs)


def block(params, ops):
    return ("block", params, ops)


def q(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def val(v):
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, int):
        return str(v)
    if isinstance(v, str):
        if v.startswith(":"):
            return v
        return q(v)
    if isinstance(v, list):
        return "[" + " ".join(val(x) for x in v) + "]"
    raise ValueError(v)


def attrs_text(a):
    return "{" + " ".join(":" + k + " " + val(v) for k, v in a.items()) + "}"


def pr_op(o, ind, out):
    _, res, name, args, regions, attrs = o
    i = nid()
    head = f"{ind}(op [{' '.join(res)}] {name} [{' '.join(args)}]"
    if regions:
        out.append(head + " :regions [")
        for b in regions:
            out.append(ind + "  (region")
            pr_block(b, ind + "    ", out)
            out.append(ind + "  )")
        tail = ind + "]"
    else:
        tail = head
    if attrs:
        tail += " :attrs " + attrs_text(attrs)
    tail += f" :id {i})"
    out.append(tail)


def pr_block(b, ind, out):
    _, params, ops = b
    i = nid()
    ps = " ".join(f'[{p} (type-alias "any")]' for p in params)
    out.append(f"{ind}(block nil [{ps}] :id {i}")
    for o in ops:
        pr_op(o, ind + "  ", out)
    out.append(ind + ")")


def prim(res, name, spec):
    return op([res], "core.fn-ref", [], attrs={"prim": ["pp", name] + spec})


def call(res, f, args, tail=False):
    return op([res], "core.call-indirect", [f] + args, attrs={"tail": True} if tail else None)


def closure(res, params, ops):
    return op([res], "obj.closure", [], [block(params, ops)], {"clauses": [[len(params), False]]})


def iff(res, c, then_ops, else_ops):
    return op([res], "scf.if", [c], [block([], then_ops), block([], else_ops)])


def prelude(depth):
    ops = [
        prim("%display", "display", [1, 2, "n"]),
        prim("%newline", "newline", [0, 1, "n"]),
        prim("%plus", "+", [0, -1, "2n"]),
        prim("%minus", "-", [1, -1, "2n"]),
        prim("%lt", "<", [2, -1, "2n"]),
        prim("%usec", "current-microseconds", [0, 0, "n"]),
        prim("%cpums", "cpu-time", [0, 0, "n"]),
        prim("%pm", "probe-measure", [0, 0, "n"]),
        const("%zero", "0"),
        const("%one", "1"),
        # yield v: a capture :one whose region aborts to the prompt with [k v]
        closure("%yield", ["%v"], [
            op(["%sent"], "dc.capture", [], [block(["%k"], [
                op([], "dc.abort", [], [block([], [
                    op(["%p"], "obj.new", ["%k", "%v"], attrs={"class": "yielded"}),
                    op([], "scf.yield", ["%p"]),
                ])], {"tag": "gen"}),
            ])], {"shots": ":one", "tag": "gen"}),
            op([], "core.return", ["%sent"]),
        ]),
        # gl i: yield i, then gl (i+1) as a tail call: an endless generator
        op(["%glc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%gl", ["%i"], [
            call("%y", "%yield", ["%i"]),
            call("%i2", "%plus", ["%i", "%one"]),
            op(["%g"], "place.cell-get", ["%glc"]),
            call("%z", "%g", ["%i2"], tail=True),
            op([], "core.return", ["%z"]),
        ]),
        op(["%gls"], "place.cell-set", ["%glc", "%gl"]),
        # dp d: d nested non-tail frames, then gl 0
        op(["%dpc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%dp", ["%d"], [
            call("%dz", "%lt", ["%zero", "%d"]),
            iff("%dr", "%dz", [
                call("%d2", "%minus", ["%d", "%one"]),
                op(["%dg"], "place.cell-get", ["%dpc"]),
                call("%dx", "%dg", ["%d2"]),
                call("%dy", "%plus", ["%dx", "%one"]),
                op([], "scf.yield", ["%dy"]),
            ], [
                call("%dq", "%gl", ["%zero"], tail=True),
                op([], "scf.yield", ["%dq"]),
            ]),
            op([], "core.return", ["%dr"]),
        ]),
        op(["%dps"], "place.cell-set", ["%dpc", "%dp"]),
        const("%depth", str(depth)),
    ]
    return ops


def start(res):
    # a new generator: its prompt's region runs dp depth (gl 0 at the bottom) up to its first yield
    return op([res], "dc.prompt", [], [block([], [
        call("%sz", "%dp", ["%depth"], tail=True),
        op([], "scf.yield", ["%sz"]),
    ])], {"tag": "gen"})


def nxt(res, r, pre):
    # next: the prompt around a tail resume of the yielded continuation
    return [
        op([pre + "kk"], "obj.get", [r], attrs={"field": 0}),
        op([pre + "u"], "core.undef", []),
        op([res], "dc.prompt", [], [block([], [
            op([pre + "x"], "dc.resume", [pre + "kk", pre + "u"], attrs={"tail": True}),
            op([], "scf.yield", [pre + "x"]),
        ])], {"tag": "gen"}),
    ]


def timed(ops_before_end, count_var):
    return [
        call("%t0", "%usec", []),
        call("%c0", "%cpums", []),
    ] + ops_before_end + [
        call("%t1", "%usec", []),
        call("%c1", "%cpums", []),
        call("%dt", "%minus", ["%t1", "%t0"]),
        call("%dc", "%minus", ["%c1", "%c0"]),
        const("%tl", '"T "'),
        const("%sp", '" "'),
        call("%o1", "%display", ["%tl"]),
        call("%o2", "%display", ["%dt"]),
        call("%o3", "%display", ["%sp"]),
        call("%o4", "%display", ["%dc"]),
        call("%o5", "%display", ["%sp"]),
        call("%o6", "%display", [count_var]),
        call("%o7", "%newline", []),
    ]


def unit_switch(m, depth):
    ops = prelude(depth) + [const("%M", str(m)), start("%first")]
    ops += [
        op(["%loopc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%loop", ["%r", "%n"], [
            call("%c", "%lt", ["%n", "%M"]),
            iff("%out", "%c", nxt("%r2", "%r", "%a") + [
                call("%n2", "%plus", ["%n", "%one"]),
                op(["%l"], "place.cell-get", ["%loopc"]),
                call("%lz", "%l", ["%r2", "%n2"], tail=True),
                op([], "scf.yield", ["%lz"]),
            ], [call("%pmx", "%pm", []), op([], "scf.yield", ["%n"])]),
            op([], "core.return", ["%out"]),
        ]),
        op(["%ls"], "place.cell-set", ["%loopc", "%loop"]),
    ]
    ops += [call("%pm0", "%pm", [])]
    ops += timed([call("%res", "%loop", ["%first", "%zero"])], "%res")
    return ops


def unit_switchc(m, depth):
    # as switch, but the yielded record kept in a cell and the cell emptied before each next, so no frame of the loop
    # holds a record (and through it a continuation) while the generator runs
    ops = prelude(depth) + [const("%M", str(m)), start("%first"),
                            op(["%cur"], "place.cell", [], attrs={"unassigned": True}),
                            op(["%cs0"], "place.cell-set", ["%cur", "%first"])]
    ops += [
        op(["%loopc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%loop", ["%n"], [
            call("%c", "%lt", ["%n", "%M"]),
            iff("%out", "%c", [
                op(["%r"], "place.cell-get", ["%cur"]),
                op(["%akk"], "obj.get", ["%r"], attrs={"field": 0}),
                op(["%cs1"], "place.cell-set", ["%cur", "%zero"]),
                op(["%au"], "core.undef", []),
                op(["%r2"], "dc.prompt", [], [block([], [
                    op(["%ax"], "dc.resume", ["%akk", "%au"], attrs={"tail": True}),
                    op([], "scf.yield", ["%ax"]),
                ])], {"tag": "gen"}),
                op(["%cs2"], "place.cell-set", ["%cur", "%r2"]),
                call("%n2", "%plus", ["%n", "%one"]),
                op(["%l"], "place.cell-get", ["%loopc"]),
                call("%lz", "%l", ["%n2"], tail=True),
                op([], "scf.yield", ["%lz"]),
            ], [call("%pmx", "%pm", []), op([], "scf.yield", ["%n"])]),
            op([], "core.return", ["%out"]),
        ]),
        op(["%ls"], "place.cell-set", ["%loopc", "%loop"]),
    ]
    ops += [call("%pm0", "%pm", [])]
    ops += timed([call("%res", "%loop", ["%zero"])], "%res")
    return ops


def unit_enter(m, depth):
    # M prompts of the one-shot tag whose region returns at once (no capture): a handler installed and left (OCaml's
    # match_with around a computation that performs nothing)
    ops = prelude(depth) + [const("%M", str(m))]
    ops += [
        op(["%loopc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%loop", ["%n"], [
            call("%c", "%lt", ["%n", "%M"]),
            iff("%out", "%c", [
                op(["%pv"], "dc.prompt", [], [block([], [op([], "scf.yield", ["%n"])])], {"tag": "gen"}),
                call("%n2", "%plus", ["%pv", "%one"]),
                op(["%l"], "place.cell-get", ["%loopc"]),
                call("%lz", "%l", ["%n2"], tail=True),
                op([], "scf.yield", ["%lz"]),
            ], [call("%pmx", "%pm", []), op([], "scf.yield", ["%n"])]),
            op([], "core.return", ["%out"]),
        ]),
        op(["%ls"], "place.cell-set", ["%loopc", "%loop"]),
    ]
    ops += [call("%pm0", "%pm", [])]
    ops += timed([call("%res", "%loop", ["%zero"])], "%res")
    return ops


def unit_pool():
    # queue 711's pool control (oneshot.sh pool): region A captures :one k into a cell and ends (its worker pooled, k never
    # resumed); region B takes the pooled worker, a prompt nested in it a new one, both end (1, then 2+1); a generator starts on
    # a pooled worker and yields; then A's k is resumed under a prompt of its tag: A's coroutine has ended, so the trap, never
    # the generator driven (a pool that gave the generator A's coroutine would)
    ops = prelude(0) + [
        const("%two", "2"),
        op(["%kc"], "place.cell", [], attrs={"unassigned": True}),
        op(["%a"], "dc.prompt", [], [block([], [
            op(["%s"], "dc.capture", [], [block(["%k"], [
                op(["%ks"], "place.cell-set", ["%kc", "%k"]),
                op([], "scf.yield", ["%one"]),
            ])], {"shots": ":one", "tag": "gen"}),
            op([], "scf.yield", ["%s"]),
        ])], {"tag": "gen"}),
        call("%p1", "%display", ["%a"]),
        call("%p2", "%newline", []),
        op(["%b"], "dc.prompt", [], [block([], [
            op(["%c"], "dc.prompt", [], [block([], [op([], "scf.yield", ["%two"])])], {"tag": "gen"}),
            call("%d", "%plus", ["%c", "%one"]),
            op([], "scf.yield", ["%d"]),
        ])], {"tag": "gen"}),
        call("%p3", "%display", ["%b"]),
        call("%p4", "%newline", []),
        start("%g"),
        op(["%gv"], "obj.get", ["%g"], attrs={"field": 1}),
        call("%p5", "%display", ["%gv"]),
        call("%p6", "%newline", []),
        op(["%stale"], "place.cell-get", ["%kc"]),
        op(["%u"], "core.undef", []),
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%x"], "dc.resume", ["%stale", "%u"], attrs={"tail": True}),
            op([], "scf.yield", ["%x"]),
        ])], {"tag": "gen"}),
        call("%p7", "%display", ["%r"]),
        call("%o7", "%newline", []),
    ]
    return ops


def make_all(n):
    return [
        const("%N", str(n)),
        op(["%arr"], "obj.array-new", ["%N", "%zero"], attrs={"fill": True}),
        op(["%mkc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%mk", ["%j"], [
            call("%mc", "%lt", ["%j", "%N"]),
            iff("%mo", "%mc", [
                start("%mr"),
                op(["%ms"], "obj.array-set", ["%arr", "%j", "%mr"]),
                call("%j2", "%plus", ["%j", "%one"]),
                op(["%ml"], "place.cell-get", ["%mkc"]),
                call("%mz", "%ml", ["%j2"], tail=True),
                op([], "scf.yield", ["%mz"]),
            ], [op([], "scf.yield", ["%j"])]),
            op([], "core.return", ["%mo"]),
        ]),
        op(["%mks"], "place.cell-set", ["%mkc", "%mk"]),
    ]


def unit_mem(n, depth):
    ops = prelude(depth) + make_all(n) + [call("%pmb", "%pm", [])]
    ops += timed([call("%made", "%mk", ["%zero"])], "%made")
    ops += [call("%pmm", "%pm", []), op(["%alen"], "obj.array-len", ["%arr"]), call("%o8", "%display", ["%alen"]), call("%o9", "%newline", [])]
    return ops


def unit_rr(n, rounds, depth):
    ops = prelude(depth) + make_all(n) + [
        call("%made", "%mk", ["%zero"]),
        call("%pm0", "%pm", []),
        const("%R", str(rounds)),
        op(["%inc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%inner", ["%j"], [
            call("%ic", "%lt", ["%j", "%N"]),
            iff("%io", "%ic", [
                op(["%ir"], "obj.array-get", ["%arr", "%j"]),
            ] + nxt("%ir2", "%ir", "%b") + [
                op(["%is"], "obj.array-set", ["%arr", "%j", "%ir2"]),
                call("%ij2", "%plus", ["%j", "%one"]),
                op(["%il"], "place.cell-get", ["%inc"]),
                call("%iz", "%il", ["%ij2"], tail=True),
                op([], "scf.yield", ["%iz"]),
            ], [op([], "scf.yield", ["%j"])]),
            op([], "core.return", ["%io"]),
        ]),
        op(["%ins"], "place.cell-set", ["%inc", "%inner"]),
        op(["%roc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%rounds", ["%m"], [
            call("%rc", "%lt", ["%m", "%R"]),
            iff("%ro", "%rc", [
                call("%ra", "%inner", ["%zero"]),
                call("%m2", "%plus", ["%m", "%one"]),
                op(["%rl"], "place.cell-get", ["%roc"]),
                call("%rz", "%rl", ["%m2"], tail=True),
                op([], "scf.yield", ["%rz"]),
            ], [call("%pmr", "%pm", []), op([], "scf.yield", ["%m"])]),
            op([], "core.return", ["%ro"]),
        ]),
        op(["%ros"], "place.cell-set", ["%roc", "%rounds"]),
    ]
    ops += timed([call("%rres", "%rounds", ["%zero"])], "%rres")
    return ops


def main():
    a = sys.argv[1:]
    depth = 0
    if "--depth" in a:
        i = a.index("--depth")
        depth = int(a[i + 1])
        del a[i:i + 2]
    kind = a[0]
    if kind == "switch":
        body = unit_switch(int(a[1]), depth)
    elif kind == "enter":
        body = unit_enter(int(a[1]), depth)
    elif kind == "switchc":
        body = unit_switchc(int(a[1]), depth)
    elif kind == "mem":
        body = unit_mem(int(a[1]), depth)
    elif kind == "pool":
        body = unit_pool()
    elif kind == "rr":
        body = unit_rr(int(a[1]), int(a[2]), depth)
    else:
        sys.exit("kind?")
    body.append(op([], "scf.yield", ["%o7"] if kind != "mem" else ["%o9"]))
    out = []
    ind = "    "
    i_unit = nid()
    out.append("(op [] unit.scheme [] :regions [")
    out.append("  (region")
    pr_block(block([], body), ind, out)
    out.append("  )")
    cs = sorted(consts, key=consts.get)
    out.append("] :attrs {:consts " + val(cs) + ' :forms 1 :kind :program :name ""}' + f" :id {i_unit})")
    head = f'(core/unit {{:next-id {ids[0] + 1} :source {{:crop :core :sample "probe-704-{kind}"}}}})'
    print(head)
    print("\n".join(out))


main()
