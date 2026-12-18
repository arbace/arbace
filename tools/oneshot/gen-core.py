#!/usr/bin/env python3
# Queue 704's probes (tools/oneshot/oneshot.sh): core units (doc/core/SPEC.md §18, §19) of a generator on :one captures, run by the core's evaluator
# (go/arbace/coremanaged) on the one-shot route (iter.Pull) or the heap route (--one-shot heap). The shape is
# test/core/kernel/managed-oneshot.core's: a yield a capture :one whose region aborts to the prompt carrying %k and the value,
# next a prompt whose region resumes %k (tail), so one coroutine is one generator.
#
#   gen-core.py switch M        one generator, M round trips (a resume and a suspend each), timed in the unit
#   gen-core.py switchw M       switch, the generator's body in a dc.wind, each next in a consumer's wind and handler (779)
#   gen-core.py mem N           N generators started and left suspended at their first yield (measured before and after)
#   gen-core.py enter M         M prompts of the one-shot tag whose region returns at once (a handler entered and left)
#   gen-core.py rr N R          N generators live, R rounds over all of them (N*R round trips), the rounds timed in the unit
#   gen-core.py pool            the pool's control (queue 711): a continuation of an ended region resumed after its worker
#                               was reused must trap
#   gen-core.py ... --depth D   each generator calls D nested non-tail frames before it starts yielding
#   gen-core.py grid [NAME]     queue 748's differential grid: the names, or one shape's unit (test/core/kernel/oneshot-grid.txt)
#   gen-core.py poolmax N       N generators suspended at once, then each ended, twice: the pool's 64 (queue 748)
#   gen-core.py killpool N      N handlers left by an abort with nothing pending: each kill's worker pooled (queue 748)
#   gen-core.py lastco N        a one-shot region's N-slot value dropped: no ended coroutine holds it (queue 748)
#   gen-core.py passthru N      N generators an abort to an outer one-shot prompt passes through: killed with it (queue 748)
#
# tools/oneshot/gen_core.ae is this generator on Arbace (queue 748), its units byte for byte these: bin/core-kernel
# managed-sample runs it, since the gate's steps run no host python3 at check time; a change to one is a change to both.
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


def windr(res, body_ops):
    # res = dc.wind with empty before and after around body_ops (which end with core.return)
    a, b = res + "b", res + "a"
    return op([res], "dc.wind", [], [block([], [op([a], "core.undef", []), op([], "core.return", [a])]), block([], body_ops),
                                     block([], [op([b], "core.undef", []), op([], "core.return", [b])])])


