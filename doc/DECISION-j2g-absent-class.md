# Decision: j2g's refusal of a class absent from the world entirely

Open since 2026-12-01 (journal, "j2g: a method refused alone (j2g-method-refuse-1201)", alternative (2); AGENDA, open
decisions). Prepared 2026-12-06 at n2-1205 4d3145804, read-only: no build, no gate.

## The question

Since j2g-method-refuse-1201 a *method* whose body fails at a class that is declared but whose header or members did not
resolve (JCS69 (b)'s causes, `world/method-refusal` over `world/named-cause`) is refused alone: its Go body panics with
`J2g_Missing` ("method p.C.m(desc) was refused by j2g: WHY"), and the rest of the class is translated. When the body
names a class that *no* source declares (no forms, jrt, edge or A8 declaration: `Unable to resolve class: X`,
`Unable to resolve symbol: X/m`, `Unknown class X`), the whole class is still refused (J2G-SPEC §4.1). Should that
case be refused at the method too?

## The facts

**The Ghidra demo.** Measured from the j2g reports kept on disk (`:analysis-failures`, `:refused`, `:refused-methods`):

| job | report | classes | outside declared (A8) | refused (stubbed / dropped) | absent-class refusals | methods refused alone |
|---|---|---|---|---|---|---|
| G2 round 3 | `n2-1205/.tmp/night/junitg2-3/j2g` | 55,934 | 1,838 | 2 / 50 | 0 | 0 |
| G3 sleighexport | `next/target/arbace-go/programs/sleighexport/j2g` | 57,803 | 1,851 | 179 / 526 | 0 | 0 |
| G4 fifth try | `keep/worktrees-1206b/g4-census-1206/fifth` | 54,964 | 2,511 | 25 / 151 | 0 | 0 |

- Every refusal in G2 and G3, and 171 of G4's 176, is "superclass X unavailable": a class *built on* a class outside the
  world (Swing's `JLabel`, `JDialog`, ...). That is a class-level fact, and no option here touches it. G4's other five are
  one class pruned by A30 and four analysis failures that name no absent class (`setPaint` overloads, `Cannot convert`,
  `Bad set!`: j2g-paint-1206's work).
- The case cannot arise in G2-G5, because their plans build `:java` projects with `:outside [:platform :class-path]`
  (A8, A8b). javac compiled the sources against the same platform and jars, so every name a body uses is declared,
  outside the world when not in it, and its operations throw when reached. That mechanism is what took G1's analysis
  from 1,835 failing classes to 20 (demo repo, plan/G1.md, the A8 row). G5 inherits G4's plan.
- G1 job 2 (ANTLR, `plan/antlr-tool.edn`) is the one demo program without `:outside`. Its report was not kept. The
  journal records one method refused alone, `ST.inspect` (the declared-but-unresolved case, already covered). In the
  ST4, antlr and antlr-runtime sources jars, only `org.stringtemplate.v4.gui`'s five classes name java.awt or
  javax.swing, and each names them in its members, which is a class-level failure. No non-GUI method names Swing directly.
  Its run passes, and it is judged 28 of 30 with 2 in GJ1. Jobs 3 and 4 use `:outside` (sleigh-1657: 0 absent).

**Java's conformance check, compiled level** (`test/java/check-compiled.edn`: 3,330 rows, 12 `:refused`):
- 7 rows are `members: Unknown type: ...` (JDI, `HotSpotDiagnosticMXBean`, `VMOption`, dynalink). That is a class-level
  failure, unchanged by any option.
- 1 row is an overload failure (`getBundle`).
- 4 rows are a method body naming an absent class, every one in `main`:
  - t03557, `MetalLookAndFeel`;
  - t04833, `ModuleDescriptor/newModule`;
  - t07834, `Bootstrap/virtualMachineManager`;
  - t07951, `RelationServiceMBean`.
- Refused at the method, those 4 would build, and `main` would throw at once: `:refused` becomes `:fail` and no test
  passes. All 4 are n/a by design. t04833, t07834 and t07951 are listed by id in `:design-also-compiled-na`. t03557 is
  classed only by `:desktop`'s `javax\.swing` match, so it stays classed only if the method's why keeps
  `name-import`'s "(the import javax.swing.plaf.metal.MetalLookAndFeel)". The raw message `method-refusal` records
  today lacks it.

**The program samples.** Of the 23 in `test/programs/`, only `refusals` exercises the case. ui.Tool's `paint` does
`(java.awt.Robot.)`, and the run expects `tool stubbed: true` ("class ui.Tool was refused by j2g"). ui.Panel (a
Clipboard field) is a members failure, so it is dropped under every option. `outside` already shows the alternative: the
same kind of code under `:outside`, translated, each operation throwing when reached, its runs `reach` and `reach-jar`
the negative controls.

**The ambiguity is real.** `Unable to resolve symbol: nosuchlocal`, the fixture's control `p.Typo` (a genuine fault,
refused whole), has the same shape as t04833's `Unable to resolve symbol: ModuleDescriptor/newModule`. The analyzer
throws the same message for an unknown local, an unknown var and an absent class's static member
(`analyze.ae` 1537). `world.ae`'s `unresolved-re` captures only the simple name.

**In sum:** the case arises in 0 of the demo's measured programs and in 4 of 3,330 compiled-level tests. Each of those 4
fails in `main` and is n/a by design. No judged result of G1-G4, or of Java's check, would change under any option.

## The options

**(a) Keep the class refusal for absent classes, as today.**
- Risk: none new. A typo or a misresolved symbol keeps showing as a refusal in `:refused`, not as a run-time throw.
- Benefit: none lost in practice (the facts above).
- Changes in `refusals`: none.
- Work: close the question. J2G-SPEC §4.1 already states the rule. Add a journal entry and drop it from AGENDA's open
  decisions. No key moves.

**(b) Refuse the method alone for every absent-class failure.**
- Risk: high. The three messages also come from an unknown local or var (Typo's shape) and from the analyzer resolving
  a symbol wrongly, so a translator fault becomes a silent `J2g_Missing` on a path the tests may not take.
  `:refused-methods` shows it, but the run builds.
- Benefit: 0 programs measured. The 4 Java tests move from `:refused` to `:fail`.
- Changes in `refusals`: ui.Tool translates, `version` returns, and `main.out`'s `tool stubbed: true` becomes `tool: tool 1`.
  The sample loses its only reached refused class (`:stubbed` empty). It needs rewriting: a run reaching `paint` for the
  method message, and a constructor naming Robot to keep a stubbed class.
- Work:
  - code: `world/method-refusal` (a second predicate on `unresolved-re`), with `name-import` applied to the why;
  - tests: `refusemethod` fixture cases (an absent class, alone; Typo still whole) and the `refusals` rewrite;
  - docs: J2G-SPEC §4.1;
  - records: four compiled rows at the next full run;
  - keys: gate_key and javac's keys move (arbace/j2g is embedded).

**(c) Refuse the method alone only for a qualified name, given or through an import, of a known platform package.**
- Risk: low to medium. A typo of a simple name with no import stays a class refusal. A misresolved symbol that happens to
  qualify still hides, and a package-prefix list is a heuristic beside A8, which can answer from the platform's class
  files themselves.
- Benefit: as (b), 0 programs measured.
- Changes in `refusals`: the same as (b). `java.awt.Robot` is fully qualified in the forms, so the sample flips too.
- Work: (b)'s, plus the package table (or an `arbace.j2g.outside` lookup, which needs the platform at analysis time
  even without `--outside-platform`). The same keys move.

**(d) Declare the platform, not refuse less: offer `:outside [:platform]` to Java-forms programs.**
- The idea: absent stays a class refusal. A program written as Java forms (no `:java` project) that means to name the
  platform opts in with a top-level `:outside [:platform]`. `bin/arbace-go` passes j2g's existing `--outside-platform`,
  and the class translates with *each operation* on Robot throwing when reached. That is finer than a method refusal, and
  the throw names the source.
- Risk: lowest. A class becomes an outside declaration only if the platform's class file has it, so a typo cannot pass.
  The mechanism is A8's, proven on G1-G4.
- Benefit: 0 programs today (none asks). It is the path if one does, and it is what `:java` projects already have.
- Changes in `refusals`: none. It stays the no-`:outside` control. One new run, or a sibling sample with the opt-in,
  would show the throw.
- Work: about 20 lines in `bin/arbace-go`'s program build (the forms branch of `outside.args`), one sample or run, and
  BUILD.md and J2G-SPEC §4.1. gate_key moves (a build script). The translations of the runtime and javac do not move.

## Recommendation: (a) now, with (d) named as the remedy

Close the question with (a). The class refusal for absent classes stays by design, J2G-SPEC §4.1 as written. Record
in the journal that a program naming platform classes declares them with `:outside` (A8), and that (d) extends this to
Java-forms programs when one needs it.

Reasons:
- The benefit is nil on every measured program. A8 already covers the real case, javax.swing in Ghidra, at the finer
  operation granularity.
- The cost of (b) and (c) is a class of translator faults turning into silent run-time throws, and the messages cannot
  tell a local typo from an absent class.
- (b) and (c) would also rewrite the one sample that codifies the refusal, for no judged change. (d) costs nothing until
  a program asks for it.
