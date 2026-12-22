# What stayed in arbace-2026

The fresh repository began on 2026-12-14 as the tree of arbace-2026's tag `arbace-2026-final` (commit `f24b1345a3526401bb435204737429e77f9d41b3`, tree
`955ca43229fb95baf7f20da1b4c025ac796c6215`; https://github.com/arbace/arbace-2026), with no history, then trimmed in its second commit (the cut's entry in
doc/JOURNAL.md at the tag `arbace-reaps-18-crops-v1`; doc/GREAT-GREAT-SURVEY.md §4, §5; GGS13-GGS16 (a)). This index lists the
documents the trim left in arbace-2026, each
readable at the final tag. A path that a kept document, record or comment cites and this tree lacks is one of these, or one of the
box's files (below); a commit SHA cited in a kept document is an arbace-2026 commit (`bin/arbace-2026 show SHA:PATH`).

## The documents (GGS16 (a): cited by no code, record, CLAUDE.md, README or open agenda item; and the box's surveys, GGS13 (a))

| Document | What it was | At the final tag |
|---|---|---|
| doc/go/BOX-SURVEY.md | the box: go-whim's VMM for Arbace, survey and plan | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/go/BOX-SURVEY.md |
| doc/go/HOST-VM-SURVEY.md | the host VM and the box: their boundaries | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/go/HOST-VM-SURVEY.md |
| doc/go/KERNEL-USER-SURVEY.md | a kernel and a user part in the box | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/go/KERNEL-USER-SURVEY.md |
| doc/go/PROCESS-SPEC.md | the kernel and processes in the box: the process model | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/go/PROCESS-SPEC.md |
| doc/IOS-REPL-SURVEY.md | the UI experiments: a touch terminal for the REPL (macOS, iOS) | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/IOS-REPL-SURVEY.md |
| doc/GO-FORMS-REPL-SURVEY.md | Go forms at the REPL, survey (goi's beginning) | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/GO-FORMS-REPL-SURVEY.md |
| doc/REPR-HASKELL-SURVEY.md | repr/haskell's first survey | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/REPR-HASKELL-SURVEY.md |
| doc/classes/COMPILER-NOTES.md | the Java forms compiler's implementation notes (the JVM era) | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/classes/COMPILER-NOTES.md |
| doc/classes/NATIVE-ATTR.md | the native attribution provider's first notes | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/classes/NATIVE-ATTR.md |
| doc/cpp/CC1PLUS-SURVEY.md | GCC's C++ front end built by Arbace, for the dg check (2026-11-20) | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/cpp/CC1PLUS-SURVEY.md |
| doc/go/MARMOT-SURVEY.md | marmot, survey | https://github.com/arbace/arbace-2026/blob/arbace-2026-final/doc/go/MARMOT-SURVEY.md |

The journals of arbace-2026 are at its tags: `arbace-2026-final`'s doc/JOURNAL.md (2026-12-08 to the cut), then those the
agenda's "History" lists.

## The box (GGS13 (a), GGS14 (a))

The box, Arbace built with TamaGo as a guest of its own monitor (parked 2026-10-26), left at the trim, and will become a project of
its own: `box/` (the monitor, the launcher, the board, the test guests, purego), the scripts `bin/box-*`, `tamago/goos/`, its
records (`test/arbace-box-results.edn`, `test/oracle/known-go-box-amd64.edn`, `test/goi/box.txt`, `test/goi/check-box-*.edn`,
`test/box-build/`), `tools/chrootrun` and `tools/elfsyms`, jrt's `GOOS=tamago` files (`go/arbace/jrt/{hostbox,netbox,spawn,
management}_tamago.ae`), `overlay/go/syscall{.ae,/}`, `arbace/box/{elf,print,rebuild}.ae`, `bin/arbace-go --build --box` and
`bin/goi check --box`. Its seven arm64 assembly files stay as the assembly crop's corpus `test/asm/corpora/a64-box/`. What of the box
the core still uses stays, entangled and deferred (CLAUDE.md, "Parked and entangled").