def unit_switchw(m, depth):
    # as switch, the generator's body inside its own dc.wind and each next inside a consumer's dc.wind and
    # with-exception-handler: every resume rebases the generator's wind entry onto the consumer's list and the consumer's
    # handler with it (queue 779, H2: a used :one continuation's wind list and handler stack let go)
    ops = prelude(depth) + [prim("%weh", "with-exception-handler", [2, 2, "n"]), const("%M", str(m)),
                            closure("%hdl", ["%e"], [op([], "core.return", ["%e"])]),
                            op(["%first"], "dc.prompt", [], [block([], [
                                windr("%sw", [call("%wz", "%dp", ["%depth"]), op([], "core.return", ["%wz"])]),
                                op([], "scf.yield", ["%sw"])])], {"tag": "gen"})]
    ops += [
        op(["%loopc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%loop", ["%r", "%n"], [
            call("%c", "%lt", ["%n", "%M"]),
            iff("%out", "%c", [
                closure("%th", [], nxt("%tr", "%r", "%a") + [op([], "core.return", ["%tr"])]),
                windr("%r2", [call("%wh", "%weh", ["%hdl", "%th"]), op([], "core.return", ["%wh"])]),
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


# --- queue 748's differential grid (gen-core.py grid NAME): every one-shot shape, run on the heap frames and on the
# coroutines (bin/lib/core/managed-sample judges each against test/core/kernel/oneshot-grid.txt, its expected output).
# Each unit prints one line and ends with %o7.

_n = [0]


def u(p):
    _n[0] += 1
    return f"%{p}{_n[0]}"


def gprims():
    return [
        prim("%display", "display", [1, 2, "n"]),
        prim("%newline", "newline", [0, 1, "n"]),
        prim("%plus", "+", [0, -1, "2n"]),
        prim("%lt", "<", [2, -1, "2n"]),
        prim("%cons", "cons", [2, 2, "n"]),
        prim("%callcc", "call-with-current-continuation", [1, 1, "n"]),
        prim("%weh", "with-exception-handler", [2, 2, "n"]),
        prim("%raise", "raise", [1, 1, "n"]),
        prim("%sort", "list-sort", [2, 2, "n"]),
        const("%zero", "0"),
        const("%one", "1"),
        const("%two", "2"),
        const("%hundred", "100"),
    ]


def yield_cl(tag="gen"):
    return closure("%yield", ["%v"], [
        op(["%sent"], "dc.capture", [], [block(["%k"], [
            op([], "dc.abort", [], [block([], [
                op(["%p"], "obj.new", ["%k", "%v"], attrs={"class": "yielded"}),
                op([], "scf.yield", ["%p"]),
            ])], {"tag": tag}),
        ])], {"shots": ":one", "tag": tag}),
        op([], "core.return", ["%sent"]),
    ])


def dummy_capture(tag):
    # a closure never called whose capture puts TAG among the one-shot tags (the coroutines' with --one-shot coro)
    k = u("dk")
    return closure(u("dummy"), [], [
        op([u("dv")], "dc.capture", [], [block([k], [op([], "scf.yield", [k])])], {"shots": ":one", "tag": tag}),
        op([u("dr")], "core.undef", []),
        op([], "core.return", [f"%dr{_n[0]}"]),
    ])


def say(text):
    c, r = u("s"), u("sd")
    return [const(c, q(text)), call(r, "%display", [c])]


def show(v):
    return [call(u("sh"), "%display", [v])]


def undef_ret():
    x = u("ud")
    return [op([x], "core.undef", []), op([], "core.return", [x])]


def wind(res, body_ops, after_ops):
    a = u("wa")
    return op([res], "dc.wind", [], [block([], undef_ret()), block([], body_ops),
                                     block([], after_ops + [op([a], "core.undef", []), op([], "core.return", [a])])])


def abort_with(tag, ops_value, v):
    return op([], "dc.abort", [], [block([], ops_value + [op([], "scf.yield", [v])])], {"tag": tag})


def gen_next(res, r):
    kk, uu, x = u("kk"), u("uu"), u("x")
    return [op([kk], "obj.get", [r], attrs={"field": 0}), op([uu], "core.undef", []),
            op([res], "dc.prompt", [], [block([], [op([x], "dc.resume", [kk, uu], attrs={"tail": True}),
                                                   op([], "scf.yield", [x])])], {"tag": "gen"})]


def end(ops):
    return ops + [call("%o7", "%newline", [])]


def grid_try_wind():
    # HIGH 1: a generator's region left by an abort to a try prompt (a tag no capture takes) after a resume: its wind's
    # after runs (finally), then the handler
    b = u("boom")
    ops = gprims() + [yield_cl(),
        op(["%first"], "dc.prompt", [], [block([], [
            wind("%w", [call("%y1", "%yield", ["%one"]), abort_with("exn", [const(b, q("boom"))], b)], say("cleanup ")),
            op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
        op(["%r"], "dc.prompt", [], [block([], gen_next("%x", "%first") + [op([], "scf.yield", ["%x"])])], {"tag": "exn"}),
    ] + show("%r") + say(" caught")
    return end(ops)


def grid_try_wind0():
    # HIGH 1, the region's first run: the abort leaves the generator before its first yield
    b = u("boom")
    ops = gprims() + [yield_cl(),
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%g"], "dc.prompt", [], [block([], [
                wind("%w", [abort_with("exn", [const(b, q("boom0"))], b)], say("cleanup ")),
                op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
            op([], "scf.yield", ["%g"])])], {"tag": "exn"}),
    ] + show("%r") + say(" caught")
    return end(ops)


def grid_guard():
    # HIGH 1 through si: guard's shape (call/cc around with-exception-handler, the handler escaping), the generator raising
    b = u("boom")
    ops = gprims() + [yield_cl(),
        op(["%E"], "place.cell", [], attrs={"unassigned": True}),
        op(["%first"], "dc.prompt", [], [block([], [
            wind("%w", [call("%y1", "%yield", ["%one"]), const(b, q("boom")), call("%rz", "%raise", [b]),
                        op([], "core.return", ["%rz"])], say("cleanup ")),
            op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
        closure("%handler", ["%e"], [op(["%esc"], "place.cell-get", ["%E"]), call("%hz", "%esc", ["%e"], tail=True),
                                     op([], "core.return", ["%hz"])]),
        closure("%thunk", [], gen_next("%tx", "%first") + [op([], "core.return", ["%tx"])]),
        closure("%body", ["%k0"], [op(["%es"], "place.cell-set", ["%E", "%k0"]),
                                   call("%bz", "%weh", ["%handler", "%thunk"], tail=True), op([], "core.return", ["%bz"])]),
        call("%r", "%callcc", ["%body"]),
    ] + show("%r")
    return end(ops)


def grid_callcc():
    # HIGH 1 through si: a call/cc escape out of a resumed generator
    o = u("out")
    ops = gprims() + [yield_cl(),
        op(["%E"], "place.cell", [], attrs={"unassigned": True}),
        op(["%first"], "dc.prompt", [], [block([], [
            wind("%w", [call("%y1", "%yield", ["%one"]), op(["%esc"], "place.cell-get", ["%E"]), const(o, q("out")),
                        call("%ez", "%esc", [o]), op([], "core.return", ["%ez"])], say("cleanup ")),
            op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
        closure("%body", ["%k0"], [op(["%es"], "place.cell-set", ["%E", "%k0"])] + gen_next("%bx", "%first") +
                [op([], "core.return", ["%bx"])]),
        call("%r", "%callcc", ["%body"]),
    ] + show("%r")
    return end(ops)


def grid_inregion():
    # MEDIUM 2: §19.3's linear shape (a handler that does not unwind): %k resumed in its capture's own region
    ops = gprims() + [
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%c"], "dc.capture", [], [block(["%k"], [op(["%x"], "dc.resume", ["%k", "%one"], attrs={"tail": True}),
                                                         op([], "scf.yield", ["%x"])])], {"shots": ":one", "tag": "t"}),
            call("%d", "%plus", ["%c", "%one"]),
            op([], "scf.yield", ["%d"])])], {"tag": "t"}),
    ] + show("%r")
    return end(ops)


def grid_inregion_heap_prompt():
    # MEDIUM 2 with a heap prompt ("u", no capture) between the capture and its prompt
    ten = u("ten")
    ops = gprims() + [const(ten, "10"),
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%i"], "dc.prompt", [], [block([], [
                op(["%c"], "dc.capture", [], [block(["%k"], [op(["%x"], "dc.resume", ["%k", "%one"], attrs={"tail": True}),
                                                             op([], "scf.yield", ["%x"])])], {"shots": ":one", "tag": "t"}),
                call("%d", "%plus", ["%c", "%one"]),
                op([], "scf.yield", ["%d"])])], {"tag": "u"}),
            call("%e", "%plus", ["%i", ten]),
            op([], "scf.yield", ["%e"])])], {"tag": "t"}),
    ] + show("%r")
    return end(ops)


def grid_inregion_nested():
    # MEDIUM 2 across another one-shot prompt ("u", a one-shot tag too): the continuation spans u's region
    ten = u("ten")
    ops = gprims() + [const(ten, "10"), dummy_capture("u"),
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%i"], "dc.prompt", [], [block([], [
                op(["%c"], "dc.capture", [], [block(["%k"], [op(["%x"], "dc.resume", ["%k", "%one"], attrs={"tail": True}),
                                                             op([], "scf.yield", ["%x"])])], {"shots": ":one", "tag": "t"}),
                call("%d", "%plus", ["%c", "%one"]),
                op([], "scf.yield", ["%d"])])], {"tag": "u"}),
            call("%e", "%plus", ["%i", ten]),
            op([], "scf.yield", ["%e"])])], {"tag": "t"}),
    ] + show("%r")
    return end(ops)


def grid_sort():
    # MEDIUM 3: a yield inside a Go primitive's callback (list-sort's comparator), the consumer iterating to the end
    lst = u("lst")
    ops = gprims() + [yield_cl(), const(lst, "(3 1 2)"),
        closure("%cmp", ["%a", "%b"], [call("%pr", "%cons", ["%a", "%b"]), call("%cy", "%yield", ["%pr"]),
                                       call("%cl", "%lt", ["%a", "%b"], tail=True), op([], "core.return", ["%cl"])]),
        op(["%first"], "dc.prompt", [], [block([], [call("%sorted", "%sort", ["%cmp", lst]),
                                                     op(["%fin"], "obj.new", ["%sorted"], attrs={"class": "end"}),
                                                     op([], "scf.yield", ["%fin"])])], {"tag": "gen"}),
        op(["%loopc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%loop", ["%rr"], [
            op(["%is"], "obj.is", ["%rr"], attrs={"class": "yielded"}),
            iff("%out", "%is", say("y") + gen_next("%r2", "%rr") + [
                op(["%l"], "place.cell-get", ["%loopc"]), call("%lz", "%l", ["%r2"], tail=True), op([], "scf.yield", ["%lz"])],
                [op(["%fv"], "obj.get", ["%rr"], attrs={"field": 0}), call("%fz", "%display", ["%fv"], tail=True),
                 op([], "scf.yield", ["%fz"])]),
            op([], "core.return", ["%out"])]),
        op(["%ls"], "place.cell-set", ["%loopc", "%loop"]),
        call("%run", "%loop", ["%first"]),
    ]
    return end(ops)


def grid_late():
    # CR7-OS7: a :one continuation resumed after its capture's region returned
    ops = gprims() + [
        op(["%C"], "place.cell", [], attrs={"unassigned": True}),
        op(["%a"], "dc.prompt", [], [block([], [
            op(["%s"], "dc.capture", [], [block(["%k"], [op(["%cs"], "place.cell-set", ["%C", "%k"]),
                                                         op([], "scf.yield", ["%one"])])], {"shots": ":one", "tag": "gen"}),
            op([], "scf.yield", ["%s"])])], {"tag": "gen"}),
    ] + show("%a") + say(" ") + [
        op(["%kl"], "place.cell-get", ["%C"]), op(["%ul"], "core.undef", []),
        op(["%r"], "dc.prompt", [], [block([], [op(["%x"], "dc.resume", ["%kl", "%ul"], attrs={"tail": True}),
                                                 op([], "scf.yield", ["%x"])])], {"tag": "gen"}),
    ] + show("%r")
    return end(ops)


def grid_redrive():
    # MEDIUM 4: b's continuation resumed to its end, then a's continuation, which spans b's region, resumed
    ops = gprims() + [
        op(["%C"], "place.cell", [], attrs={"unassigned": True}),
        op(["%ka"], "dc.prompt", [], [block([], [
            op(["%rb"], "dc.prompt", [], [block([], [
                op(["%r"], "dc.capture", [], [block(["%kb"], [
                    op(["%cs"], "place.cell-set", ["%C", "%kb"]),
                    op(["%ra"], "dc.capture", [], [block(["%k"], [abort_with("a", [], "%k")])], {"shots": ":one", "tag": "a"}),
                    op([], "scf.yield", ["%ra"])])], {"shots": ":one", "tag": "b"}),
                call("%s", "%plus", ["%r", "%hundred"]),
                op([], "scf.yield", ["%s"])])], {"tag": "b"}),
            op([], "scf.yield", ["%rb"])])], {"tag": "a"}),
        op(["%kb2"], "place.cell-get", ["%C"]),
        op(["%x"], "dc.prompt", [], [block([], [op(["%x1"], "dc.resume", ["%kb2", "%one"], attrs={"tail": True}),
                                                 op([], "scf.yield", ["%x1"])])], {"tag": "b"}),
    ] + show("%x") + say(" ") + [
        op(["%y"], "dc.prompt", [], [block([], [op(["%y1"], "dc.resume", ["%ka", "%two"], attrs={"tail": True}),
                                                 op([], "scf.yield", ["%y1"])])], {"tag": "a"}),
    ] + show("%y")
    return end(ops)


def grid_twice():
    # an escaped :one continuation resumed twice: the trap on both
    ops = gprims() + [yield_cl(),
        op(["%first"], "dc.prompt", [], [block([], [call("%y1", "%yield", ["%one"]), op([], "scf.yield", ["%y1"])])],
           {"tag": "gen"}),
    ] + gen_next("%a", "%first") + show("%a") + gen_next("%b", "%first") + show("%b")
    return end(ops)


def grid_outer_abort():
    # an abort with no capture to an outer one-shot prompt, from a resumed generator inside it: the generator's after runs
    x = u("x")
    ops = gprims() + [yield_cl(), dummy_capture("o"),
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%g"], "dc.prompt", [], [block([], [
                wind("%w", [call("%y1", "%yield", ["%one"]), abort_with("o", [const(x, q("x"))], x)], say("c")),
                op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
        ] + gen_next("%gx", "%g") + [op([], "scf.yield", ["%gx"])])], {"tag": "o"}),
    ] + show("%r")
    return end(ops)


def grid_effect():
    # a handler that does not unwind, as an effect: perform captures :one to the handler's prompt and aborts with %k and the
    # value; the handler resumes %k with the value doubled (OCaml's continue), twice
    ops = gprims() + [
        closure("%perform", ["%v"], [
            op(["%pv"], "dc.capture", [], [block(["%k"], [
                abort_with("eff", [op(["%pp"], "obj.new", ["%k", "%v"], attrs={"class": "op"})], "%pp")])],
               {"shots": ":one", "tag": "eff"}),
            op([], "core.return", ["%pv"])]),
        op(["%hc"], "place.cell", [], attrs={"unassigned": True}),
        closure("%handle", ["%res"], [
            op(["%isop"], "obj.is", ["%res"], attrs={"class": "op"}),
            iff("%ho", "%isop", [
                op(["%hk"], "obj.get", ["%res"], attrs={"field": 0}), op(["%hv"], "obj.get", ["%res"], attrs={"field": 1}),
                call("%h2", "%plus", ["%hv", "%hv"]),
                op(["%hn"], "dc.prompt", [], [block([], [op(["%hx"], "dc.resume", ["%hk", "%h2"], attrs={"tail": True}),
                                                          op([], "scf.yield", ["%hx"])])], {"tag": "eff"}),
                op(["%hl"], "place.cell-get", ["%hc"]), call("%hz", "%hl", ["%hn"], tail=True), op([], "scf.yield", ["%hz"])],
                [op([], "scf.yield", ["%res"])]),
            op([], "core.return", ["%ho"])]),
        op(["%hs"], "place.cell-set", ["%hc", "%handle"]),
        op(["%r0"], "dc.prompt", [], [block([], [call("%p1", "%perform", ["%one"]), call("%p2", "%perform", ["%two"]),
                                                  call("%ps", "%plus", ["%p1", "%p2"]), op([], "scf.yield", ["%ps"])])],
           {"tag": "eff"}),
        call("%r", "%handle", ["%r0"]),
    ] + show("%r")
    return end(ops)


def grid_consumer_wind():
    # the review's test gap 5: the consumer's next inside its own dc.wind, the generator's yields inside its (each after says
    # which); the heap route's rebasing bound (§19.8) shared by both routes
    ops = gprims() + [yield_cl(),
        op(["%first"], "dc.prompt", [], [block([], [
            wind("%w", [call("%y1", "%yield", ["%one"]), call("%y2", "%yield", ["%two"]), op([], "core.return", ["%y2"])],
                 say("g")),
            op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
        wind("%cw", gen_next("%x", "%first") + [op(["%xv"], "obj.get", ["%x"], attrs={"field": 1})] + show("%xv") +
             [op([], "core.return", ["%x"])], say("a")),
    ] + gen_next("%y", "%cw") + show("%y")
    return end(ops)


def abort_resume(res, r):
    kk, uu, x = u("kk"), u("uu"), u("x")
    return [op([kk], "obj.get", [r], attrs={"field": 0}), op([uu], "core.undef", []),
            op([res], "dc.prompt", [], [block([], say("z") + [
                op([], "dc.abort", [], [block([], [op([x], "dc.resume", [kk, uu], attrs={"tail": True}),
                                                   op([], "scf.yield", [x])])], {"tag": "gen"})])], {"tag": "gen"})]


def grid_abort_resume():
    # the review's test gap 3: next as an abort whose region resumes %k at once (kAbort's fast path on the heap frames: the
    # continuation put on the prompt, base == p), then the same %k so resumed again: the trap
    ops = gprims() + [yield_cl(),
        op(["%first"], "dc.prompt", [], [block([], [call("%y1", "%yield", ["%one"]), call("%y2", "%yield", ["%two"]),
                                                     op([], "scf.yield", ["%y2"])])], {"tag": "gen"}),
    ] + abort_resume("%a", "%first") + [op(["%av"], "obj.get", ["%a"], attrs={"field": 1})] + show("%av") + \
        abort_resume("%b", "%first") + show("%b")
    return end(ops)


def windba(res, before, body_ops, after):
    # res = dc.wind whose before and after display their labels
    return op([res], "dc.wind", [], [block([], say(before) + undef_ret()), block([], body_ops), block([], say(after) + undef_ret())])


def grid_w3_stale_wind():
    # queue 779, H1: a generator started inside a wind X since left, resumed outside X, leaves its own wind G normally (its
    # winds rebased onto the resumer's list), then the consumer aborts to an outer prompt: X's after must not run again
    e = u("esc")
    ops = gprims() + [yield_cl(),
        windba("%first", "X<", [
            op(["%g"], "dc.prompt", [], [block([], [
                windba("%w", "g<", [call("%y1", "%yield", ["%one"]), op([], "core.return", ["%y1"])], ">g"),
                op([], "scf.yield", ["%w"])])], {"tag": "gen"}),
            op([], "core.return", ["%g"])], ">X"),
        op(["%r"], "dc.prompt", [], [block([], gen_next("%nv", "%first") + show("%nv") +
                                           [abort_with("exn", [const(e, q("esc"))], e)])], {"tag": "exn"}),
    ] + show("%r")
    return end(ops)


def grid_w3b_stale_yield():
    # queue 779, H1: the same, the generator yielding again after leaving G: the yield's abort must not run X's after
    ops = gprims() + [yield_cl(),
        windba("%first", "X<", [
            op(["%g"], "dc.prompt", [], [block([], [
                windba("%w", "g<", [call("%y1", "%yield", ["%one"]), op([], "core.return", ["%y1"])], ">g"),
                call("%y2", "%yield", ["%two"]),
                op([], "scf.yield", ["%y2"])])], {"tag": "gen"}),
            op([], "core.return", ["%g"])], ">X"),
    ] + gen_next("%nv", "%first") + [op(["%vv"], "obj.get", ["%nv"], attrs={"field": 1})] + show("%vv")
    return end(ops)


def grid_w_inregion():
    # queue 779, H1: %k resumed (not in tail) in its capture's region with a wind between the capture and its prompt: the
    # resumed copy leaves its wind normally; back in the region, still inside the wind, an abort to "exn" leaves it again
    ops = gprims() + [
        op(["%r"], "dc.prompt", [], [block([], [
            op(["%pq"], "dc.prompt", [], [block([], [
                windba("%w", "b", [
                    op(["%c"], "dc.capture", [], [block(["%kq"], [op(["%x"], "dc.resume", ["%kq", "%one"])] + show("%x") +
                                                                 [abort_with("exn", [], "%two")])],
                       {"shots": ":one", "tag": "t"})] + show("%c") + [op([], "core.return", ["%c"])], "a"),
                op([], "scf.yield", ["%w"])])], {"tag": "t"}),
            op([], "scf.yield", ["%pq"])])], {"tag": "exn"}),
    ] + show("%r")
    return end(ops)


def grid_plain_prim():
    # queue 779, M2: an abort's region whose only call is a primitive (list-sort) whose comparator aborts to the same tag: the
    # region runs at its prompt (§19.1), so the comparator's abort reaches that prompt
    xs, lst = u("xs"), u("lst")
    ops = gprims() + [yield_cl(), const(lst, "(2 1)"),
        closure("%cmp", ["%a", "%b"], [abort_with("gen", [const(xs, q("x"))], xs)]),
        op(["%r"], "dc.prompt", [], [block([], [
            op([], "dc.abort", [], [block([], [call("%sr", "%sort", ["%cmp", lst]), op([], "scf.yield", ["%sr"])])],
               {"tag": "gen"})])], {"tag": "gen"}),
    ] + show("%r")
    return end(ops)


def grid_late_nested():
    # queue 779, M1: CR7-OS7's shape through a same-tag prompt in the capture's region (the checker refuses it since 779):
    # the carrying abort lands inside the region, which returns normally; %k, boxed, is resumed after
    ops = gprims() + [
        op(["%C"], "place.cell", [], attrs={"unassigned": True}),
        op(["%a"], "dc.prompt", [], [block([], [
            op(["%s"], "dc.capture", [], [block(["%kq"], [
                op(["%q"], "dc.prompt", [], [block([], [
                    abort_with("gen", [op(["%bx"], "obj.new", ["%kq"], attrs={"class": "box"})], "%bx")])], {"tag": "gen"}),
                op(["%cs"], "place.cell-set", ["%C", "%q"]),
                op([], "scf.yield", ["%one"])])], {"shots": ":one", "tag": "gen"})] + show("%s") +
            [op([], "scf.yield", ["%s"])])], {"tag": "gen"}),
    ] + show("%a") + [
        op(["%bb"], "place.cell-get", ["%C"]), op(["%kl"], "obj.get", ["%bb"], attrs={"field": 0}),
        op(["%r"], "dc.prompt", [], [block([], [op(["%x"], "dc.resume", ["%kl", "%two"], attrs={"tail": True}),
                                                 op([], "scf.yield", ["%x"])])], {"tag": "gen"}),
    ] + show("%r")
    return end(ops)


def grid_tail_skip():
    # queue 779, O1: in a closure, %s = 1 + 1, a display, return %s: %s's one use is the return two steps on, so its step is
    # no tail (the display between must run)
    ops = gprims() + [
        closure("%f", [], [call("%s", "%plus", ["%one", "%one"])] + show("%two") + [op([], "core.return", ["%s"])]),
        call("%a", "%f", []),
    ] + show("%a")
    return end(ops)


def grid_tail_skip2():
    # queue 779, O1: the same with a capture whose region returns: %c's one use is the region's yield past a display
    ops = gprims() + [
        op(["%a"], "dc.prompt", [], [block([], [
            op(["%c"], "dc.capture", [], [block(["%kq"], [op([], "scf.yield", ["%one"])])], {"shots": ":one", "tag": "gen"})] +
            show("%two") + [op([], "scf.yield", ["%c"])])], {"tag": "gen"}),
    ] + show("%a")
    return end(ops)


GRID = {"try-wind": grid_try_wind, "try-wind0": grid_try_wind0, "guard": grid_guard, "callcc": grid_callcc,
        "inregion": grid_inregion, "inregion-heap-prompt": grid_inregion_heap_prompt, "inregion-nested": grid_inregion_nested,
        "sort": grid_sort, "late": grid_late, "redrive": grid_redrive, "twice": grid_twice, "outer-abort": grid_outer_abort,
        "effect": grid_effect, "consumer-wind": grid_consumer_wind, "abort-resume": grid_abort_resume,
        "w3-stale-wind": grid_w3_stale_wind, "w3b-stale-yield": grid_w3b_stale_yield, "w-inregion": grid_w_inregion,
        "plain-prim": grid_plain_prim, "late-nested": grid_late_nested, "tail-skip": grid_tail_skip,
        "tail-skip2": grid_tail_skip2}


# --- queue 748's pool and kill units (managed-sample's rows; managedrun's measure prints goroutines= and workers=)

def count_loop(name, n_const, body_ops):
    # (name i): body_ops (which may read %i), then name (i+1) while i < N, as a tail self call; %i its parameter
    c, l, z, i2, o = u("c"), u("l"), u("z"), u("i2"), u("o")
    return [op([name + "c"], "place.cell", [], attrs={"unassigned": True}),
            closure(name, ["%i"], [call(c, "%lt", ["%i", n_const]),
                                   iff(o, c, body_ops + [call(i2, "%plus", ["%i", "%one"]),
                                                         op([l], "place.cell-get", [name + "c"]),
                                                         call(z, l, [i2], tail=True), op([], "scf.yield", [z])],
                                       [op([], "scf.yield", ["%i"])]),
                                   op([], "core.return", [o])]),
            op([u("cs")], "place.cell-set", [name + "c", name])]


def unit_poolmax(n):
    # N generators suspended at once (each a worker), then each run to its end: the pool keeps 64 workers and stops the
    # rest (measured: goroutines); then N more suspended at once: 64 of their workers the pool's (workers= counts the made)
    ops = gprims() + [yield_cl(), prim("%pm", "probe-measure", [0, 0, "n"]), const("%N", str(n)),
                      op(["%arr"], "obj.array-new", ["%N", "%zero"], attrs={"fill": True})]
    g = u("g0")
    mk = [op([g], "dc.prompt", [], [block([], [call(u("y"), "%yield", ["%one"]), op([], "scf.yield", ["%zero"])])],
             {"tag": "gen"}), op([u("as")], "obj.array-set", ["%arr", "%i", g])]
    r = u("r")
    fin = [op([r], "obj.array-get", ["%arr", "%i"])] + gen_next(u("e"), r)
    ops += count_loop("%mk", "%N", mk) + count_loop("%fin", "%N", fin)
    ops += [call("%pm0", "%pm", []), call("%m1", "%mk", ["%zero"]), call("%f1", "%fin", ["%zero"]), call("%pm1", "%pm", []),
            call("%m2", "%mk", ["%zero"]), call("%pm2", "%pm", []), call("%f2", "%fin", ["%zero"])]
    return end(ops + show("%f2"))


def unit_killpool(n):
    # N handlers each left by an abort with nothing pending (an exception-like effect to a one-shot tag): each kills its
    # coroutine; the killed region's worker goes back to the pool (workers= stays small)
    x = u("x")
    body = [op([u("h")], "dc.prompt", [], [block([], [abort_with("o", [], "%one")])], {"tag": "o"})]
    ops = gprims() + [dummy_capture("o"), prim("%pm", "probe-measure", [0, 0, "n"]), const("%N", str(n))]
    ops += count_loop("%lp", "%N", body)
    ops += [call("%pm0", "%pm", []), call("%r", "%lp", ["%zero"]), call("%pm1", "%pm", [])]
    return end(ops + show("%r"))


def unit_passthru(n):
    # N times: a generator inside a one-shot prompt "o", resumed, aborts to "o" with nothing pending: "o"'s coroutine is
    # killed, and the generator's, which the abort passed through, with it (goroutines= stays flat)
    x = u("x")
    gq = u("gq")
    body = [op([u("ro")], "dc.prompt", [], [block([], [
        op([gq], "dc.prompt", [], [block([], [call(u("y"), "%yield", ["%one"]), abort_with("o", [], "%one")])], {"tag": "gen"}),
    ] + gen_next(x, gq) + [op([], "scf.yield", [x])])], {"tag": "o"})]
    ops = gprims() + [yield_cl(), dummy_capture("o"), prim("%pm", "probe-measure", [0, 0, "n"]), const("%N", str(n))]
    ops += count_loop("%lp", "%N", body)
    ops += [call("%pm0", "%pm", []), call("%r", "%lp", ["%zero"]), call("%pm1", "%pm", [])]
    return end(ops + show("%r"))


def unit_lastco(n):
    # a one-shot prompt's region whose value is an N-slot array, called from a closure that keeps only its length: once the
    # closure returned, nothing should hold the array (an ended coroutine kept as lastCo held its value: queue 748)
    ops = gprims() + [yield_cl(), prim("%pm", "probe-measure", [0, 0, "n"]), const("%N", str(n)),
        closure("%f", [], [
            op(["%a"], "dc.prompt", [], [block([], [op(["%arr"], "obj.array-new", ["%N", "%zero"], attrs={"fill": True}),
                                                     op([], "scf.yield", ["%arr"])])], {"tag": "gen"}),
            op(["%al"], "obj.array-len", ["%a"]), op([], "core.return", ["%al"])]),
        call("%pm0", "%pm", []), call("%r", "%f", []), call("%pm1", "%pm", [])]
    return end(ops + show("%r"))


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
    elif kind == "switchw":
        body = unit_switchw(int(a[1]), depth)
    elif kind == "switchc":
        body = unit_switchc(int(a[1]), depth)
    elif kind == "mem":
        body = unit_mem(int(a[1]), depth)
    elif kind == "pool":
        body = unit_pool()
    elif kind == "rr":
        body = unit_rr(int(a[1]), int(a[2]), depth)
    elif kind == "poolmax":
        body = unit_poolmax(int(a[1]))
    elif kind == "killpool":
        body = unit_killpool(int(a[1]))
    elif kind == "lastco":
        body = unit_lastco(int(a[1]))
    elif kind == "passthru":
        body = unit_passthru(int(a[1]))
    elif kind == "grid":
        if len(a) < 2:
            print(" ".join(GRID))
            return
        body = GRID[a[1]]()
        kind = "grid-" + a[1]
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
