# Dead ends

Things that look like the right place and are not, with what each cost. `NOTES
.md` has the rest; these are the ones most likely to be reached for again.

Structural facts, each of which has wasted a session:

- `VarVersionsProcessor.simpleMerge` merges versions of one slot and
  special-cases a null against an `OBJECT`. It is called from nowhere. The
  merging that runs is `VarDefinitionHelper.mergeVars`.
- `StackVarsProcessor`'s inlining paths all require `left.isStack()`, and its
  `options.inlineRegularVars` escape hatch is never set by anything.
- `DecompilerContext.CURRENT_METHOD_WRAPPER` is set by `ClassWriter`, so it
  reads null inside `MethodProcessor` -- which is where most passes run.
  `CURRENT_VAR_PROCESSOR` used to be set by nothing at all; `MethodProcessor`
  now sets it before `processStatement`, and it is the way to reach
  `getVarOriginalIndex` from a pass that has no `VarProcessor` in hand.
- `Statement.getTopParent()` throws during decomposition: the statements
  `DomHelper` is assembling do not yet chain to the RootStatement, so a rule
  running from `findGeneralStatement` or an `isHead` cannot reach the method
  that way. `DecompilerContext.CURRENT_METHOD_SEQUENCE`, set by
  `MethodProcessor` at entry, is the instruction sequence for those passes.
- The `incorporate-returns` option is read through `getOption` but has no
  `OptionParser` entry, so `--incorporate-returns=0` is parsed as a file name and
  the pass runs anyway.
- The LVT is attached to `VarExprent`s inside `simplifyStackVars`, after
  `simplifyStackVarsStatement` has run, so `getLVT()` is null during simplify and
  the method's own `getLocalVariableAttr()` has to be consulted instead.
- `setPhantom` is set only by `SwitchExpressionHelper`, so the phantom branch of
  `processEdgesWithNext` has nothing to do with String switches.

Measured failures:

- Declining `prettifyIf`'s flatten when the else starts at a lower offset gives
  `AbstractExecutorService.invokeAll` a variable-merging failure and this
  project's own `ControlFlowGraph` an unreachable statement. The flattening is
  not cosmetic -- later passes depend on the trailing code being a sibling.
  Narrowing the refusal to a plain block ending in a return does not help.
- Guarding `MergeHelper.reorderIf` on bytecode order turns `while (i >= matchlen
  && !seencomma)` into `while (true) { if (...) }` in `FilePermission`: the
  reorder is what lets a loop condition collapse.
- Folding the leading if of a `do {} while` into the loop condition is real
  (`BitSieve.sieveSearch`) and every guard tried is worse than doing nothing --
  a conditional back edge anywhere, the loop's last instruction, and "a
  conditional back edge and no goto back edge", which is what `Gen.genLoop`
  distinguishes, are all 4 classes gained against 9 lost. `KeepAliveStream
  .awaitEof` and `JavaKeyStore` are among the losses and neither is explained.
- `matchFor` taking its update from `getLastDirectData`, which descends into the
  last child of an if, was recorded here as giving `URLEncoder.encode` an update
  the source has inside an else, with the defect "upstream of `matchFor`".
  **The symptom is gone**: `java/net/URLEncoder` is IDENTICAL on both corpora and
  its `while (i < s.length())` is recovered as a `while` with the
  `flushToStringBuilder` call in the else, exactly as written. Nothing was done
  to fix it, so either an unrelated change did, or the note was wrong. Keep the
  shape in mind if `getLastDirectData` misbehaves again, but there is no live
  carrier to work from.
- `StackVarsProcessor.simplifyStackVar` removing an assignment whose target
  version is never read loses `String digestName = algorithm;` in
  `DigestAuthentication.setAlgorithmNames`. Neither `getLVT()`, which is null
  there, nor `isStack()` separates it from the case the branch exists for;
  declining when neither side is a stack variable costs rt 951 errors to 1040
  across 70 files.
- Folding two consecutive assignments with equal right sides into a chain
  (`var6 = var7 = var2;` in `ByteBuffer`) reproduces from a repro and is 1 class
  against 4 new errors in `jdk/internal/icu/impl/NormalizerImpl`.
- `!(a || b)` and `!a && !b` compile to identical instructions, verified byte for
  byte, so no measurement here can justify touching that shape. Check that first
  for any negation.
- Declining a merge to recover an empty branch yields nested ifs, which compile
  back to the same `&&`. Guarding `collapseIfIf` on there being an instruction
  between the two conditions catches the shape and gains nothing for the same
  reason; guarding it on the goto without the loop-head condition splits genuine
  `||` chains in ten of this project's own files.
- Scanning a whole switch range for any goto-to-next instead of asking the last
  real case's range end costs 10 files on each sweep, and `range.end + 1` is
  inside the goto rather than at an instruction start, so it never fires.
- Retyping a boolean constant in `adjustConstType` rather than at the comparison
  produces `write(fd, src, position, (boolean)0, ...)` across the corpus: 49 new
  errors in 20 files.
- Narrowing the `GENVAR` binding refusal to type variables with a non-Object
  bound removes six redundant casts in `DynamicConstantDesc` and costs the rt
  movement it was worth.
- Feeding `nameFoldedConstants` the Class pool entries nothing else references
  is 2 classes gained against 16 lost: `checkcast`, `instanceof`, `anewarray`
  and class literals leave exactly the same trace as a folded constant's
  qualifier, and `MethodHandles$Lookup.PRIVATE` is 2. Restricting the matched
  value to outside +/-255 for those owners and excluding owners the existing
  rules already have gets to 0 gained and 0 lost.
- Adding `CATCH_ALL` to `findFirstBlock`'s try-descent, so a declaration used
  only inside a try-with-finally lands inside the try, is 0 classes and rewrites
  8 of this project's own files.
- Descending `findFirstBlock` into the single if branch that uses a variable,
  so a do-while's condition variable is declared inside the branch rather than
  above the if, needs the if's own condition exprents checked as well as the
  head block's vars (`(i = this.index) >= 0` folded into the condition is 55
  errors over 8 files otherwise), and is then 0 gained against 1 lost.
- Moving trailing *statements* out of a then-branch whose else exits, the way
  `trailingExit` moves exprents, is 0 gained against 1 lost: `getOffset` over
  the else picks up the merged method-exit offsets so its maximum is past
  everything, and both the candidate's minimum and its basic-block start are
  two bytes below the else's because the branch's own goto is attributed to
  them.
- Gating the anonymous diamond on `newType.isGeneric()` fails, because the type
  is not generic -- the `<>` is a single argument that never resolved -- and
  consulting `getGenericArgs()` early means calling `getInferredExprType`, which
  has side effects.
- Reordering a *pattern* switch's case groups by median offset is 3 classes
  gained against 6 errors on both sweeps -- `CompactNumberFormat` 4 and
  `NamedKeyFactory` 2 -- and anchoring the groups carrying a type pattern and
  the one carrying `defaultEdge` is not enough to prevent it. The failure is
  `this case label is dominated by a preceding case label` plus `cannot find
  symbol`: `case BigDecimal bd when bi.bitLength() < 64` moves in front of
  `case BigInteger bi` and takes the guard that references `bi` with it.
  `reorderCases` permutes `caseGuards` only under `this.caseGuards.size() > i`,
  so the guard list misaligns with the case index whenever it is shorter; fix
  that alignment before trying again.
- Tightening `pairExitIf`'s single-exit branch to require the trailing exit to
  be the next offset in the method changes nothing, because
  `Runtime$Version.comparePre`'s else is not built by `pairExitIf` at all --
  `IfHelper.reorderIf` makes the tail an else whenever the branch and the tail
  both have a direct end edge, with no bytecode-order test.
- Splitting a merged empty case group is a dead end **twice over and then not**.
  At render time, emitting one jump per label puts them all at the group's
  position, where the second label's group belongs elsewhere in the body.
  Structurally by destination alone -- one group per distinct switch-instruction
  destination, refusing pattern switches and any group whose single successor is
  a regular type-1 fall-through -- it is 4 classes gained against **12 compile
  errors on each corpus**, `java/util/regex/Pattern` 0 to 11 and
  `java/lang/VirtualThread` 0 to 1, all `unreachable statement`. What works is
  `splitJumpCases` in `RULES.md`, which adds the condition those attempts were
  missing: the group must be an **empty block inside the switch** whose single
  successor is an explicit break or continue out of it. A group whose case edges
  leave the head directly is a different shape -- `caseStatements` holds a
  statement that is not a child, the edges are already `CONTINUE`, and giving the
  extra label a fresh block leaves that block with no continue destination to
  flatten to unless the head's own edge is retyped to a plain type-1 edge and its
  closure unregistered, which is what the second arm of `splitJumpCases` now
  does. That arm is 0 classes and 0 regressions: `GeneralSubtrees.minimize` gets
  its case group back in the right position and the class still differs
  elsewhere. `GregorianCalendar` and `PatternEntry$Parser` do **not** move with
  it, so they are a third cause, not this one. `PatternEntry$Parser` has since
  been read and is **not** case ordering at all: it is a `char` switch, nothing
  is reordered, and the whole class difference is one missing `goto`.
  `case '&': if (...) break mainLoop; newStrength = RESET; break;` comes back as
  `case '&': label78: { ... break label78; }`, so its break is spelled as a jump
  into the following empty `case '\t':...' ': break;` group and javac collapses
  the two gotos into one. That is the empty-case-group family.
- `hoistOverSlots` onto a SEQUENCE was recorded here as inert -- it computes the
  right target and then `findFirstBlock` walks back down to the first child
  mentioning the variable, finds the plain assignment, and `setDefinition` folds
  the declaration into it. **The diagnosis was right and the verdict was wrong**,
  corrected 2026-08-28: the descent is not the problem, the descent going past
  the neighbour that pinned the hoist is, and `hoistOverSlotsOnce` already knows
  which neighbour that was. `VarDefinitionHelper.boundedFirstBlock` in
  `RULES.md` stops the walk there and is
  `java/util/concurrent/ConcurrentSkipListMap` 23 normalised diff lines to 5,
  0 gained and 0 lost over a 10-file radius on the nine-module corpus. What is
  still true is the scope boundary: letting the walk climb past a `DoStatement`
  or anything `opensScope` names costs twelve classes.
- The `liftedLead` evidence applied to a **switch** is no longer a dead end: it
  is `SwitchStatement.liftedTail` in `RULES.md` and it is worth
  `ChaCha20Cipher`. What the earlier attempt was missing was the descent.
  `IfStatement.trailingTail` steps into the else of a nested if whose then
  throws, and `ChaCha20Cipher`'s open group ends in exactly that, so "with the
  breaks-to-the-end guard, nothing fires" was a statement about the walk and not
  about the shape. The guard itself is real -- without it
  `ObjectStreamClass$FieldReflector`'s group ends in `continue` and the lifted
  `i++` is an `unreachable statement` after the switch -- and so is the second
  one the rule needed, that some *other* group extend past the rest of the open
  one, without which the rule fires on a last group where the two spellings are
  laid out identically. 16 classes have a switch `default:` that moved later and
  only this one moves, so `CtrDrbg` and the rest are a different cause.
- Refusing `buildIff`'s assignment arm when the two arms are *different boxed
  numeric types* was recorded here as 0 gained and 1 lost, on the premise that
  `UnixAsynchronousSocketChannelImpl` writes a promoting ternary. **That premise
  was wrong**: it writes `(Number)Long.valueOf(n) : (Number)Integer.valueOf(n)`,
  and the defect was never in `buildIff` at all but in the render --
  `cond ? Long.valueOf(0L) : Integer.valueOf(0)` is a *numeric* conditional
  under JLS 15.25, so we returned a `Double` where the source returns a `Long`.
  `FunctionExprent.mixedBoxedArms` casts both arms; four files, one line each,
  matching the original character for character.
- Extending `resumesProtectedRange` to **typed** handlers is 0 classes in two
  independent formulations, and the cluster it aims at is 7 classes. javac opens
  a gap in the protected range for an early exit out of any `try`, not only a
  try/finally -- `KDF.getInstance` is `40 76 94` and `79 93 94` against our
  merged `40 93 97`, with an extra `goto` after the `areturn` -- so the evidence
  looks identical to the finally case the rule already reads. Matching handlers
  by target pc instead of by type is 2 files: `SimpleDateFormat` 1232 normalised
  lines to 1175 and `HttpURLConnection` 862 to 938. Allowing a typed
  resumed/covering pair that share an exception class *and* a handler pc, while
  refusing only when some *other* typed handler with a different handler pc
  crosses the condition, is 3 files: `SimpleDateFormat` 954 to 915,
  `SSLServerCertStore` 112 to 108, and `HttpURLConnection` 407 to **470**. No
  class changes sides either way and `verifyConstants` does not move at all. The
  seven classes are `MethodHandleNatives`, `SimpleDateFormat`,
  `LambdaFormEditor`, `KDF`, `FileChannelImpl`, `SSLEngineImpl$DelegatedTask`
  and `SSLSocketImpl`.

  **The conclusion drawn from that -- that whatever blocks the typed case is
  upstream of `reorderIf` -- is wrong, at least for `KDF`.** `ALLIIN_TRACE` over a
  36-line repro puts the change at `FinalPrettifyIfs`, and an instrumented build
  names `IfHelper.pairExitIf`, which has no protected-range guard of any kind;
  `reorderIf` never sees the shape, because at that point the if has no else and
  `resumesProtectedRange` is consulted only under `!noelsestat`. Nothing destroys
  the evidence either: at `markJumpFollows` the table still holds both handlers,
  `[13,23)->28` and `[24,27)->28` on the repro. Two things have to be got right
  to use it. `prettifyIfs` runs from `ClassWriter`, after
  `MethodProcessor.releaseResources()`, so `root.mt.getInstructionSequence()` is
  null there and the answer has to be recorded on the `IfStatement` at
  `markJumpFollows` time. And the gap is on the **other** side from the finally
  case: at that point the if reads `if (obj instanceof KDFSpi) { return ...; }`
  with the debug block as its trailing sibling, so it is the *then-branch* that
  starts at the resumed range's `from` and the *trailing* that the covering range
  ends inside. A guard of that shape does fire and does decline the else -- and
  is still not enough. Declining alone gives `if (c) { return; } S;`, which is
  `36: ifeq 47` against the reference's `36: ifne 53` with the two blocks the
  other way round. The spelling that reproduces `KDF` byte for byte, exception
  table included, is `if (!c) { S; continue; } return ...;` -- so the missing step
  is the negate-and-swap plus an explicit `continue`, not the guard. Verified on
  the repro against a `-g:none` build: `27 50 61` and `53 60 61`, identical.

  **That is now closed, and the cluster was never one cause.** Three rules in
  `RULES.md` read the gap -- `exitResumesRange`/`pairContinueExit`,
  `leadsOutOfRange` and `exitLeavesRange`/`pairTryReturn` -- and `KDF` and
  `SSLSocketImpl` are IDENTICAL on both corpora. Of the rest,
  `MethodHandleNatives` and `LambdaFormEditor` are blocked on an unrecovered
  `for (int i = 0; ; i++)` update: with the update in hand each of their jumps
  is a plain `continue;`, and without it the same jump has to be spelled
  `break label<try>;` and one of the three (the one in the catch) has no
  spelling at all. `Signature` is a `do`-`while` not recovered and its slot and
  range hunks are both consequences. `Inet6AddressImpl.loopbackAddress` has
  **no gap at all** -- `187 195 201` on both sides -- so there is nothing here
  to read, and its assignment is hoisted out of the loop besides.
  `FileChannelImpl`'s tables differ only by a uniform shift and are a
  consequence of hunks elsewhere. Loosening the gap to more than one
  instruction ending in a goto, which is what a `continue` out of a
  try-*with*-finally would look like, changes **zero files** on `rtg` -- true of
  it alone, and it is now in the tree, because with three other changes it is
  what puts `DeprDB`'s label on the `try`.
- **The `-g` corpus carries no evidence about a `final` constant local at all**,
  which settles the entry below. A four-method repro: `final long a = 12L;` and
  `long a = 12L;`, neither read, produce **byte-identical `-g` class files** --
  same `ldc2_w`, same `lstore_2`, same LVT -- while `-g:none` deletes the final
  one's slot and store. A third discriminator was tried and fails as well:
  refusing a constant equal to the type's default gains `IntegerPolynomial25519`'s
  `c19`, `nn2` and `EUC_JP`'s two `inputSize`, and loses `MethodHandleImpl`'s
  eight `final int THIS_MH = 0;` and `QuicKeyManager`'s three
  `final int keyPhase = 0;`, every one written `final` in the source.
- Weakening the `final` local rule to stop it guessing is **18 classes against
  2** and must not be done. `VarDefinitionHelper` marks a local `EXPLICIT_FINAL`
  when it is assigned once from a foldable constant and never read, which
  recovers a *constant variable*: compiled with `-g`, javac keeps the slot and
  the store so a debugger can see it but folds every read, so the store with no
  reads is exactly what a written `final int x = -1;` looks like. It is also
  exactly what a written **non-final** local that is never read looks like, and
  the two are indistinguishable in the `-g` corpus -- `Date.parse` declares
  `int millis = -1;` and `int wst = -1;` and uses neither, and we emit them
  `final`. That matters because `final` on a constant local is a real bytecode
  change and not a spelling: compiled `-g:none`, javac folds the reads *and
  allocates no slot at all*, so the store disappears and every later slot
  shifts. Measured over the 39 files that carry an invented `final` local: **21
  are IDENTICAL with the rule and 3 without it**. `Date` and 12 others pay for
  the 18. The pair that settles it is `sun/security/util/math/intpoly/`:
  `MontgomeryIntegerPolynomialP256` really writes `final long shift1 = 12L;`
  and the rule is right, while `IntegerPolynomial25519` writes
  `long c19 = 0;` and never reads it and the rule is wrong -- same family,
  opposite verdicts, identical evidence. A second agent reached the same place
  from the other side and measured two discriminators. Scanning the instruction
  sequence for a store to the slot is far too coarse -- **39 of the 41 IDENTICAL
  classes in its 61-file blast radius broke**, because the slot is reused.
  Requiring the constant's value to appear elsewhere in the method as a folded
  literal is exact for `c19` and gains it, and loses
  `java/lang/invoke/MethodHandleInfo`, whose `final int ACC_VARARGS = 128;` is
  used only in an `assert(128 == 128)` javac folds away entirely, and
  `MemberName`'s `negs`, which folds into `bits | negs` -> `280` so the literal
  never appears. Net 0.
- "An `else` after an exiting then compiles identically to no `else`", recorded
  below as neutral over seven files, **has an exception**: not when the else is
  an `instanceof` pattern. `FileChannelImpl.transferFailed`'s
  `} else if (cce instanceof ... ace)` costs the catch parameters slot 5 instead
  of 4, and hand-deleting that one `else` makes the file recompile byte for byte.
  The `else` comes from `reorderIf`'s else-building branch, which has no
  bytecode-order test -- and on the general shape there is no evidence to give
  it, so a rule there has to key on the binding.
- Refusing the basic-block fuse across a goto that jumps over an exiting else
  gives `ForkJoinPool.quiescent` the source shape exactly, and a 34-line repro
  recompiles byte for byte -- and it is **0 gained against 12 lost** over 39
  files. `sun/nio/fs/Util.followLinks` has byte for byte **the same shape**
  (`32: goto 58` over two throwing arms to a for-each's `iinc`) with the
  orientation already right, so splitting them inverts its if, and `X509Key`
  loses a try body's worth of statements into the try. **The shape is not
  evidence** -- worth remembering before any other rule keyed on a goto that
  jumps over a branch.
- Relaxing `prettifyIfs`' `insideSwitch` guard -- so `prettifyIf` may flatten an
  `if (c) { throw ...; } else { S }` into `if (c) { throw ...; } S` inside a
  switch case, where the exiting then means no fall-through can be created -- is
  **7 files changed and 0 bytecode difference**. `ChaCha20Cipher`,
  `ObjectInputStream`, `BigDecimal`, `CollSer`, `Pattern`, `ZipInputStream` and
  `OCSPResponse` all recompile byte for byte the same before and after, because
  an `else` after an exiting then compiles identically to no `else` at all. The
  guard is original Vineflower behaviour with no recorded measurement and there
  is now one: it is neutral. What blocks `ChaCha20Cipher` is the switch-level
  absorption above it, not the `else`.
- Relaxing `IfHelper.reorderIf`'s first-arm guard, so that an if whose then
  cannot fall through may still take its trailing siblings as an `else` when the
  bytecode says the siblings come first, is **0 classes gained against 52 lost**
  and must not be done. The target was
  `ConcurrentLinkedDeque.skipDeletedPredecessors`, `25: ifnonnull 39` against our
  `ifnull 40`: the tree is `SEQ(IF(q != null, A), B)` with `A` always exiting, so
  `ifdirect` and `ifdirectpath` are both false and the else is never built. The
  reading is right -- the offsets come from the class file, so `B` before `A`
  means the source wrote `if (q == null) B else A` -- and adding `!ifdirect &&
  !ifdirectpath && trailingElseIsEarlier` does produce exactly that, with
  `swapReversedBranches` then orienting it. It is also **700 of 3388 files**, and
  33 of them stop compiling: the guard is what protects loop recovery, and
  `jdk/internal/util/HexDigits`' `for (int i = 0; i < 16; i++)` comes back as
  `while (true) { if (i < 16) { ...; continue; } DIGITS = digits; return; }`
  because the loop head's trailing exit code is swallowed into the else before
  `MergeHelper` ever sees it. Refusing when the if is the first statement of a
  `DO` body cuts it to 109 files and 0 compile errors, and those 109 are
  **0 gained and 52 lost** -- `ObjectStreamClass`, `StringLatin1`, `Module`,
  `CharsetDecoder` and 48 others. `skipDeletedPredecessors` is not among the
  gains either: the fix orients the outer if correctly and the *inner*
  `p == q` / `p = q` if is the same shape one level down, where `ifdirectpath` is
  true because the then-branch's `continue` targets the loop, so it never fires
  and the class stays differing. Requiring `(elsedirect || elsedirectpath)` as
  well changes nothing -- it is already true in every one of the 700.
- Lifting a **duplicated jump out of an if/else** -- rendering `if (c) { S;
  break; } else { break; }` as `if (c) { S } break;` -- is 1 hunk fixed against
  3 gained. 14 sites in 9 classes carry the shape and it is *not* one cause:
  `URI$Parser`, `String`, `AbstractQueuedSynchronizer` and its Long twin,
  `StampedLock`, `LocaleMatcher` and `FdLibm` all write the trailing break, but
  `NormalizerImpl.combine` genuinely writes `if/else if/else` with a `break` in
  each else, and the rule rewrites it wrongly. Of the nine, five compile
  **identically** either way, so only four can see the change at all:
  `URI$Parser` 10 normalised diff lines to 8 and `String`, `NormalizerImpl` and
  `ConcurrentSkipListMap` each one hunk worse, every one of them an extra
  `goto` where the enclosing `while (true)`'s body now ends in a bare `break`.
  No class changes sides either way. The shape comes from
  `IfHelper.pairTrailingJumpIf`, whose whole evidence is `isJumpFollows` being
  false, and that evidence is true of both readings; the render-time version
  (`IfStatement.duplicatedJump`, comparing the rendered else against the tail of
  the rendered then) is parked at `/tmp/r22wt2/elsebreak.patch`. What is missing
  is a discriminator, not machinery.
- Rendering arrow cases for a *pattern* switch, by teaching `appendCaseValue` a
  label whose value is an `INSTANCEOF` `FunctionExprent` and dropping
  `writesArrowCases`' `isPattern()` refusal, was 0 classes gained against 1 newly
  differing (`jdk/internal/foreign/abi/x64/sysv/TypeClass`). **The loss is gone
  and the gain still is too**, re-measured 2026-08-27 with `sharedArmScope` in
  place: `TypeClass` is IDENTICAL with the change and without it, and the arrow
  path also needs the `when` guard appended, which the original attempt did not
  write. It buys nothing because the carrier does not reach it --
  `ClassPrinterImpl.toXml` renders in arrow form and `toYaml` does not, its first
  arm ending in an `if`/`else` with no explicit exit so `leavesArm` refuses. No
  blast radius was priced. What is measured is three probes, so treat the
  paragraph as "the recorded loss did not reproduce", not as a clearance.
- Tightening `IfHelper.writesEmptyThen`'s `elsestat == null` arm is a net loss
  in three formulations and does not fix what it was aimed at. That arm accepts
  a goto after the condition landing anywhere past the then-branch, and it
  fires at **261 sites on `rtg`** -- 112 where the goto lands exactly past the
  branch, 17 where it does not, and **132 where the branch has no usable end at
  all**, `branch.length() - 1` not being an instruction start. Requiring the
  goto to land exactly past the branch is **0 gained against 25 lost** on `rtg`
  and 13 on `rt`; refusing when the destination is an enclosing statement's exit
  is **0 against 30**; resolving the goto chain from the offset past the branch
  is **0 against 4** over 5 files, and the one file it aims at,
  `com/sun/tools/javac/parser/JavacParser`, goes **5 code hunks to 6** -- the
  plain render merges the two jumps into one `if_acmpeq` where the reference has
  `if_acmpne L ; goto L`. What was missing is the render that puts a **copy of
  the enclosing exit** into the then, and that is now `IfStatement
  .copiedExitEdge` in `RULES.md`, keyed on whether the offset past the branch
  reaches the goto's destination through a chain -- one site on the whole
  corpus. Note also that `writesEmptyThen` is not a claim about the source:
  `java/util/zip/ZipEntry.setExtra0` writes `if (csize == ZIP64_MAGICVAL) { if
  (off + 16 > len) break; ... }` and only the empty-then spelling reproduces its
  bytecode.
- Letting `IfStatement.liftedRegion`'s cut land on a **statement boundary**, so
  that no lead exprent is left inside the `if`, is 4 files and **2 compile
  errors plus 4 `$AL` markers**. `sun/security/provider/certpath/OCSPResponse`
  is `variable responseStatus might not have been initialized` and
  `sun/security/ssl/CertificateMessage$T13CertificateConsumer` is `missing
  return statement`, and `PBES2Parameters` and `VirtualThread` come back with
  methods the decompiler gives up on. Moving a whole statement out of a branch
  changes what definite assignment and the return analysis can see, where
  moving it out *after* a surviving lead exprent does not. Those four are the
  entire remaining if-side population of the shape on `rtg`, so the cluster is
  4 classes and all four need something better than the cut.

## The five-agent round on the complement corpus (2026-09-01)

- **Repairing a for-each element's declaration instead of refusing the
  resugaring.** The three `bad initializer for for-loop` errors render as
  `for (b : bytes)` with no type, because the element's declaration was hoisted
  over a `try` and `DoStatement.toJava` writes a non-definition `VarExprent` as
  its bare name. Pinning the declaration back into the header fixes all three
  and passes every measure -- radius 3 files, both sweeps clean. It is still the
  wrong fix: the source wrote `for (i = 0; i < len; i++) { b = bytes[i]; ... }`,
  and `matchForEach` should never have resugared it. The cause fix makes the
  symptom fix **inert**, verified on `AnyURIDV` -- `b = bytes[i]` is back and no
  malformed header remains anywhere in the complement. Two agents reached the
  two ends independently in the same round; the symptom fix was reverted.
- **"`getLVT()` is null at `MergeHelper` time, so the index cannot be tested"
  is true and not the end of it.** The obvious gate on `matchForEach`'s array
  branch -- refuse when the index variable has a real `LocalVariableTable` name,
  the way the iterator branch already refuses -- does not fire, because
  `VarProcessor.findLVT` runs later and the index has been remapped to a fresh
  version by then. One agent stopped there after two build-and-probe cycles and
  recorded it as a dead end. It is reachable: go through
  `varproc.getVarOriginalIndex` to the method's own
  `StructLocalVariableTableAttribute`, which is what `isDeclaredLocal` now does.
  A null accessor at the wrong pass is a routing problem, not a missing fact.
- **The gate cannot be a bare "the index has an LVT entry".** A for-each inside
  a lambda body *does* carry entries for its synthetic slots, named `arr$`,
  `len$` and `i$`, so the bare test un-resugars a genuine for-each into an
  indexed loop -- a silent fidelity regression that no error count would have
  caught. The `$` exclusion the iterator branch already carries is required on
  the array branch too.
- **Narrowing a split variable's declaration to its assignment type.** Skipping
  the LVT descriptor in `VarExprent.getDefinitionVarType` when the variable is a
  split-off SSA version takes java.xml 22 errors to 21 with a radius of 1. It
  fixes `ConstantValue` by narrowing and does nothing for `DocumentBuilderImpl`
  or `SAXParserImpl`, where the declaration must come out **wider** than the
  join of the assignments. One fact -- the LVT lower bound on every occurrence
  -- fixes all three in both directions; two builds and one java.xml round to
  learn that a rule pulling one way cannot serve a cluster that needs both.
- **The `checkcast` was never the lever for the split-slot cluster.**
  `FunctionExprent.getInferredExprType` drops a cast when the receiver is
  already a subtype of the cast type, reading the same `getVarType()` the
  declaration should have used, so a guard there looks like the fix. It fires on
  nothing at all in java.net.http, because those casts are **invented by the
  renderer** in `getCastedExprent` and are not `checkcast` instructions. The
  disagreement was upstream in the bounds. One build and one module round.
- **Scoring the capture-conversion witness on receivers alone.** A callee type
  parameter reachable only through a wildcard infers `CAP#1` rather than the
  caller's `T`, so a witness is mandatory -- but only where the value has no
  target type. Scored over every such receiver the predicate is **3 right and 4
  wrong**, writing needless `Set.<OptionScope>copyOf` and `.<T>map(mapper)`.
  Restricted to a chain that is **returned**, it is 3 right and 0 wrong. A
  receiver whose value reaches an assignment or an argument infers fine.
- **A post-pass in `VarDefinitionHelper` cannot see local class definitions.**
  `NestedClassProcessor.setLocalClassDefinition` inserts them afterwards; an
  instrumented run printed nothing at all. The insertion point has to be chosen
  inside `NestedClassProcessor`, reading the `varDefinitions` that exist by
  then.
- **Three one-liners for the pattern-switch restart, all rejected before
  measurement.** Leaving the restart loop in place re-evaluates the selector on
  every restart with the restart index erased, so `while (true) switch
  (this.getValue(name, true))` never terminates. Bailing out of
  `processStatement` renders the `invokedynamic` as the selector, which does not
  compile, and `checkExprTypeBounds` then throws "Invalid switch case set" --
  one give-up traded for another. Substituting a copy of the outer default body
  for the restart compiles and means the same thing *here* only because that
  default throws, and invents a construct the source does not have.
- **Suppressing `static {}` for an `ACC_INTERFACE` class.** It makes
  `MarlinConst` compile and discards the `getstatic ENABLE_LOGS` reads, so the
  file no longer recompiles to the same bytecode. A visible error traded for a
  silent wrong answer, which is the exact shape this file exists to prevent.
  Inlining from the whole `<clinit>` instead of the first data block is the
  other rejected half: it buys nothing there, because the five empty
  `if (ENABLE_LOGS) { }` statements still have to be written somewhere, and it
  reaches across statements not proved side-effect-free.
- **`!usedInOtherArm` in `scopeSlotSharingCases` does not fix the braced switch
  case on its own.** The bracing comes from the slot-and-name-sharing loop above
  the LVT arm, not from the LVT arm. Kept as a principled guard; the hoist to
  the switch's own `varDefinitions` is what does the work.
- **`IfStatement.liftedRegion`, `liftedLead` and `trailingExit` are not
  involved in the if-branch strand**, though all three carry a
  `hoistedDeclarations` escape hatch that reads like the answer. All three are
  null on the repro: by render time the branch is a real `elsestat` in the tree.
  One instrumented build printing the three at the render decision point.
- **Tail duplication for a reducible-but-undecomposable region: built, measured,
  rejected.** Dropping the `isStatementIrreducible` gate so
  `IrreducibleCFGDeobfuscator.splitIrreducibleNode` also runs on reducible graphs
  is one line, and it *works on the repros* -- `U.fallthrough` comes back with
  the fall-through spelled as a duplicated `r = 1; break;`, which is right. On
  the real classes it is a disaster: all three hit `reducibility == 4` and a
  decompile that took **1.9 s ran past twenty minutes without finishing** at
  `-Xmx4g`, with `jstack` in `findSimpleStatements` -> `collapseNodesToStatement`
  -> `containsStatementStrict` on the graph the five duplication rounds had blown
  up. Turning a loud two-second give-up into an unbounded grind is worse than the
  give-up. This closes direction (a) of the `doc/OPEN-THREADS.md` entry:
  duplication was not the answer, the refusals were.
- **Keying a rule on `upperBoundsMap`, which is the decompiler reading its own
  previous answer as source evidence.** `getInferredExprType` runs more than
  once, and the later pass sees an upper bound the *earlier* inference supplied:
  `ubmap={T=IntPredicate}` on the pass that renders the witness and `ubmap={T=}`
  on the pass that does not. A guard written as `upperBoundsMap.get(arg) == null
  || DUMMY_VAR` therefore decides on its own output, which is the fixpoint hazard
  in CLAUDE.md's "Idempotence" section arriving in the type machinery rather than
  in a rendering rule. `this.isInvocationInstance` is the honest discriminator,
  because it distinguishes a receiver -- which has no source-level target type --
  from an argument or an initializer, which does. Two rebuilds, two decompiles
  and one instrumented run.
- **`rawTarget` is not the "nothing pins this type" guard it looks like.** It
  reads `upperBound != null && !upperBound.isGeneric() && ...`, and a *raw*
  `GenericType` with an empty argument list still answers `isGeneric()` true, so
  the guard is false in exactly the case that needs it.
- **Emitting a type witness whenever a lambda binds a type variable.** It writes
  `Optional.<UnaryOperator<OptionSpec<?>>>of(localContext::mapOptionSpec)` and
  `Map.<String, Supplier<Collection<String>>>of(...)` where the originals have
  neither, javac inferring both from the target type. Both sites compiled, and no
  error count would ever have caught it -- it was caught by scoring against the
  original text, which is the only instrument that sees this class of defect.
- **"Literal-hoisting bails out under memory pressure" -- the diagnosis this
  project carried for half a day, and it was wrong.** No size or element-count
  cap exists anywhere in that path; `freeMemory`, `maxMemory`, `totalMemory`,
  `SoftReference` and `WeakReference` gate no decision in the decompiler at all,
  the only `Runtime.getRuntime()` call being `availableProcessors()`. The real
  mechanism was ten `catch (Throwable)` clauses swallowing `OutOfMemoryError` and
  rendering it as a bytecode dump. Two greps and one `head` overturned it. It had
  been believed because the *symptom* -- one file at 33 KB in one run and 195 KB
  in another -- fits a size cap perfectly, and nobody had asked which of the two
  was the correct output. The 195 KB one has zero Java statements in it.
- **A single class is not enough to reproduce the nondeterminism.**
  `FormatData_th` alone gives one byte-identical answer at 512m, 1g, 2g, 4g and
  8g on the unpatched build. The defect needs a multi-class unit, because peak
  heap scales with the thread count and `ContextUnit.save` holds every wrapper
  across a barrier. That is why every sweep hit it and no repro did. A 524-class
  chunk is the other extreme -- it ran past 25 minutes without finishing, the
  swallow path GC-thrashing -- and the 16 largest classes of one package
  reproduces it in seconds.

## The cast that erases to nothing, and its four gates (2026-09-01)

An unchecked or same-erasure cast emits no `checkcast`, so no naming or pool rule
can recover it; only inference from "the position refuses the expression" can.
The rule works -- 4 firings, 4 right, 0 wrong -- but **each of these four gates
was forced by a measurement, and each names a type the renderer does not
actually know.** A cast-inserting rule cannot be validated by an error count:
every wrong firing below compiled, or was invisible, on some measure.

- **Poly expressions must be excluded.** The first cut fired on diamonds,
  lambdas, method references and generic invocations, whose decompiler-side type
  is a *standalone guess* where javac does target-directed inference. **21 files,
  34 sites, 34 of 34 wrong** -- `Collectors.toCollection((Supplier<List<String>>)
  (ArrayList::new))`, `(Set<PatternDescription>)(Set)(new HashSet<>(join))`.
  Restricting to a variable, a field or a non-generic invocation took the `rtg`
  radius from 21 files to 0.
- **`getGenericSuperType` is not always a substitution.** When the derived type is
  raw it hands back the *supertype's own formal parameters* -- `Collection<E>`,
  `Supplier<T>` -- which is worthless evidence that produced 2 wrong casts in
  `SequencedMap` and 2 accidentally-right ones in `Gatherers`. This is the same
  hazard that cost the for-each rule its `isGeneric()` gate.
- **A type argument may be an erasure rather than a type.** `sweep.sh rt` caught
  `java/util/EnumSet`: without the `LocalVariableTable` the callee's `Class<E>`
  came back `Class<Enum>`, a type variable replaced by its bound, and the rule
  cast to a type javac never wrote. Neutral with debug information and wrong
  without it, exactly as CLAUDE.md warns.
- **The target type handed to the rule may itself be the decompiler's guess.**
  Two forms, both found by a firing census and by no error count.
  `HttpQuicConnection.handleTimeout` renders as `<U> CompletableFuture<U>` while
  its `MethodDescriptor.genericInfo.returnType` says `CompletableFuture<Void>` --
  **a shared descriptor mutated by a lambda of the same erasure**. And at an
  argument of a *generic* callee the parameter type is inference too, which cast
  a `Map.of` key to `(OptionValue<String>)(OptionValue)`.

- **The declaration on the left may be the decompiler's own invention.** On `rt`
  there is no `LocalVariableTable`, so `java/util/stream/DistinctOps$1` got
  `Collection<T> var7 = (Collection<T>)var5.keySet();` where the original is
  `Set<T> keys = map.keySet();` with no cast at all -- the "target type" was a
  type the decompiler had chosen for a variable javac never named. A mismatch
  between the decompiler's declaration and the decompiler's own inference of the
  initializer is never evidence that the source wrote a cast. Caught by an `rt`
  firing census, and by nothing else: it compiles.

The standing lesson is the last two generalised: **this rule's correctness is
bounded by the correctness of the target type it is given**, and four of the five
gates are the renderer admitting it does not know that type. Seven wrong firings
were found in all, every one by scoring against the original source and **none of
them by an error count** -- each compiled cleanly on the corpus that found the
others.
- **Deleting `GenericsProcessor.qualifyChain`'s witness rule outright, which is
  0-right-27-wrong and still load bearing.** The rule marks
  `forceGenericQualfication` on a **type-parameter name-string match between
  unrelated methods** -- chain `[thenCompose, handle]`, and
  `CompletableFuture.thenCompose` happens to declare its own `<U>` -- and the
  scan includes the innermost call itself, so it effectively always fires where
  that call is generic and takes a lambda. Scored against the original it is
  **27 distinct sites, 0 right, 27 wrong**. And yet removing it takes `sweep.sh
  rtg` from **0 errors to 2**: two of the 27 wrong firings compensate for a
  *different* missing witness -- the inner `this.<T>handleAsync(...)` the
  original writes and the decompiler does not emit -- so they are wrong text
  holding `java/util/concurrent/CompletionStage` together. A defect can be
  entirely wrong and still load bearing; check what a removal costs before
  calling it a cleanup.
- **"The class file is not in `flat/`, therefore its signature is unavailable" —
  wrong twice, and it is a standing trap.** The complement corpus excludes the
  primary's nine modules so nothing decompiles twice, so `java.base` and
  `java.util.stream` really are absent from `-e=`. But `util/JrtFinder` resolves
  `java.*` from `jrt:/`, signature and all. `LineReaderImpl` was filed as
  unreachable on this reasoning and then fixed, its defect reproducing on a
  standalone 14-line class with no complement context; `CfgFile` was filed the
  same way, and a probe during a real complement decompile printed
  `CTXPROBE java/util/stream/Stream sig=Ljava/util/stream/Stream;<T>` and
  `iterator()Ljava/util/Iterator; signature=Ljava/util/Iterator;<T>`. **Ask
  `StructContext` before concluding the evidence is missing.**
- **`ApplicationBuilder`'s dropped `(U)` cast: CLOSED 2026-09-02, and the entry
  below is kept because its reasoning was half right and the half that was wrong
  is the instructive part.** No *refusal* rule can reach it -- at the return that
  should carry the cast the target type and the value's type are both `Launcher`,
  so the position does not refuse -- and no *witness* can either, because
  `Stream.map`'s `R` is in the return type so `.<U>map(l -> l)` does not compile.
  Both stand. What was wrong was concluding the evidence was destroyed from the
  lambda having no `LocalVariableTypeTable`: the enclosing method's frame carries
  `newLaunchers Ljava/util/List<TU;>;`, the decompiler already reads it, and the
  fix propagates the disagreement between that declaration and its own inference
  of the initializer back into the identity lambda.
- **The decompiler's own inference of an initializer is only readable with a
  neutral bound.** `right.getInferredExprType(leftType)` returns `List<U>` -- the
  target answers its own question, which is the "target type is itself the
  decompiler's inference" trap in its purest form. `getInferredExprType(null)`
  returns `List<Launcher>`, and that one call is the entire evidence for the rule
  above. **And that call is not free**: its side effects survive a following call
  with the real bound, and running it on every candidate meant 2429 extra
  inference passes on `rtg` alone, so any rule needing it must reach it through
  structural gates first.
- **"The `reduce` accumulator's `LocalVariableTypeTable` entry is being dropped
  to a raw `Result`" -- there is no such entry.** This was carried in a brief as
  the most promising remaining evidence in the whole complement, and `javap -p -v`
  on `OptionsProcessor$OptionsConverter.lambda$convert$1(Result, Result)` shows
  a `LocalVariableTable` followed immediately by `StackMapTable`: **javac emits
  no `LocalVariableTypeTable` for that method at all.** Nothing is being
  discarded; the generic type is not in the class file. The only place `Options`
  appears as the element type is a `checkcast` inside `lambda$convert$2`, two
  lambdas away from the identity argument. And the diamond alone provably does
  not help -- `Result.ofValue(new ArrayList<Options>())` unifies `U` to
  `Result<ArrayList<Options>>`, which the combiner's `toList()` then contradicts.
  Read the attribute before asserting that a pass is throwing it away.
- **Extending the slot-0 clear to parameter slots: built, measured, rejected.**
  Clojure clears parameters for GC too, and dropping those is a large
  readability win there -- 1447 firings over a 400-class sample, files carrying
  an `x`-suffixed clear-clone 311 to 38, and one `invoke` collapsing from five
  statements to a single `return`. It buys almost nothing on the floor (2382
  errors to 2359, because they already compiled) and on `rtg` it **fires 46
  times and damages 34 platform files**: `JavacParser` loses four `typeArgs =
  null;` where javac's own source has ten of them literally, `BigDecimal` loses
  `unscaledVal = null;`, `CompletableFuture` loses `r = null;` and its enclosing
  `if` collapses, `ResourceBundle`'s `cause = null;` becomes a bare `;` -- the
  dropped-exit signature -- and `JavacTrees` loses an else branch outright.
  **A liveness gate does not rescue it**: those are hand-written GC clears in
  the platform's own source and are never read again either, so they are
  byte-for-byte the same evidence as Clojure's. The distinction does not exist
  in the class file at that point in the pipeline. The one discriminator that
  would work is upstream -- Clojure's clear is preceded by an `aload` of the
  *same* slot whose result is still on the operand stack and is consumed after
  the store, which javac never emits -- and `StackVarsProcessor` has already
  inlined that shape by the time the pass runs, so reaching it means an earlier
  pass or a fact recorded off the instruction sequence the way
  `IfHelper.recordJumpOffsets` does.

**Splicing a nested `SequenceStatement` into the caller's list to fix the
Clojure binding escape: CLOSED 2026-09-02, and the entry is kept because the
cost it names was the symptom of a rule one level down.** The splice is right
and the 5 arities it cost were `ifCore` reading the flat list as though the
nested statement's boundary had never existed. Threading an explicit `Rest
after` through `seq`/`ifCore` instead of flattening keeps the boundary: a
fall-through arm passes `null` as its own continuation, so it stops at the end of
the list it is in and the shared remainder is bound once. What the count could
not say, and the output could, is that the flat splice was **wrong** and not
merely expensive -- `clojure.zip/insert-left` came out as `(if (seq? map__9689)
<the normalised map> <the whole body>)`, returning the destructuring's own value
on the then arm. Read the emitted form before pricing a structural change by its
arity count. The original entry follows.

**Splicing a nested `SequenceStatement` into the caller's list to fix the
Clojure binding escape (2026-09-02).** `CloiureBody.seq`'s nested-statement arm
does `bind(inner.merge, v, rest)`, and when the merge is read once `bind`
inlines `v` at the read site, shrinking the scope of any `(let [...])` `v`
emitted during its own fold. `clojure.zip/up` came out with `vec__9647` bound
inside a value and read outside it. The obvious fix is structural -- splice the
inner statement's children into the caller's list so the CPS chains properly --
and it does fix the scope. It costs **5 arities**, because `ifCore`'s "the else
arm fell through, so the continuation *is* the else arm" then swallows the whole
rest of the method instead of just the arm: `zip$up` went `ct=32.0/o10000
ce=41.0/o10000`. Reaching it means redesigning `ifCore` to stop the else arm at
the merge assignment, which is a different piece of work. What is in the tree is
a detector that degrades the body instead, 8 firings.

**Believing a placeholder count is a count of unsolved problems
(2026-09-02).** Two independent patches each left `clojure.zip/down` a
placeholder, for two different stated reasons, and each was measured clean on
its own. Together they unblocked it into a map literal with a duplicate `nil`
key, and `clojure.zip` stopped reading. A placeholder is not a problem parked;
it is a problem *hidden*, and the bug behind it can be in code that neither
patch touches. Two patches that are each clean are not a clean pair -- measure
the combination before committing it.

**Reducing the Compiler for-update oscillation without the statement after the
`try`/`finally` (2026-09-02).** Four reductions, each of them a full build and a
round-trip, and none reproduces: the plain loop with a body-declared variable;
the loop with the `try`/`finally` and nothing after it; a post-loop variable
reusing the counter's slot; and `try`/`catch` or `synchronized` in place of the
`try`/`finally`. The trigger is specifically a statement *after* a
`try`/`finally` inside the loop body, which is the finally handler's duplicated
code reaching the scope arithmetic. Reducing a loop-rule bug, start from the
handler shape rather than from the loop.

**Relaxing `ifCore`'s merge equality to the original slot: built, measured,
rejected (2026-09-03).** `if branches merge on different variables` refuses when
the two arms end assigning different `VarVersionPair`s, and instrumenting the
site says that in **18 of the 24 methods that reach it the two pairs resolve to
the same original slot, 10000, the stack base** -- two SSA versions of one stack
merge, which reads like an equality test that is simply too strict. It is not.
Accepting them, gated on both versions being unread so that the `if` is in
statement position, recovers 6 methods and **`clojure.core/print-sequential` is
wrong**: the source's `(if (zero? print-length) (.write w "...") (do (print-one
x w) ...))` comes out `(do (if (zero? print-length) (do (.write w "...") nil)
nil) (do (print-one x w) (if xs ... (recur ...))))`, which prints an element
after the ellipsis. That is the exact defect `reaches(arm, fallTo)` was added on
2026-09-03 to prevent, arriving by a different door: the then arm leaves the
loop, so appending the continuation to both arms is wrong, and the merge refusal
is the last guard standing once `reaches` has already declined.
`clojure/test/junit$start-element` is right under the same rule, so the family is
mixed and a count of recoveries says nothing.

**And the obvious gate recovers nothing.** Adding `reaches(then, fallTo) &&
reaches(els, fallTo)` to the relaxation rejects **all 46 firings**, which follows:
`ifCore` only reaches the merge comparison after the `thenFalls != elseFalls`
block has already tested `reaches` on the non-falling arm and been refused. A
narrower rule needs evidence that separates `start-element` from
`print-sequential`, and neither the merge slots, the read counts, nor the
fall-through flags do -- all 13 of the unread same-slot firings carry
`tf=false ef=true`, `reads 0/0`.

**Accepting a discarded statement value in `CloiureBody.seq` (2026-09-03).**
Three builds, all net losses, on the cluster where a statement's value is
rendered and then dropped. Blanket `joinArm(v, seq(stats, i + 1, k, after))`
with the merge path's escaped-binding guard: census 166/139 to **187/161**, 6
bodies fixed against **34 newly failing**, all `infinite loop that is not a
recur`. The same wrapped in a speculative render restoring `env`, `k` and
`lets`, falling back to the old refusal: **193/167**. The same plus snapshots of
`envHits`, `arrays`, `seqs` and `loopInits`: **byte-identical output** to the
previous, which is the useful part -- **the state leak is not what costs the
bodies**. `destvec*`, recovered by the loop-opener rule in the same round, went
back to a placeholder under all three.

**And the blanket form emits wrong code that no count showed.**
`clojure.core/pr-on` came out `(do (if *print-dup* (do (print-dup x w) nil) nil)
(do (print-method x w) nil))` -- **both printers run**. `thenFalls = ct.merge ==
null && ct.reached` does not consult the arm's successor edge, and the then arm
breaks past the fall-through. Correcting it with `reaches(arm, fallTo)` fixes
`pr-on`'s text and makes the census worse still: **214/183**, `if branches
merge` 8 to 29, `infinite loop` 0 to 28.

The common cause is worth more than the three attempts: **`fail()` is sticky for
the whole body while `ifCore` renders arms speculatively**, so any path that gets
*further* can poison a body that previously rendered. Reaching this cluster
wants a render that can fail locally without ending the body, not another
predicate at the refusal site.

**Dropping both dead merges instead of unifying them, in `CloiureBody.ifCore`
(2026-09-03).** When the two arms of an `if` merge into different variables that
nothing reads, setting `ct.merge = ce.merge = null` renders every one of the
nine `cloiure/pprint$pprint_*$fn__1` bodies correctly and takes the placeholder
census **86 to 71**. It is still wrong. With both merges null and neither arm
reached, `ifCore` returns `iff` and leaves `k.reached` false, so `loopValue`
reports the loop as not falling through and the caller emits no continuation:
`cloiure/core$fn__58` -- `(defmethod print-method java.util.regex.Pattern ...)`
-- came back without its closing `(.append w \")`, which is `aload_1; ...;
invokevirtual Writer.append` at 463 in the class file and the last thing the
method does. Nothing in the run said so; the census went down, `iterate.sh` was
clean, and the emitted `.clj` compiled.

Propping that up with a second change -- `loopValue`'s `if (body.reached) return
null` becoming `joinArm(form, seq(stats, i + 1, k, after))` -- restores the
append and takes the census to 68, but it is two rules where one will do:
**keeping one of the two dead merges** sends the render through `bind`, which
has emitted `(do value rest)` for a key read once or less since 2026-09-03, and
the `loopValue` change is then inert. It was reverted.

The instrument that found it was reading the emitted form against the class
file, not any count. `javap -p -c -constants` on the one class, tail 30 lines.

## "if with no arms" is a lost branch, not an empty one (2026-09-03)

**The obvious rule is wrong and the census would not have said so.** `ifCore`
fails with `if with no arms` when both branches fall through, both merges are
null, and both arms render as `nil`. That reads as an `if` contributing nothing
but its condition's side effects, so the rule suggests itself: emit
`(do <cond> <rest>)` where the value is discarded and `(do <cond> nil)` where it
is not. All six sites have the value discarded, so one line would have closed
the family.

Dumped at the fail site over a whole-module decompile, all six:

```
core$cond            cond=(not (next clauses))          then=null              els=null
core$isa_QMARK_      cond=(let [or__1__auto__1 ...])     then=null              els=BASIC_BLOCK/[]
core/server$resolve_fn cond=(not or__1__auto__1)         then=BASIC_BLOCK/[]    els=null
main$repl            cond=((fn [] (try ...)))            then=null              els=BASIC_BLOCK/[]
pprint$format_roman  cond=(empty? digits)                then=null              els=BASIC_BLOCK/[]
pprint$indent$fn__1  cond=(not (pred__1 :current expr__1)) then=BASIC_BLOCK/[]  els=null
pprint$ltrim         cond=(if or__1__auto__1 or__1__auto__1 (not (= (nth s n) c))) then=null els=BASIC_BLOCK/[]
```

`cloiure.pprint/ltrim` is what settles it. Its source is

```clojure
(loop [n 0] (if (or (= n len) (not (= (nth s n) c))) (subs s n) (recur (inc n))))
```

so the arms are `(subs s n)` and `(recur (inc n))` and neither is empty. The
arms the emitter sees are empty because **the real arms are later statements the
two edges jump to**, and `thenFalls && elseFalls` is saying both edges leave this
statement rather than that both arms do nothing. Emitting the condition for
effect and continuing would run *both* arms unconditionally -- a wrong emission
that compiles, which only `behave.sh` could have caught and only where the
battery happens to call that function.

So the family is a structural gap: `ifCore` has to follow the two edges into the
statement list rather than read the sub-statements. That is real work on the
branch orientation, not a rendering tweak, and it should not be attempted with
the census as its measure.
**Seeding catch-variable slots into the `clears` pass's `assigned` set
(2026-09-03).** `cloiure/test$test_var$fn__1` comes back with a spurious
`(let [e nil] ...)` and its catch variable named `e__3` instead of `e`: the
handler's `aconst_null; astore_2` at pc 71 clears the catch parameter
mid-expression, and `CloiureBody`'s clear detection declines it because
`assigned` only ever holds slots written by an `AssignmentExprent`, and a catch
parameter is written by the JVM at handler entry instead. Seeding those slots
looks like the whole fix and is not: `originalSlot` of the `CatchStatement`'s own
variable is **3**, not 2, because the decompiler split the slot around the clear,
so seeding 3 leaves the store to 2 exactly where it was. Reaching it wants
`mapOriginalVarIndices` to say the two are one slot, which is a change to the
variable model rather than to the emitter. The rendering is correct as it stands
-- `e__3` carries the exception and `e` is bound to `nil` and unread -- so this
is a verbosity, not a defect, and it costs one class its byte identity.

**Half of "if with no arms" was not a lost branch at all (2026-09-03).** The
entry above is right about three of the seven and wrong about the other four.
`cloiure/pprint$ltrim`'s arms are not later statements the edges jump to: they
are the arms of the *inner* if of the truthiness pair, which `ifCore`'s truthy
fold rebinds `then` to and then declines to ask about. `IfStatement@102->107
id=35` has `ifstat=null` and `ifedge=t4->19`, a break to the enclosing
`DoStatement@38->127 id=39`'s exit, where `(subs s n)` is; the line
`then != null || inner != null ? 0 : loopJump(is.getIfEdge())` suppressed the
question because `inner != null`. Asking `loopJump(folded.getIfEdge())` recovers
`ltrim`, `core$isa_QMARK_` and `pprint$format_roman` outright and moves
`main$repl` to `recur across try`. The cost of the wrong reading was one dump at
the fail site printing the whole statement tree with ids, edges and `ifstat`/
`elsestat`; that is 20 lines of instrumentation and it should have been the first
thing done rather than the seventh. The remaining three are lost branches and are
priced in `doc/OPEN-THREADS.md`.

**`curExitUses` is not a count of a loop's own exits, and gating the held-exit
rendering on it made `generate-proxy` a placeholder (2026-09-03).** `outside()`
saves `curExitUses` on entry and restores it on the way out, so the increment
`loopExit` makes while rendering an enclosing loop's continuation is rolled back
with the frame that rendered it. A `wrapsSameLoop` pair therefore reads
`uses = 0` on the *outer* of the two even when its exit was taken -- measured,
both the strand-detecting pass and the held pass reported `uses=0` for
`generate-proxy`'s two nested `doseq`s -- so `return uses < 1 ? null : ...` gave
`infinite loop that is not a recur` and turned the wrong emission into a
placeholder rather than into the right one. The condition wants a flag set by the
held `curExitRest` closure itself, which is one `boolean[]` and cannot be undone
by a frame further in. Cost: one build, one decompile and a getenv-gated print of
`d`, `prevLoop`, `wraps`, `shares`, `hold`, `uses` and `strand` at the point
`loopValue` decides -- the same 20 lines of instrumentation that should be the
first move on any of these.
## Reading a stranded recur out of the emitted text (2026-09-03)

**`strandsRecur` on the rendered exit continuation is the obvious detector for a
recur captured by the wrong loop, and it took the arity mismatches from 3 to
24.** It is the text test already used at two `fail` sites -- the string contains
`(recur ` and no `(fn `, `(fn*` or `(loop [` -- and applied in `loopExit` it
fires on almost every nested loop, because a chunked `doseq`'s inner loop
routinely has the *outer* loop's recur in its continuation and that recur needs
the shared wrapper it is sitting in. Hoisting those out cost `cloiure/pprint
/pretty_writer.clj` three `expected 0 got 4` recurs and `cloiure/core.clj`
thirteen more, over a radius of 14 files against the 3 the right rule touches.

The text cannot answer the question. What separates a recur that must escape the
wrapper from one that needs it is **which recursion point it targets**, and that
is the binding list `analyseLoop` recorded -- equal lists for the two halves of a
chunked `doseq`, unequal for a `dotimes` nested in one. See "A recur that belongs
to a loop the text does not enclose" in `doc/RULES.md`.

**Marking the loop that holds the open wrapper is the second wrong answer, and
it is subtler.** With the binding-list test in place, adding the mark to
`openLoop` still broke `cloiure/core$tap-loop`: its `(recur)` is the fn's,
emitted inside the inner chunked loop's continuation, and the outer `doseq`
shares that inner loop's wrapper, so hoisting at the wrapper's own level takes
the outer's four-argument recurs out with it -- `expected 0 got 4` where there
had been a real defect of the opposite sign. The mark belongs on the innermost
`loopExit` frame, which for that class is the outer loop, whose `vector` is null
and whose whole form therefore moves inside a `(do ...)`.

## Dropping the `reached` guard on a one-sided if merge (2026-09-03)

**`ifCore`'s two one-sided merge guards are not conservatism and removing them
prints a placeholder as if it were a value.** The arms are

```java
} else if (ct.merge != null && (!ce.reached || this.dropped(ct.merge))) {
} else if (ce.merge != null && (!ct.reached || this.dropped(ce.merge))) {
```

and the fall-through to `fail("if branches merge on different variables")` under
them is the whole remaining family. Replacing both conditions with the bare
`merge != null` takes the placeholder census **17 to 8** -- all 7 of that family
and one `if with no arms` -- over a radius of 7 files, with `recurchk` clean and
nothing new. **Four of the seven newly rendered bodies are wrong answers that
compile**, and they are one fact.

`ce.reached == true` means the else arm was completed with
`seq(stats, next, ce, null)` and that render **ran off the end of the statement
list**, so the `"nil"` it returned is a stand-in for the enclosing consumer's
continuation and not the arm's value. Emit it and the value is gone:

- `cloiure.test/do-report` is `(report (case (:type m) :fail A :error B m))` and
  came out `(report (do (if (identical? G__1 :fail) A (if (identical? G__1
  :error) B nil)) m))` -- the `case` value discarded and `m` returned always.
- `cloiure.core.server/repl-read`'s `(case input :repl/quit request-exit input)`
  came out `(if (identical? G__1 :repl/quit) request-exit nil)`, which returns
  nil for every form the repl reads.
- `cloiure.core.server/resolve-fn`'s `(or (resolve valf) (when-let ...) (throw
  (Exception. (str "can't resolve: " valf))))` lost the `throw` and became
  `(or A B nil)`.
- `cloiure.pprint/indent`'s `(condp = relative-to :block ... :current ...)` has
  no default and throws where the emission returns nil.

**Two of the seven are right, and they do not separate from the wrong four by
anything `ifCore` can see.** `cloiure.core/parse-boolean` comes back exactly --
its `case` default really is `nil`, so the placeholder and the value coincide --
and `cloiure.core/lift-ns` loses the `(do <loop> nil)` that `doc/RULES.md`
records as a `behave.sh` `val=` line. Dumped at the refusal, all 11 sites have
the same fields: one arm with a merge read once and `reached=false`, the other
with no merge and `reached=true`, `thenFalls=false elseFalls=true`, `after=null`.
Right and wrong are interleaved across both orientations -- `parse-boolean` and
`do-report` are `ct.merge/ceR=true`, `lift-ns` and `resolve-fn` are
`ce.merge/ctR=true`. There is no predicate at that site.

**What the family actually needs is the explicit continuation.** The else arm is
unfinished by construction, and the thing that belongs in it is the caller's
remainder, which `ifCore` is called with as `after` -- `null` at all 11 sites.
Reaching them wants `ifCore` to refuse and the caller to retry with an explicit
`after`, the way the binding-escape detector already turns `seq`'s tight fold
into a threaded one, not another predicate at the refusal.

## Hinting every `cloiure.lang.*` static argument (2026-09-03)

**A hint the target does not need is not free: it is text, and `CloiureSugar`
matches text.** `CloiureBody.interop` was given `inv.getDescriptor()` with no
gate, so every argument of every `cloiure.lang.*` static call got the
descriptor's type. That is **330 tags across 27 of the 45 emitted `.clj`**
against 140 across 13 for the gated form, and the extra 190 are all redundant --
`^java.util.concurrent.Callable` on the `(fn [] ...)` of every `dosync`,
`^cloiure.asm.commons.GeneratorAdapter` on receivers `interop` had already
hinted, `^objects` on `(to-array m)`.

One of them cost a namespace. `cloiure/repl/deps.clj`'s `sync-deps` came back
`([& p__1])` where the original is `([& {:as opts}])`, because
`CloiureSugar`'s map-destructuring walk matches the normalisation `if` by its
rendered text and
`(cloiure.lang.PersistentArrayMap/createAsIfByAssoc ^objects (to-array map__1))`
is not `(cloiure.lang.PersistentArrayMap/createAsIfByAssoc (to-array map__1))`.
`behave.sh` reported it as one `meta=` line, `differ=1` to `2` in that file, and
no other measure moved.

The gate that fixes it is Clojure's own rule rather than a threshold:
`Reflector.getMethods` filters by name and arity and takes a single candidate
with no warning, so hint only when the target class declares more than one
method of that name and arity. Gated, the warning count is **identical** -- 23
emitted against the originals' 43 either way -- so the 190 bought nothing at
all.

## A branch that declares a local cannot be an early return (2026-09-03)

**`CloiureBody.hint` oscillated between two shapes and the difference was a
local declaration inside the branch, not the branch.** Written

```java
if (t.arrayDim != 0) {
    String alias = t.arrayDim == 1 ? arrayAlias(t) : null;
    return alias != null ? alias : "\"" + t.toString().replace('/', '.') + "\"";
}

return switch (t.type) { ... };
```

the round emits `if (t.arrayDim == 0) { ; } else { ... }` -- an empty then-arm,
a bare `;` of the kind `grep -rn '^\s*;$'` is meant to catch, and
`differing_java=1`. Written with the arms the other way round it emits the shape
above, so the two are a period-2 pair. Moving the two lines into their own
`arrayHint(VarType)` and leaving `if (t.arrayDim != 0) { return arrayHint(t); }`
is a fixpoint on the first round.

**One class decompiles in seconds and answers this without a round.** Copying
`CloiureBody*.class` into a directory and passing the module as `-e=` reproduces
the hunk exactly; three shapes were tried in the time one `iterate.sh` takes.

## Every count in the project was clean while `unchecked-long` called itself (2026-09-03)

**The AOT stop position is a measure and none of the others is a substitute for
it.** Passing `Numbers.num`'s descriptor into `argument` routed its argument
through the `castName` branch, which renders an `RT.*Cast` invocation as the
Cloiure coercion fn -- correct at every call site except inside the definition
of that very fn. `cloiure.core/unchecked-long` came back
`(fn* ([x] (cloiure.lang.Numbers/num (unchecked-long x))))` and recursed until
the stack ran out at `cloiure/core.clj:2575:237`.

What it cost to notice: nothing caught it. The placeholder census was 1,
`cljround.sh` was on its baseline with `0 newly differ`, `cljsubst.sh` was **up**
at 42 of 45, `behave.sh` was `differ=2 val=2`, and all four sweeps were 0 errors
and 0 regressed -- because `core.clj` never loads in any of them and the AOT is
the only thing that compiles it. `grep -n 'Caused by'
build/rounds/1/build/aot.log | tail -2` is one line and is now part of the gate;
on master it reads `cloiure/core/protocols.clj:13:1`, and the branch that broke
this read `cloiure/core.clj:2575:237`.

**The shape recurs and is worth naming.** It is the third of its kind in a day:
`#()` resugared to `fn` inside a scope binding a local named `fn`, `reify`
claimed as a self-recursion name so a body reading `this` shadowed the macro,
and now a coercion rewritten into the name of the var being defined. A rewrite
that maps a runtime call to a source-level name is wrong exactly where that name
is the one being bound, and `bootstrap()` was the existing partial answer --
`runtime` skips `CloiureConstants.inlined` for `core.clj` for precisely this
reason, and `argument`'s `castName` bypassed it. `CloiureBody.defined` is the
general form.

## The reflection a `let`-binding tag resolves cannot be recovered from the class file (2026-09-03)

**Two of the five residual `*warn-on-reflection*` drifts are the same fact and
neither is a dropped hint.** `cloiure/core_print.clj`'s
`(.getStackTrace ^Throwable (or root o))` and `cloiure/pprint/cl_format.clj`'s
`(Math/abs scaled-exp)` resolve in the original only because the *binding* is
tagged -- `^Throwable root (peek via)` and `^Integer scaled-exp (- exp (dec k))`.
A tag on a `let` binding changes overload selection and nothing else: the
emitted bytecode is the same `checkcast Number; RT.intCast(Object)` either way,
so the class file carries no trace of it and the local's `LocalVariableTable`
entry says `Object`.

Hinting at the *use* site instead was priced and rejected. `argument` takes
`have` from the argument exprent's own type, which for a compiler-inserted
`RT.intCast(Object)` over a `checkcast` is `int` -- primitive, so no box tag is
added. Taking `have` from the value *under* the checkcast would make it `Object`
and produce `(Math/abs ^java.lang.Integer scaled_exp)`, which is right here and
is **unbounded elsewhere**: every interop call with a primitive parameter and an
`Object`-typed argument would gain a box tag, including the great majority that
already resolve because the target has one method of that name and arity.
The gate that would bound it is `overloaded`, which counts the target class's
own methods in the `StructContext` -- and `java.lang.Math` is not in it on any
corpus decompile, so the gate cannot fire where the problem is. Left alone; a
rule that recovers a `let`-binding tag would have to read the *absence* of a
narrowing checkcast on the binding's other uses, which is a different rule.

**And `cloiure/core_deftype.clj:67`'s `IllegalArgumentException` ctor is not a
drift at all**: the original has it too, at `:80:14`, because `(apply print-str
...)` returns `Object`. Score a reflection census per file against the
originals' own count, never against zero.
## A line for every invocation is inert on `cljround.sh` (2026-09-03)

**Placing every rendered call at the line its own bytecode offset maps to
changed the emitted `.clj` for all four namespaces and moved no class in either
direction.** The rule was one line at `CloiureBody.expr`'s
`InvocationExprent` arm -- record the text against the line found by taking the
`LineNumberTable` entry with the greatest `pc <= ` the exprent's first bytecode
offset, ties going to the later entry -- reusing the cut machinery the closure
placement already had. Built, measured, `byte identical 73, differing 44` both
before and after, and the differing set was **identical class for class**.

Two things were wrong with it and the measure saw neither. The offset-to-line
map is ambiguous where it matters: Clojure emits several entries at one `pc`
(`line 33: 0` then `line 38: 0` for a `defn`'s arity), so the answer for an
exprent starting at 0 is a guess. And the cut lands wherever the text starts,
which put a newline **inside a `let` binding vector** --
`(let [s \n\n\n (.toString ^java.lang.Object s)]` for `string$capitalize` --
legal Clojure that reads badly and reproduces nothing.

Reverted. What the family actually needs is a line per *form* with the form
tree in hand, not a line per exprent with a `BitSet` in hand; the 16 classes of
the multi-line-body family are still open and still priced in `doc/FRONT.md`.

## Four wrong shapes on the way to the `clojure.string` instruction family (2026-09-04)

Each of these compiled, each was caught by scoring the emitted `.clj` against
`src/alliin.cloiure/share/classes` rather than by any count in the project.

**The `loading__auto__` class's `LineNumberTable` cannot place an `ns` clause.**
The obvious source for "which line was `(:refer-clojure :exclude (replace
reverse))` on" is the line table of the class the `ns` form compiles to. It has
**seven entries and every one of them says line 9**, the line the `ns` form
starts on -- `javap -v` on
`clojure/string$loading__6897__auto____12140`. Cost: one round of plumbing a
`clauseLines(loading)` helper and an offset-to-line lookup through
`CloiureNs.clauses`, all of it deleted. The line is in the `:line` of the
`withMeta` map on the quoted `'(replace reverse)` constant, which is the only
witness the class file has.

**A cast rule that renders the cast itself skips every guard `runtime` has.**
The first `widenedCast` returned `"(" + erasedCast(name) + " " + expr(arg) +
")"` from `function`'s `I2L` arm, which reads correctly and is wrong: `runtime`
declines to name a core fn at all when `unit.bootstrap()` or when the fn is the
var being defined, and the bypass emitted `(int 0)` inside `cloiure/core.clj`
where master emits `(cloiure.lang.RT/intCast 0)`. **12 sites in `core.clj`
alone.** This is the family that broke `unchecked-long` on 2026-09-03 -- a
coercion rewritten into the name of the var being defined -- and it costs
nothing on any measure. The fix is to mark the invocation in a `widened` set and
let `runtime` decide, so the marker changes one boolean and nothing else.

**Suppressing an argument's `(int ...)` for every descriptor turns it into
interop, not into nothing.** The rule that drops the compiler-inserted
narrowing in a Java method's argument was first written to skip `castName`
outright. For `intCast:(Ljava/lang/Object;)I` -- which is a *different* cast,
the unboxing one -- the fall-through reaches `runtime`, which does not erase it,
so `(.group ^java.util.regex.Matcher m (int c))` became `(.group ...
(cloiure.lang.RT/intCast c))`: still not the source's `(.group m c)`, and
uglier. Restricting the suppression to the `(J)I` narrowing leaves that site
where it was.

**`(== d 0.0)` is source-written and `zero?` is not a safe rewrite for
doubles.** `cl_format.clj:658` writes `(if (== d 0.0)`, one of only two
`(zero? ...)`-shaped comparisons in that file, and the first version of the rule
rewrote it. Restricting to `LCMP` -- the long comparison -- leaves every double
alone and loses none of the 15 right firings.

**Restoring a `^Tag` in `:arglists` made the emitter write `:arglists`
explicitly on 31 functions.** `CloiureWriter.collItems` scans an arglists
string for `[`-opened items and returns null on any other character, so
`'(^double [^double a])` -- the shape `cloiure/math.clj` gets once the tag comes
back -- parsed as nothing, `order` returned null, and `splitMeta`'s `keep`
argument put an explicit `:arglists` into every such `defn`'s metadata map. It
is quiet: the emitted source still compiles and still runs. `collItems` and its
new raw twin now skip a `^`-prefixed token the way the reader does.
Reverted. **Both diagnoses were right and neither was fatal; the family closed
on 2026-09-04 with the same key and three guards** (`doc/RULES.md`, "A line per
sub-form inside one body"). Skipping entry 0 of the table -- `ObjMethod`'s own
line, which sits at pc 0 and swallows every early offset -- settles the
ambiguity, and hoisting the cut outward past a *head atom* while the position it
reaches carries no lower line puts `(let [s (.toString s)]`'s cut on the `(let`
where the offset put it on the `(.toString`. What the entry above got wrong is
the conclusion: a line per exprent with a `BitSet` in hand is exactly what the
family needed, and the form tree was never required.

## Three ways to get the line placement wrong that no count catches (2026-09-04)

Each of these was built, measured and corrected inside the round that closed the
multi-line-body family, and the first two produced *smaller* numbers rather than
error messages.

**Merging a class-file line with an inferred one.** `CloiureBody.place` merges a
repeated text to -1, which is right for two inferences that disagree and wrong
when one of them is evidence: `expr` records the closure body
`(assoc node :content ...)` at the line its offsets fall in, `closureForms` then
records the same text at `bodyLine` of the closure's own `invoke`, and the merge
threw both away. `zip$xml_zip$fn__9629` read 60 where the reference reads 61 and
`set$intersection$fn__9491` fell from 40 to 38 -- both of them classes an earlier
rule had already made byte identical. `pin` writes instead of merging and `expr`
skips a pinned text.

**Hoisting a `(fn ...)` cut the way a `#(...)` cut must be hoisted.** They are
not the same form. `FnReader` returns a bare `(fn* [args] body)` with no
metadata, so a `#()` takes the line of the innermost enclosing seq form and its
cut has to move to that form's paren; an explicit `(fn ...)` carries its own
`:line` and its cut must stay put. Hoisting both cost
`set$intersection$fn__9491` and `set$difference$fn__9496`; hoisting neither left
`set$subset_QMARK_$fn__9544` and `set$superset_QMARK_$fn__9549` at 151 and 159.
The discriminator is the placement key's first two characters.

**Cutting one character inside a `#(`.** `cloiure/core/reducers.clj:117` emitted
`#\n(if (sequential? %) ...)`, because the `#()`'s *body* is pinned as well as
the literal and the body's text starts after the `#`. `cljsubst.sh` fell from 44
of 45 to 43 and **nothing else moved** -- `cljround.sh` read 89 byte identical
with 0 newly differ, `iterate.sh` read `total=2154 differing_class=0
differing_java=0`, `behave.sh` read `differ=0 ph=0 meta=0 val=0`, the census read
0 and all four sweeps read 0 errors, 0 regressed. A cut may only land after a
space or an opening bracket, and never with an unclosed `"` before it: a newline
inserted into a string literal is a wrong emission that compiles.
## The earmuff heuristic in the forward declarations is load bearing (2026-09-04)

**`CloiureWriter`'s stub pass writes `(def ^{:dynamic true} *name*)` for every
earmuffed var, whether or not any class file said `:dynamic`, and removing that
invented hint breaks `cloiure/core.clj` outright.** The `dynamic` set beside it
is recovered evidence -- a var whose own `Var.setMeta` map contains `:dynamic
true` -- and the earmuff clause is a name-shape guess, which by this project's
own standard is a wrong answer. It is also the only thing that makes 22 of
`cloiure.core`'s vars dynamic before the file's first `binding`, because
`*out*`, `*in*`, `*ns*` and the rest are interned by `RT`'s static block and
have no `def` in `core.clj` at all, so nothing in the emitted file recovers the
flag for them.

Measured: dropped the clause, rebuilt, radius **22 stub lines in 1 of 45
emitted `.clj`** and nothing else, and `cljsubst.sh` went **45 of 45 to 44**
with `cloiure/core.clj` failing `IllegalStateException: Pop without matching
push` out of `Compiler.load` -- a `binding` whose var was no longer dynamic
unwinding through the loader. Reverted; the rebuilt decompile is byte-identical
to the kept one on all 45 files.

The right fix is not to delete the guess but to stop emitting a stub for a var
`RT` already interned: `(def in-ns)` calls `Var.setMeta` with the reader's
`:line`/`:column`/`:file` map and **replaces** the `:doc`/`:arglists` `RT.java`'s
static block set at 2413 and 2424, which is where `behave.sh`'s last two
`meta/` lines come from. Priced in `doc/OPEN-THREADS.md`.

### Pairing the n occurrences of a repeated text with its n recorded lines (2026-09-04)

**`cljround.sh` byte identical 113 of 117 to 107, six classes lost, and it was
the only rule of nine that day that regressed.** The placement map is keyed by
text, so a sub-form rendered twice at two different lines merges to -1 and
`Fn.body` declines it -- `clojure/string$replace_first` renders
`(.toString ^CharSequence replacement)` at 171 and at 175 and gets neither. The
candidate kept a `SPREAD` map of every line ever recorded for a text, carried
it through `CloiureSugar.rekey` beside `EXACT`, and, for a key whose value was
-1, paired the *k*-th occurrence in the finished text with the *k*-th smallest
recorded line whenever the two counts agreed.

**It is wrong because text order is not line order.** The two recordings of one
text can be in either order relative to each other -- the whole reason the
`(or ...)` and `cond` rules exist is that a class file's line table walks
backwards through a macroexpansion -- so sorting the lines and walking the text
forwards mis-places the pair as often as it places it. The emitted radius was
**42 lines across three of the four namespaces** against the 3 the
`^Tag` cut had moved, and the net was -6.

It did close the half it was aimed at: `string$replace_first`'s pc 88 read 175
after it, against 174 before. The other half of that class, pc 43, needs "an
inferred placement is dropped when a firm one at a greater position names the
same line", which was written in the same round and did not fire -- a pairing
entry is written straight into `raw` and never marked firm, so the drop had
nothing to key on. Neither is worth re-attempting without a discriminator for
*which* occurrence a recording belongs to, and the render order that would
supply it is polluted by `ifCore`'s `attempt` probes re-rendering the same
subtree.

## `interop` with `inserted=false`, and `boxedCast` without a cycle guard (2026-09-04)

**Passing `interop` the descriptor with `inserted=false` writes coercions the
source does not have, and it is not a small effect.** `interop` renders every
static call into `cloiure/lang/*`, and with the descriptor in hand but the
argument not marked compiler-inserted, `castName` resugars 95 `(cloiure.lang
.RT/intCast x)` into `(int x)` in `core.clj` alone -- harmless bytecode, wrong
source -- and the `unboxed` arm turns `(cloiure.lang.Compiler$HostExpr
/maybeClass tag false)` into `(... tag (.booleanValue false))`. `inserted=true`
is right there and needs no case analysis: `interop` is reached only for
`cloiure/lang/*`, and a Cloiure source calling those writes `(. RT (foo x))`
with the coercions left to the compiler. The measured difference is 61 changed
lines in `core.clj` against 31.

**`boxedCast` resolving an inlined `VarExprent` without a cycle guard is a
`StackOverflowError`, and it arrives as five placeholders rather than a
crash.** `envForms` is never cleared and two temporaries can resolve through
each other, so `argument -> boxedCast -> argument` does not terminate;
`ClassWriter` catches it and writes an `alliin: undecompiled body` for
`cloiure/core$generate_class`, and four more in `cl_format.clj`,
`column_writer.clj`, `core_print.clj` and `gvec.clj`. The radius looked like a
*win* at first read -- 11 files changed instead of 6 -- which is the shape to
distrust: **read the placeholder census before reading a radius.** An identity
set of the exprents currently being stripped is the whole fix.

**Keying `envForms` on the `VarVersionPair` is wrong and the failure is
silent.** `ifCore` and `nested` render subtrees speculatively and
`restore(saved)` rolls `env` back, but nothing rolls back a map keyed on the
variable, so a rejected inline would still answer a later lookup and a `let`
that the final render binds by name would have its cast stripped underneath it.
Keying on the `rhs` **String instance** that `env` holds makes the lookup miss
exactly when the inline is not the one in force.

## `RT/aclone` resugared to `aclone` sends `gvec`'s array managers reflective (2026-09-04)

**The `inlined` table renders its arguments with `expr`, not `argument`, so a
resugaring drops every type hint the interop path had added -- and `aclone` is
the one entry where the hint is the overload.** `RT.aclone` has a signature per
array type and `cloiure/gvec.clj`'s `mk-am` writes `(aclone ~tgarr)` with the
manager's own tag, so `^ints`, `^longs`, `^objects` and five more come out of
the emitter as `(cloiure.lang.RT/aclone ^ints x)`. Resugared, they are
`(aclone G__1)` over an untyped local, which resolves to nothing and compiles to
`Reflector.invokeStaticMethod`. 8 sites, all of them wrong, caught by the
reflection count before the round was run -- the two `.arr` sites would have
been fine, because a hinted field access carries its own type. `aget` and
`aset` are refused for the same reason and additionally because their `:inline`
templates wrap the index in `(int ~i)`.

The other eleven entries added with it take `Object` or a primitive on every
overload the emitter can reach, so nothing rides on a tag: `quot`, `rem`,
`max`, `min`, the five `bit-*` and `reduced?`.
### Writing `defn` in `cloiure/core.clj`'s bootstrap: the AOT stops at line 339 (2026-09-04)

**`writeBootstrap` writes `(def ^{... :inline (fn ...)} name (fn* ...))` where
the original wrote `(defn ...)`, so `defn`'s own expansion never runs and its 73
`:inline` fns come back as anonymous `cloiure/core$fn__N`.** The obvious repair
is to write `(defn ...)` for every form after `(. (var defn) (setMacro))` --
the non-boot `Fn.write` already emits exactly that shape -- with `CloiureSugar`
still off, since `let` at that point in the file is the trivial
`(cons 'let* decl)` version and `destructure` is 4000 lines away. It was built:
a `sugar` flag split out of `boot`, `asDefn` set when the top's index is past
`defn`'s and the def carries an `:arglists`, which is the discriminator for a
form the original wrote as `defn`. 614 forms took the shape.

**The AOT stops at `(cloiure/core.clj:339:1)` with `Attempting to call unbound
fn: #'cloiure.core/empty?` from `assert_valid_fdecl.invokeStatic`, and the cause
is a class the compiler overwrote.** `core.clj` defines
`assert-valid-fdecl` twice: at line 223 as `^{:private true :dynamic true}
(fn [fdecl])`, a no-op, and again at 7712 as the real
`defn-`. Both compile to `cloiure/core$assert_valid_fdecl`, so the second
overwrites the first on disk and **the no-op is not in the module at all**. The
decompiler binds the surviving class to the *first* `def`, so line 223 gets the
7712 body, which calls `empty?` -- a forward declaration and unbound until 6600.
Nothing notices while nothing calls it; `defn` calls `sigs` calls
`assert-valid-fdecl` on its first use, which is line 339.

So `defn` in the bootstrap is blocked behind a duplicate-definition problem in
`CloiureNs.walk`, whose dedupe is keyed on the bound *class* and not on the var
name, and which has no evidence to reconstruct the shadowed body from. Emitting
`(fn [fdecl])` for it would be inventing a body. Reverted; the 73 classes were
taken a different way -- `defn` inserts `<name>__inliner` as the fn form's own
name symbol, and the emitter can insert it directly, which is the rule in
`doc/RULES.md`.

### A body placement at position 0 of the arity text (2026-09-04)

**`Fn.cuttable` refuses position 0 and it is right to.** The recorded reason is
"a hoist never reaches position 0 -- there the arity's own line already
governs"; the case that looks like an exception is
`cloiure/java/io$delete_file`, where `arityLine` is `bodyLine` = 433 and the
reference has `[f & [silently]]` on 436 with the `(or ...)` on 437, so the whole
body wants to move down one more line than the arity head does. Honouring a
placement at position 0 by padding after the head and before the body text
reaches it: `delete_file` becomes byte identical.

**It is net -3 and the round is the only measure that saw it.**
`differing=1281 -> 1284`, **2 classes won and 5 lost** --
`cloiure/core$validate_generate_class_options` and `io$delete_file` against
`core$parents`, `core$read_string`, `reflect$parse_method_descriptor`,
`test$are` and `test/junit$error_el`. `test$are` is the shape of the loss: its
reference table is `574, 576, 574, 578, 578, 578, 579, 579, 578` over the body
and ours was already exactly that; the position-0 pad moved every entry to 580,
because the placement at 0 carried the line of the *last* thing the body
mentions rather than the first.

Restricting it to a **direct** placement at 0 rather than one the `up` hoist
walked there -- `raw.get(0)` in place of `found.get(0)` -- changed nothing:
`differing=1284` again, so `test$are`'s 580 is a direct placement and the
distinction the guard draws is not the one that separates the two cases.
Reverted. What `delete_file` actually wants is `arityLine` to return 436 rather
than 433, which is the *head*'s line and not the body's, and there is no entry
in the arity's own `LineNumberTable` for it -- `line 433: 12` is the
destructuring of `[silently]`, which javac-like attribution puts on the `defn`'s
own line.
### Stripping the `__auto__` counter off every local (2026-09-04)

**`CloiureNames.local` applied unconditionally merges two locals of one `let`
vector into one name, and `behave.sh` is the only measure that sees it.**
`Compiler.ObjExpr.autoLocalID` numbers `__auto__` locals in the
`LocalVariableTable`, so `cloiure/pprint/utilities.clj`'s `map-passing-context`
reads back two `for` expansions as `iter__1__auto__1` and `iter__1__auto__2`;
stripped, the emitter writes `(let [iter__1__auto__ (fn iter__1 ...)
iter__1__auto__ (fn iter__2 ...)] [(into {} (iter__1__auto__ m)) (into {}
(iter__1__auto__ m))])` and both calls reach the second function. The original
has two *separate* `let`s, one per `for`; the emitter hoists both bindings into
one vector, and that is what makes the merge unsafe.

Everything else read clean. `iterate.sh` **improved**, `differing=1458` against
1476 for the safe form and 1487 for master; INSTR 647 -> 568 against 585;
`cljsubst.sh` 45 of 45, census 0, reflection 37/36, the AOT ran to the end.
`behave.sh` alone moved: `differ=20 ph=0 meta=20 val=0` to `differ=41 ph=0
meta=20 val=21`, with `cl-format` returning `"1234567|12534567"` for
`"1234567|1,234,567"` and five pprint entry points throwing. **17 INSTR classes
is what correctness costs here**, and the bisect was three `behave.sh` runs over
the saved decompiles of each build, two minutes each.

`CloiureForms.localNames` strips a name only when no other raw name in the same
method strips to it. That keeps the 38 closure-field classes, which are single
occurrences inside their own `iter` class, and leaves the `or__1__auto__` chains
and the `iter__1__auto__` pairs spelled as the table spells them.

### The three sites that read a `LocalVariableTable` name are not one site

The strip has to go in at **five** places and they do not share a helper:
`CloiureBody`'s per-slot grouping, its `v.getLVT().getName()` fast path, its
loop-binding names, `closureParams` -- which reads a *different* method's table,
so the per-method rename map of the enclosing body is the wrong one -- and
`CloiureForms.slotNames`. Wiring four of the five and measuring looks like a
win, because the fifth only names parameters of a closure that is rendered
inline.

### Pinning the `proxy` text at its method fns' own line (2026-09-04)

**Inert: 0 classes gained, 0 lost, one full round to find out.**
`cloiure/reflect/AsmReflector$fn__2` through `$fn__7` are the six method fns of
one `(proxy [ClassVisitor] [Opcodes/ASM4] ...)` inside a `deftype`, and all six
read `217` in the reference -- the `(proxy` line -- against `208` in ours,
because the whole `deftype` was emitted on one line. Three changes were built
together: `CloiureBody.proxyText` pinning its finished text at the lowest
`formLine` of the method fn classes, `CloiureForms`'s `specs` passing the real
`CloiureBody.placements()` to `CloiureSugar.arity` rather than the `new
HashMap<>()` that threw every re-keyed placement away, and the method body
pinned at `CloiureWriter.bodyLine(mt)`.

They moved `AsmReflector$fn__2` from 208 to 211 and then to 215, and every one
of the six still differs. 215 is not 217 and the cause was not chased: the cut
lands at the position `beforeTags` walks back to, and `raw` keeps the **lowest**
line recorded at a position, so a placement from the enclosing `(.accept ...)`
wins over the proxy's own. The reverted state is `differing=1184` either way.
What it would take is a placement that beats an enclosing one at the same
position, which is the `pin`-against-`place` distinction the `#()` rule already
needed, and the family is six classes.

### Reading the `:inline` fn onto its own source line (2026-09-04)

**Not attempted, because the layout forbids it and the arithmetic is a trade.**
`core$inc__inliner__1` reads 917 where the reference reads 920: `(defn inc
"..." {:inline (fn [x] ...) :added "1.2"} [x] ...)` puts the `:inline` on 920
and our boot render writes the whole metadata map on the `(def` line. The `(fn*`
that follows the map has to stay on that line -- the fn class's own first
`LineNumberTable` entry is the `(defn` line, which is what "`(fn*` goes on the
`(def` line" in `doc/RULES.md` establishes and what `core$NaN_QMARK_` measured.
Pushing `:inline` down to 920 pushes `(fn*` to 921, so it trades
`core$inc__inliner__1` for `core$inc`, one for one, seven times: `byte`, `char`,
`dec`, `float`, `inc`, `int` and `short`.
### The reader's `p1__N#` and `x#` counters are not the same counter (2026-09-04)

**`doc/FRONT.md` said the 29-class ATTR/NAME family would fall to a syntax-quote
resugaring, and it did not.** The reasoning was that `LispReader.garg` and
`syntaxQuote` share the reader's position counter, so the constant delta of 43
on `cloiure/core$defrecord$fn__1`'s `p1__65_SHARP_` against our `p1__22_SHARP_`
counted `x#` auto-gensyms we were not emitting. They do not share it:
`garg` keys on `Compiler.unitID("garg/" + stem)` and `syntaxQuote` on
`unitID("auto/" + stem)`, two keys in the same map. The syntax quote landed --
354 backticks over the 45 namespaces, 65 of 65 auto-gensym stems recovered --
and **the delta is unmoved at 43**. What it counts is `#()`: **69 `#(` in the
original `cloiure/core.clj` against 0 in ours**, because `CloiureWriter.Fn.body`
skips `CloiureSugar.arity` for the bootstrap unit, and `closure` lives inside
`rewrite`. Cost: nothing, because the syntax quote paid for itself on INSTR
(574 -> 551) and the check was one `javap | grep` -- but the *motivation* was
wrong from both directions the brief argued it, and a two-minute read of
`unitID`'s two call sites would have said so.

### A resugaring pass may be applied at exactly one emission point (2026-09-04)

**`CloiureSugar`'s reader has no case for `` ` ``, `~` or `~@`**, so text that
already carries them does not re-parse: `` `(do x) `` tokenises as the atom
`` ` `` followed by the list, and printing that back inserts a space. The first
build of the syntax-quote rule routed a `defn`'s `:inline` body through
`CloiureSugar.backquote` at `CloiureWriter`'s `inlineNamed` call *and* left
`CloiureNs.metaValue` untouched, which happened to work only because
`metaValue` builds both `def.meta` and `def.metaPairs` and the second path was
not yet hooked. Hooking both would have corrupted every `:inline` meta. The
rule is one hook, at the point where the text is first rendered --
`metaValue` -- and none downstream of it.

### The `deftype` interface list is not reversed, and reversing it would be noise (2026-09-04)

The method order in a `deftype` or `reify` class **is** the reverse of the
source's, because `Compiler.NewInstanceExpr.build` conjes onto a null seed. The
interface list looks like the same fact and is not: `parse-opts+specs` puts the
interface symbols through `set`, so the order that reaches `ObjExpr` is a
function of the set's contents and is reproduced by any source naming the same
interfaces. `gvec.clj` writes `cloiure.lang.Indexed` before
`cloiure.lang.IChunk` and the class says `IChunk, Indexed, IType` on both
sides, with the `implements` line byte identical before the fix and after it.
Reversing the interfaces with the methods would have been a change with no
measurable effect in either direction and one more thing to explain.

### The `ORDER` family's `let` is hoisted out of an argument, and that is the
emitter's shape rather than a bug to patch (2026-09-04)

Four of the 22 `ORDER` classes left after the method reversal are one fact:
`pprint$two_forms`, `core$maybe_min_hash`, `core$build_positional_factory` and
`pprint$print_table$fmt_row__1` each move a `new X; dup; invokespecial;
astore N` block from inside an argument to the front of the method. The `for`
macro expands to `(let [iter__1 (fn iter__1 [s] ...)] (iter__1 coll))` *inside*
an argument position, and `CloiureBody.bind` wraps the **continuation** in the
`let`, which can only put it outermost. Nothing short of rendering a `let` into
an expression slot reaches these, and the emitted code is correct; it was not
attempted.

### `(recur ... chunk_1 ...)` at the 20 remaining sites is not the same defect (2026-09-04)

The rule that reads a cleared null store as the recur's `nil` moved 41 of the
61 `(recur (next seq_N) <x> 0 0)` sites in the emitted tree. The other 20 still
name the variable, and they are not reachable the same way: the fallback in
`recurTail` is only consulted when the slot has **no** surviving assignment,
and at those 20 the slot either carries a real store `values` already holds or
carries none at all because the decompiler elided a self-store. Scoring them
apart wants the per-site dump the rule was built from, not another guess.

### "A sub-file has no `__init`" -- it has one, and the test never fired (2026-09-04)

`CloiureNs.header` already had an `init == null` arm returning a bare `(ns
<namespace>)`, and it reads like the sub-file arm: the namespace's `__init` lives
with the root file, so `cloiure/core_proxy.clj`'s unit should have none.
Changing that arm's text to `(in-ns '...)` changed nothing at all, and a
`System.err` print in `header` said why: **`Compiler.compile` writes one
`__init` per compiled file**, so the unit for `core_proxy.clj` carries
`cloiure/core_proxy__init` and the arm is dead for every unit in the module. The
second attempt, `!unit.path.equals(CloiureNames.unitPath(init))`, is dead for the
same reason -- that `__init`'s unit path *is* `cloiure/core_proxy.clj`. Two
decompiles, about four minutes each, to learn that the only usable test is
whether the file is the namespace's **root resource**, which is a fact about the
namespace and not about the class set.

Worth keeping for the shape of it: the `(ns cloiure.core)` that came out was the
`init != null` arm with a null `resetMeta` argument and no clauses, which is
byte-for-byte what the dead arm would have printed. **A wrong branch that
prints the same text as the right one is invisible to the output**; the print at
the decision was two minutes and the guessing was twenty.

### `(eval ...)` at macroexpansion time is not reachable from the emitted form (2026-09-04)

`cloiure/core$eval529` through `eval536`, with a `$fn__1` inside each, are 16 of
the module's classes and no naming rule can produce them. They are
`definline`'s doing: its body calls `(eval (list `fn args expr))` while the
*macro is expanding*, so the classes exist because the source said `definline`
and not because it said anything the class files record. Emitting the `defn` and
the `alter-meta!` that `definline` expands to -- which is what we do, and which
is otherwise right -- cannot produce them. They close only with a resugaring of
`definline`, and that wants the syntax quote first.

### The placement map keyed by occurrence rather than by text (2026-09-04)

**A placement is keyed by the text it placed, and `Fn.cuts` drops it unless that
text occurs exactly once, which throws away 27% of every placement made.**
Instrumented over one decompile of `alliin.cloiure`, the 1946 `cuts()` calls see
**34656 placements**: 20010 usable, **4231 dropped because the text occurs more
than once**, **5176 dropped because two calls placed the same text at two
different lines and `agree` merged them to -1**, 3493 because the text is not in
the finished string at all (a sugar rewrote it) and 1746 because the line is past
the form's span end. `cloiure/core$vec` is the shape: the reference reads
`0:374 14:375 35:377 45:378` and ours `0:374 14:375 35:375 45:375`, because
`(cloiure.lang.LazilyPersistentVector/create coll)` is written twice -- once as
the inner `if`'s else and once as the outer's -- and both placements are dropped.

**Recording every line a text was placed at and assigning the sorted lines to
the occurrences in text order is wrong more often than right: 11 gained, 41
lost, `differing=` 1117 -> 1147.** The plumbing is a `Map<String, Set<Integer>>`
beside `PLACED`, snapshotted where `places` is snapshotted -- `Fn.write` per
arity, `CloiureNs.settle` per top, `CloiureForms.scan` -- and re-keyed where
`CloiureSugar.rekey` re-keys, about 40 lines across four files. What it assumes
is that the render's call order, and so the recorded line order, follows text
order within a repeated text; for an `if` whose else arm carries the lower line
it does not, and there are more of those than of the `vec` shape. The map keyed
by text is a real defect and this is not the fix for it.

### The longest non-decreasing chain of cuts instead of the greedy prefix (2026-09-04)

`emit` takes a cut only when its line is ahead of the cursor, so one early cut
with a large line silently kills every later cut with a smaller one. Choosing
instead the longest non-decreasing subsequence of the cuts by line -- maximising
the number of placements actually honoured, and among equal lengths the one
ending lowest -- is **12 gained, 31 lost, 1117 -> 1136**. Honouring more
placements is not the same as being right: the greedy prefix keeps the
outermost, leftmost cut, which is the one whose line was inferred from the
enclosing form rather than from a nested rewrite, and dropping it to satisfy two
later ones trades a reliable line for two speculative ones.

### `bodyLine` falling back to the method's single line entry (2026-09-04)

`(def ... ffirst (fn* ffirst ([x] (first (first x)))))` is `core.clj:105` on one
line and we write the arity on 106, because `arityLine` reads the
`LineNumberTable` entries *after* the first -- the first being `ObjMethod`'s own
line -- and `core$ffirst__1`'s `invokeStatic` has exactly one entry. Its span
reads `99#1,8:99` against the reference's `98#1,8:98`, and 9 classes are in that
state. Returning that single entry from `bodyLine` costs **1117 -> 1151**:
`CloiureBody` pins a closure arity's body at `bodyLine(entry)` too, so the
fallback pins every closure body at its own `(fn` line and 34 more classes move
the wrong way. If it is retried, it belongs in `arityLine` alone.
### Sugaring the bootstrap's *top-level* forms throws away a gensym that was already right (2026-09-04)

**`writeBootstrap` writes `top.form` and `def.value` raw where `writeClass`
routes both through `CloiureSugar.top`, and closing that gap cost 88 classes.**
With the per-form availability gate in, routing them through
`top(text, core, null, null, avail)` gained exactly two `#(` and two `(and` in
`cloiure/core.clj` and took `differing=` **920 -> 985**; over the classifier
**ATTR 51 -> 139**, LINES 503 -> 476, INSTR 370 -> 367. It was reverted.

The reason is the one thing the emitted bootstrap has that no other file has.
Its top-level forms are macroexpansions whose `and__N__auto__` names were read
*out of the class file*, so the literal `(let [and__1__auto__ (.hasRoot v)] (if
(if and__1__auto__ ...)))` a `defmulti` expansion comes back as already carries
the name the original compiled with. Resugaring it to `(and (.hasRoot v)
(instance? MultiFn (deref v)))` makes the `and` macro mint a fresh name from
the form's *own* position, and a `defmulti` expansion's original name came from
the position of the `and` inside `defmulti`'s body, which is not the same place.
The `LocalVariableTable` then disagrees where it had agreed.

Inside `Fn.body` the same rewrite is a clear win -- ATTR 92 -> 51 -- because
there an `and__N__auto__` came from an `(and ...)` the source really wrote at
that spot, so regenerating it reproduces it. **The rule is which end the name
came from**: a name the emitter read back out of the class is evidence, and
resugaring discards it; a name a macro would have minted is a prediction, and
resugaring reproduces it. Nothing distinguishes the two in the text, which is
why this is a dead end rather than a narrower rule.

Cost: two builds and two rounds, about fifty minutes, and it was invisible to
`differing=` alone until the tiers were read -- INSTR moved by 3 in the right
direction while ATTR moved by 88 in the wrong one.
### The `LocalVariableTable` scope cannot say when an `__auto__` collapse is safe (2026-09-04)

**Both the safe case and the unsafe one have disjoint table ranges, so the
obvious discriminator separates nothing.** `cloiure/core/server$accept_connection`
binds four `lockee__1__auto__N` at `101+31`, `207+35`, `267+35` and `324+35`, and
collapsing them onto one name is correct -- each is read only inside its own
closure. `cloiure/pprint$unzip_map` binds `iter__1__auto__1` at `11+12` and
`iter__1__auto__2` at `37+14`, and collapsing those is the recorded `val=21`
regression, because the emitter hoists both into one `let` vector and the body
reads both. The two tables look the same. What tells them apart is where the
*emitted text* reads each name, which is why `CloiureSugar.deauto` scores spans
over the finished form tree rather than over the table.

### A `LocalVariableTable` run is not a `let`, and merging on the run cost a class (2026-09-04)

**`recordSplits` calls a maximal run of increasing `start_pc` one `let`, and two
sequential sibling `let`s are also increasing.** The first version of `MERGES`
took every adjacent pair in a run, so `cloiure/main$repl` -- whose source is
`(let [cl ...] (.setContextClassLoader ...))` followed by a separate
`(let [{:keys [...] :or {init #() ...}} ...] ...)` -- folded `cl` and
`default__1` into one vector and put the intervening statement into
`default__1`'s init. It produced `cloiure/main$repl$fn__5`, a class the reference
does not have, and **every other measure read clean**: `differing=` fell by 9,
`cljsubst.sh` stayed at 45 of 45, `behave.sh` at `differ=20 ph=0 meta=20 val=0`,
the census at 0 and the reflection count at 37 / 36. Only the ABSENT tier moved,
3 to 4. The fix is that all the bindings of one `let` share the `end` label
`LetExpr.doEmit` closes them with, so a `MERGES` pair needs equal scope ends as
well as adjacency; it keeps `test$run_test_var` and drops `main$repl`.

**Read the round-only and reference-only name counts, not only `differing=`.**
A restructuring rule can add or remove a generated class, and nothing else in the
gate sees it. `(cd build/modules/alliin.cloiure && find . -name '*.class' | sort)`
against the same over `build/rounds/1/build/modules/alliin.cloiure`, then
`comm -13` and `comm -23`, is the whole check: **3 round-only and 17
reference-only**, 16 of the 17 being the `core$eval5NN` classes `definline`
mints by calling `eval` while the macro expands and which no class file records.

### The `^cloiure.lang.Var` hint before a var quote is not the `checkcast` (2026-09-04)

**`Compiler.InstanceMethodExpr` emits `gen.checkCast(declaringClass)` before
every instance call whether or not the target's class is known, so dropping the
hint the emitter writes on a `#'x` receiver changes the source and not one byte
of the output.** The 12 hints came out of `cloiure/main`, `cloiure/core/server`,
`cloiure/test/junit`, `cloiure/pprint/dispatch`, `cloiure/repl/deps` and
`cloiure/pprint/pprint_base` and `differing=` did not move. The `+checkcast`
family is `set!` written out as a host call -- `Compiler.VarExpr.emitAssign`
emits no cast -- and the rule that closes it is in `doc/RULES.md`.

### The `:column` a var's metadata carries is a property of our layout (2026-09-04)

**`Compiler.DefExpr.Parser` overwrites `:line`, `:column` and `:file` in the
symbol's metadata map from the compiler's own dynamic vars, so the three the
emitter writes into `^{...}` are dead text and the number that reaches the class
file is where our `(def ...)` form happens to sit.** Dumping
`(select-keys (meta v) [:line :column])` for all 1502 interned vars of the 45
namespaces from both builds: **46 differ in `:column` and 157 in `:line`**. Of
the 46, twenty are the known `behave.sh` `meta=20` residue -- the earmuffed vars
`RT` interns, `nil/nil` in the reference and `13/N` in ours -- and **26 are
`defonce` and `defmulti`**, whose expansion the emitter writes out:
`(defonce ^:private lock (ReentrantLock.))` at column 1 comes back as
`((fn [] (let [v__2__auto__ (def ... lock)] ...)))` and the two `def`s inside land
at columns 28 and 178 of that one line. In INSTR it is `bipush`/`sipush` against
the reference's `iconst_1` -- 22 classes whose whole delta is integer pushes,
the largest `cloiure/core/server$fn__2` and `$fn__3`.

Two ways out, neither taken. Attaching `^{:column 1}` to the emitted `(def ...)`
list works -- `LispReader.MetaReader` takes `RT.get(meta, COLUMN_KEY, column)`, so
an explicit `:column` beats the reader's own -- but it writes a construct the
source does not have onto every `def` whose column would otherwise be wrong.
Resugaring `defonce` and `defmulti` is the right answer and is not small: both
expand through `LetExpr.Parser`'s own `((fn* ^:once [] ...))` wrapper, so the
`$fn__N` class survives the resugaring and no class name moves, but the metadata
has to be split back onto the symbol and the `v__2__auto__`/`(.hasRoot ...)`
shape matched structurally.

The 157 `:line` differences are the LINES tier seen from INSTR: an `__init` class
carries every var's metadata map, so a form placed on the wrong line arrives as a
changed integer constant in the instructions rather than in the
`LineNumberTable`. `cloiure/math__init` is two of them, `E` at 24 against our 23
and `PI` at 33 against our 40.

### The cut machinery over a `(def name <value>)` top's value (2026-09-04)

**Inert: 0 classes moved.** `closed()` runs `Fn.cuts` over a `top.form`, and the
`(def ...)` arm of `CloiureWriter.writeClass` appended `def.value` with no cuts
at all, which looked like the same gap "The cut machinery reaches a top-level
form that is not a `defn`" closed for the other arm. The shape it was built for
is `cloiure/gvec.clj`'s `(def ^{:private true} ams {:int (mk-am int) :long
(mk-am long) ...})` at 506-514, whose eight `reify` classes read 507 through 514
in the reference and all read 514 in ours.

**It cannot help, because the form itself is written at 514.**
`cloiure/gvec__init`'s `load()` has no `LineNumberTable` entry anywhere inside
that form's bytecode range -- the table jumps 496 to 516 -- so `CloiureNs
.itemLine` returns -1, and a line-less top is written at `formStart(unit, next)`,
which is the *next* form's span start and so this form's own end line. No cut
inside a form written at its end line can reach a line below it, `Lines.to()`
padding forward only. The rule the family needs is one that finds a line-less
top's own start, and the obvious candidate is the next entry here.

### A line-less top written at the lowest line its own placements name (2026-09-04)

**0 gained, 6 lost, `differing=` 850 -> 856.** Every placement a top's own render
made is a line that top's text occupies, so the smallest of them -- restricted to
the `exact` ones, which are read off a class file rather than inferred -- is a
lower bound on where the form starts, and a top whose line `itemLine` could not
find is written far below it. Applied only where `itemLine` returned -1 the rule
is **inert**, which is the first thing it says: the `gvec.clj` `ams` shape it was
built for has no exact placement below its end line either, so whatever pins the
eight `reify` texts is not reaching `Top.places`. Applied to every top it is
0 gained and 6 lost -- `cloiure/core$fn__71`, `cloiure/core$fn__73` and
`cloiure/reflect$fn__17` with their three `__GT_` factory closures, all of them
tops that were on the right line already and were pulled up by an inner
placement. Reverted both ways.
### `CONSTONLY` is not the bootstrap's `def`-for-`defn` (2026-09-04)

`doc/FRONT.md` at `2569a438` recorded the 42-class `CONSTONLY` family as "the
bootstrap writer's `def`-for-`defn` seen from this tier", on the reasoning that
"the metadata map a `(def ^{...} name (fn* ...))` registers is not the map
`defn`'s expansion registers". **It cannot be**: `FnExpr.parse` pushes a fresh
`CONSTANTS` binding before it parses a single method and pops it after, so a fn
class's constants come from its own body and from nothing outside it. A `def`'s
metadata map registers into the `__init` class. The cause was the `:inline`
resugaring being refused for the whole file; `doc/RULES.md` has it. **Cost: one
probe.** The paragraph was worth re-testing exactly as the round's brief said.

### The fn that defines a sugar cannot use its own sugar, and 1 class is not worth 29 (2026-09-04)

`cloiure/core$_SLASH_` is the one `CONSTONLY` class the availability gate still
misses. The original writes `([x] (/ 1 x))` inside `(defn / ...)` itself, and
`CloiureBody.defined` refuses the sugar for the name being defined, so the round
writes `(cloiure.lang.Numbers/divide 1 x)` and registers the `/` var two
constants late. **The refusal is not wrong about the language.** Removing it
would work -- the AOT pass compiles `core.clj` after the file has already been
loaded once, so `>` carries its `:inline` metadata while its own body compiles,
which is why `core$_GT_`'s arity-3 `(> x y)` reaches `Numbers.gt` in the
reference at all -- but it would resugar the *arity-2* bodies too, and those are
the ones the original deliberately writes as `(. cloiure.lang.Numbers (gt x y))`.
For `/` that costs nothing, because `/`'s var is registered by arity 1 either
way. For a fn whose only self-mention is the host form in its own body --
`zero?`, `pos?`, `neg?` and the rest of the one-line coercions -- it would
register a var the reference never registers and shift every constant after it.
**About 30 classes are the definitions of the sugars, and all but this one are
byte-identical today.** Not attempted; priced by reading, not by a round.

### `(zero? x)` against `(= x 0)`, and `(neg? n)` against `(< n 0)`, are not recoverable from the code (2026-09-04)

Two of the 11 `cloiure/pprint` classes left in `CONSTONLY` are this.
`pprint$translate_param` writes `(= (.length p) 0)` and the round writes
`(zero? (.length p))`; `pprint$rtrim` writes `(neg? n)` and the round writes
`(< n 0)`. Clojure intrinsifies both members of each pair to the same
`i2l; lconst_0; lcmp; if...`, so the class file carries no distinction --
**except the constant order itself**, which is the quantity being predicted:
`(= x 0)` registers the `=` var and the literal `0` where `(zero? x)` registers
one var, and in `translate_param` that moves `0` from index 1 to index 6 and
shifts eight constants. A rule here would have to search spellings against the
reference's own `const__N` field numbers, which is a different instrument from
anything in the tree. Left alone.
## Four ways to close a `let` early that produce wrong output (2026-09-04)

**Every one of them compiled somewhere and broke the AOT somewhere else, and the
count that caught each was `grep -c 'Caused by' aot.log`, not `differing=`.**
The rule is "A `let` closes where the `LocalVariableTable` says it closes" in
`doc/RULES.md`; these are the four states it passed through.

**Firing the cut anywhere the offset allows leaks the marker.** With `cutAt`
called from `seq` with no restriction on which statement list it is walking, the
marker lands in an `if` arm -- `cloiure/core/Vec.nth` is
`(let [z (int 0)] (if (and (>= i z) (< i (count this))) (.nth this i) not-found))`
and the `and__1__auto__` binding's range ends at 40 where the then-arm starts at
43, which is true and useless: that `let` is inside the test, not around the
body. 8 methods came back as placeholders. Restricting the fire to the exprent
list the `let` was opened on, and to the statement list that list hands off to
(`spineStats`), is what bounds it.

**A binding whose remaining reader is a closure capture.** `cloiure/main$report_error`
binds `report-str` to a `with-out-str`, whose `s__1__auto__` is read only from
inside the `binding` form's `(fn* [] ...)`; the local's range therefore ends
before the closure is invoked, and cutting there put `report_str`'s own binding
inside the cut region while `err-path`'s initialiser, in the tail, still names
it. `Unable to resolve symbol: report_str`. The fix is `escapes(cut.bound,
cut.tail)` over the `this.lets` added between the open and the fire.

**A binding whose value is pasted somewhere else later.**
`cloiure/core/server$start_server` writes a `doto`, which is
`(let [G__2 (Thread. ...)] (.setDaemon G__2 ...) (.start G__2) G__2)`; the
trailing `G__2` is the form's value and reaches the text through `this.env` at a
read site outside the owner, so no textual check of the tail can see it.
`Unable to resolve symbol: G__2`. `cutLeaks` -- no other `env` entry may mention
the bound name or anything bound inside -- is what covers it, together with
declining the cut when `k.merge != null`.

**The bindings of one `let` share a scope end, and cutting one inverts the
group.** `cloiure/pprint$cl_format`'s float branch binds
`[n ... ee ... ww ... d ... dd ...]` in one `let`; cutting `n` and letting
`CloiureSugar.joined` fold what was left produced
`(let [ww (let [ee (let [n ...] ...)] ...)] ...)` with `d`'s initialiser naming
`n` out of scope. `LetExpr.doEmit` closes every binding of one `let` with one
label, which is the same fact `MERGES` reads, so `shared` -- decline while
another open cut has this end -- is the discriminator. Before it the AOT stopped
at `cl_format.clj:800` with `class=1953` of 2720 and a flattering
`differing=614`; after it, `class=2720 differing=883`.

**And one repair rather than a guard.** A cut that fires inside a subtree a later
`attempt` or `chain` retry discards leaves `fired` set with the marker nowhere in
the owner's text, so the tail would simply vanish. `healCuts` replaces any
surviving marker with its recorded tail at the top of `fold`, which restores
exactly the un-cut rendering; without it `cloiure/core$generate_class` came back
a placeholder.

### Placing an `extend-protocol` type spec at its own source line (2026-09-04)

**The obvious half of the `extend-protocol` fold is the wrong half, and it is
worth not re-deriving.** Folding nine `(extend ...)` calls into one
`(extend-protocol ...)` looks like it needs each type's spec padded down to the
line the source wrote that type on -- `cloiure.lang.LazySeq` at
`protocols.clj:97`, its `(coll-reduce ...)` at 98 -- and the machinery for it is
there: `CloiureWriter.Fn.cuts` will cut on any unique substring of the form
text, so keying on `"cloiure.lang.LazySeq (coll-reduce"` would place it.

It would be wrong. `emit-hinted-impl` builds the method map with `zipmap` and
`cons`, both of which drop the reader's `:line` metadata, so **the generated
`(fn ...)` has no line and inherits the top-level form's**: the reference
`protocols$fn__7` through `$fn__14` all carry `LineNumberTable` `[74]`, not 97
or 98, and `load()`'s own table says `line 74` nine times. Padding each spec down
to its source line would have moved eight classes *away* from the reference and
left the ninth. The fold with no padding at all -- everything on line 74, and
only the inner fragments that *are* source forms (`$fn__6`'s `(f)` at 77,
`$fn__11`'s two `.reduce` arms at 87 and 88) keeping their own pins -- is what
matched. Read the fn classes' line tables before deciding where to put a
resugared form; they are the whole answer and they took one `javap` to get.

### Emitting the fold as N separate `(extend-type ...)` forms (2026-09-04)

Rejected before it was built, and the reason generalises. One `(extend-type T P
...)` per type would sidestep the `parse-impls` ordering question entirely --
one key per map, so no `PersistentHashMap` and no hash order -- but N top-level
forms cannot share one line: the writer emits `out.nl()` after every top and
`Lines.to` only moves forward, so the second would land on 75 where the
reference wants 74. **The count of forms is what has to match, not their
spelling.**

### Writing the folded type fully qualified (2026-09-04)

`java.lang.Object` and `Object` are different symbols and above eight types that
decides every generated class's name. `parse-impls` accumulates with `assoc`, so
the ninth entry turns the array map into a `PersistentHashMap` whose iteration
order is a function of the key set alone. Measured on the built runtime with
`(keys (reduce #(assoc %1 %2 :x) {} xs))`: the source's nine spellings for
`CollReduce` iterate in exactly the order `__init.load()` shows, and the same
nine with `java.lang.Object` and `java.lang.Iterable` do not -- and reversing
the input changes nothing, so there is no write order that repairs it. Stripping
`java.lang.` in the type position is what made the nine-type fold rename 0
classes.

### Resugaring `defmethod` (2026-09-04)

**Named as half of this family and measured closed before anything was
written.** `(defmethod f dv [args] body)` expands to `(. f addMethod dv (fn
[args] body))` -- **one** form, so unlike `extend-protocol` it never had a line
to share -- and the emitter already writes that expansion as
`(.addMethod ^cloiure.lang.MultiFn f dv (fn [args] body))`, which is the same
form spelled out. Every `cloiure/pprint/pretty_writer$*` line table matches the
reference entry for entry after the placement rounds, and of
`cloiure/core_print.clj`'s 59 `defmethod`s only the `__init` differs at all. A
resugaring would change no byte of any class file and could only lose.
### Gating the top-level join on the top having a line of its own (2026-09-04)

**5 gained where the ungated rule gains 8, and the three it misses are
`cloiure/core/VecNode` with its factory and `cloiure/core$fn__67`.** A top whose
`CloiureNs.itemLine` is -1 is written at `formStart(unit, next)`, which is the
*previous* form's end line and so always at or before the cursor, so an ungated
"a top whose line is at or before the cursor joins the current line" joins every
line-less top unconditionally. That looked like the shape
`doc/DEAD-ENDS.md` already prices under "A line-less top written at the lowest
line its own placements name", so the join was built with a `boolean own = at >
0` guard first and measured: `differing=` 790 against the ungated 787, 5 gained
against 8, nothing lost either way. **It is not the same rule.** That entry
moves a line-less top *down* to a line inferred from its own placements, which
invents evidence; this one only declines to spend a newline on a form that has
none, and a joined line is never below where the newline would have put it.
The guard was removed.

The thing that does need a guard is a *lone* line-less top: see `doc/RULES.md`,
"No blank line after a `defn` either", where packing runs of them costs
`cloiure/core/reducers$fn__2` unless the previous top was line-less as well.
### The `LocalVariableTable`'s scope is evidence about the original's nesting, not about ours (2026-09-04)

**Stripping the `__auto__` counter on LVT-range disjointness gained 6 classes and
cost `behave.sh` `val=0 -> val=17`.** `Compiler.LetExpr.doEmit` appends
`objx.autoLocalID(lname)` to every local whose name ends in `__auto__`, so the
table says `cf__2__auto__1`, `cf__2__auto__2` where the source said `cf#` twice
and the compiler's *field* for the same capture says `cf__2__auto__`.
`CloiureForms.localNames` strips that counter only when the stripped name occurs
once in the class; the candidate widened it to "strip when the colliding entries'
LVT ranges are pairwise disjoint", which is exactly the condition under which two
`let`s can share a name. On the class file it is right --
`cloiure/pprint$pprint_let$fn__1` gives `format_in__2__auto__1` `[72,118)` and
`format_in__2__auto__2` `[150,196)`, disjoint, and both are separate `(let ...)`
forms in the source.

**It is right about the input and wrong about the output.** `cloiure/core_print
.clj`'s `Throwable->map` has two sequential `when-let`s whose bindings are
disjoint in the bytecode and which `CloiureBody` renders **nested**, the outer
`let` wrapping the whole continuation: `(let [temp__2__auto__
(.getLocalizedMessage t)] (let [temp__2__auto__ (ex-data t)] ...))`. Stripped,
the inner shadows the outer and `:cause` comes back `{:k 1}` where the reference
gives `"boom"`; `cloiure/pprint/utilities.clj` lost `cl-format` outright --
`"1234567|12534567|..."` for `"1234567|1,234,567|..."`, and five directives
throwing. 17 wrong values in two files, `differ=20 -> 37`, while
`differing=795 -> 789`, `cljsubst.sh` held at 45 of 45, all four sweeps held at 0
and `cljround.sh` held at 98.29%. **Only `behave.sh` saw it.**

**The layer that can decide this is `CloiureSugar.deauto`, not `localNames`.**
`deauto` already asks the same question of the *printed form* -- two names in one
`__auto__` stem group are renamed to the stem when their occurrence spans in the
flat atom sequence do not overlap -- which is the nesting the emitter actually
produced rather than the nesting the input had. Stripping earlier destroys the
information `deauto` needs: with both locals already called `cf__2__auto__` it
cannot tell them apart and cannot decline. What is left of the family is
**66 numbered `__auto__` names in 3 files** (`format_in__2__auto__` 28,
`cf__2__auto__` 18, `n__2__auto__` 16, `iter__1__auto__` 4, in `genclass.clj`,
`pprint/utilities.clj` and `pprint/dispatch.clj`) and **9 classes whose only
instruction difference is the closure field name**, all nine
`pprint$pprint_let$fn__1$*` and `pprint$pprint_ns_reference$fn__1$*`. The
question to answer is why `deauto` declines those nine, not how to bypass it.

### The trailing `nil` cannot be told from a real one in the text (2026-09-04)

**The `-aconst_null -pop` family is 7 classes and it is `discarded()` firing on
a `nil` the reference really has.** `cloiure/pprint$pprint_map$fn__1` reads
`214: invoke; 219: pop; 220: aconst_null; 221: pop` where ours goes straight
from the `pop` to the next statement: `pprint-logical-block` expands to `(do (if
(level-exceeded) ... ...) nil)` and its whole form sits in statement position,
so the macro's own trailing `nil` is evaluated and discarded. `core$defmulti` is
the same fact from the other side -- `(when (= (count options) 1) (throw ...))`
is a statement, the `if`'s `nil` else arm emits `aconst_null; pop`, and we
render `(if c (throw ...) (let [options ...] ...))`, folding the continuation
into the else because the then arm cannot reach it.

**Both are the rule `doc/RULES.md` records as "a `(do X nil)` whose own value is
discarded is `X`", which was worth 51 classes, and the two cases are
indistinguishable in the text it operates on.** A `nil` in an emitted form has
two origins: an `aconst_null; pop` the class file really carries, and one the
emitter synthesised to give a branch or a void call a value. `core$await1` is
the second -- `(do (if c (do (await a) nil) nil) a)` against the source's `(when
c (await a)) a`, where the reference's then-arm is just `invoke; pop`. Dropping
is right there and wrong in `pprint_map`, and `discarded` is a string rewrite
over `topForms` with no way to ask which it is looking at.

**A probe settles that the shapes themselves are not the discriminator**:
`(if c (throw ...))` and `(when c (throw ...))` compile to identical bytecode
under this module's own compiler, `NilExpr.emit` popping in `C.STATEMENT` for
the implicit else exactly as for an explicit one. So the fix is not a better
pattern; it is carrying the provenance of each synthesised `nil` from
`CloiureBody` to `discarded`, the way `envForms` carries a stripped operand
beside the `String` instance `env` holds. Not attempted. 7 classes.
### An anchor floor taken over every pinned cut below, rather than only the contained ones (2026-09-04)

**A `proxy` pins its method fns out of line order, and that is what breaks a
floor.** "A cut is dropped when a pinned cut lies inside the text it places and
names a lower line" was built twice more loosely first, and both were scored
offline from one instrumented decompile -- 34261 placements over 1916 `cuts()`
calls, each dumped with its position, its line, and whether it is in `EXACT` and
in `PINNED`.

Taking the floor over the **minimum** pinned line at any later position drops
**145 cuts across 15 blocks**: `pprint$init_cap_writer` 38 of 41,
`pprint$column_writer` 29 of 32, `capitalize_word_writer` 26 of 33,
`upcase_writer` and `downcase_writer` 14 of 17 each. Taking the **maximum**
instead drops 95, and `init_cap_writer` is still 35 of 38. The cause is the same
in every one: `(proxy [java.io.Writer] [] (write ...) (flush ...) (close ...))`
renders each method's fn as a separately pinned text, and the last of them in the
text is `(.write ^java.io.Writer writer ^chars cbuf ...)` at position 1457 naming
line 1162 where every cut before it names 1164 to 1186. A pinned cut later in the
text is not evidence about a cut earlier in it unless the earlier one's own text
*contains* it. Containment drops 19 cuts across 14 blocks and gains a class;
neither of these was built, because the offline score was enough.

### The `exact` and `pinned` sets snapshotted per arity (2026-09-04)

**It is a real defect and fixing it is net -1.** `Fn.write` folds every arity
first, clearing `CloiureBody`'s placement maps before each, and snapshots
`placements()` per arity into `places`; the write loop that follows then calls
`Fn.body` with `places.get(i)` but with the **live** `CloiureBody.exact()`, which
by then holds only the *last* arity's set. For a multi-arity `defn` every arity
but the last therefore has its cuts scored against the wrong firmness, and a cut
that should be firm reads as inferred. Snapshotting `exact()` and `pinned()`
beside `places` and reordering them with `order` is 20 lines and measures
**0 classes gained, 1 lost -- `cloiure/core$symbol` -- `differing=` 733 -> 734**.
Reverted. The floor rule it feeds drops *fewer* cuts when more of them read as
firm, so the correct sets admit cuts the wrong ones suppressed, and on this
corpus the suppression was right more often than not.

### The `(def directive-table ...)` of `cl_format.clj` has a line and `itemLine` does not find it (2026-09-04)

**Closed. The entry below is kept because its last sentence was right and the
sentence before it was wrong.** `itemLine` did return -1, and not because the
lookup failed: the `Top` it was answering for was born on the *`setMeta`* item,
whose range is `[2082, 2094]`, and the eighteen entries at 1327 are inside the
`bindRoot` item at `[2096, 5795]`. `CloiureNs.record` creates the `Def` at
`setMeta` and lets `bindRoot` only fill in the value, so every valued `def` in
the project asked the wrong range. `doc/RULES.md`, "A def's line is in the
`bindRoot` its `setMeta` opens", has the rule and its worth. It was **not** the
`pin`/`agree` `-1` that erases a placement already made -- that is a different
`-1` in a different map, and this one never reached `cuts`.

**Not a dead end yet, but the cost of not writing it down is another probe.**
`cloiure/pprint/cl_format.clj:1327` is `(defdirectives (\A ...) ...)`, one
top-level form expanding to `(def directive-table (hash-map ...))`, and its 28
generated `pprint$fn__NN` classes are the largest single `SHIFT-1` family left --
their whole `LineNumberTable` one line above the reference's, nothing else
differing. `cl_format__init.load()` carries `line 1327: 2102` and 17 more entries
at 1327, so the line is in the class file; `CloiureNs.itemLine` returns **-1** for
that item, instrumented, and so does it for the `(def param-pattern ...)` beside
it, which makes the two a run of line-less tops packed onto 1326 -- the line the
source leaves blank. The `SourceDebugExtension` of `pprint$fn__20` is
`1325#1,282:1325`, so the spans say only that the previous form ends at 1325 and
this one at 1606; **the only evidence for 1327 is the `load()` table that
`itemLine` is already reading**, so the fix is in the range it matches against
and not in a new source of lines.

### The gensym prefixes are not what identifies a `doseq` (2026-09-04)

`doseq` binds its four loop locals with `(gensym "seq_")`, `(gensym "chunk_")`,
`(gensym "count_")` and `(gensym "i_")`, so requiring the emitted names to carry
those prefixes looks like the free half of the discriminator. It folded **22 of
47** and the 25 it refused were not near-misses: `cloiure/genclass`'s second
`doseq` comes back `(loop [chunk_7 (seq var_fields) chunk_6 nil i_7 0 i_6 0]
...)` with the seq local named `chunk_7`, and `cloiure/core_proxy`'s reads
`(if-let [seq_2 (seq seq_6)] ...)` where the outer local is `seq_6` and the inner
rebinding `seq_2`. The names come out of the `LocalVariableTable` by way of the
decompiler's own slot naming, which reuses a name from another slot freely; they
are a fact about the class file's locals and not about the macro. Dropping the
prefixes for "four distinct plain atoms" and keying the walk branch on the inner
`when-let`'s own name took the fold to **37 of 53** with 0 lost. **A generated
name is evidence only where the generator, not the decompiler, is what wrote the
spelling** -- which is why `and__N__auto__` is conclusive and `seq_N` is not.

### A package name is not a discriminator for a compiler-inserted cast (2026-09-04)

`d6a4635d` suppressed `argument`'s `castName` for an `RT.intCast:(J)I` whose
receiver is not `cloiure/lang/*`, and measured the half it removed: 73 removals,
all right. It did not measure the half it kept, and that half was wrong 77 times
out of 78 -- every `(.nth c (int i))` in a chunked `for` or `doseq` expansion,
where `core.clj`'s own macro writes `(.nth c# i#)` and `MethodExpr.emitTypedArgs`
inserts the narrowing. The one `cloiure/lang` receiver that really does carry a
source-written cast, `cloiure/gvec.clj:309`'s `(.nth this (int k))`, is held by
the `i2l` widening mark and not by the package test, so the package test was
protecting nothing it needed to protect. **Score a suppression over the
decisions it leaves standing as well as the ones it changes**; a guard measured
only on its removals is a guard measured on half its decisions.

### Padding a class-less top to the *next form with a line* swallows the tops between (2026-09-04)

**5 boundaries lost and `data-reader-urls` pushed two lines down, from one
word.** `writeBootstrap`'s tops are padded to the end their class files record,
and a top that generates no class has to take that end from the *next* form's
`span[0]`. The first version scanned forward to the next top whose `own` line is
positive, which is the right question for "which form comes next" and the wrong
one for "how far may I pad": a run of line-less tops then all compute the same
target, the first one takes it, and everything after it is pushed past its own
line. `core.clj:8069` is the case -- the `*default-data-reader-fn*` docstring
def is padded to 8069 correctly, but the two class-less defs before it had
already been padded there, so `data-reader-urls` moved from 8071 to 8073 and its
whole body with it. The bound is the *immediately* following top, `owns.get(i +
1)`, and padding is skipped entirely when that one has no line either: 34
boundaries gained and 0 lost, against 33 gained and 5 lost.

The general shape is worth keeping: **a bound derived from "the next thing that
knows where it is" is not a bound on "the next thing that will be written".**

## Two ways to emit the `assert-args` guard as a statement, and the discriminator that separates it (2026-09-04)

**The 12-class STMTIF family is `(when-not c (throw ...))` in statement position
and both attempts to reach it cost a round each.** The reference for
`cloiure/core$let` is `(do (if A nil (throw ...)) (if B nil (throw ...)) VALUE)`
-- pc `14: aconst_null`, `15: pop`, `16: goto 125` on the surviving arm -- and
the emitter renders `(if A (if B VALUE (throw ...)) (throw ...))`, which is the
same program with the `aconst_null; pop` gone and one local clear moved. The
family is every `core.clj` macro whose body opens with `assert-args`.

**First attempt: fire when one arm exits and the *other* arm's own value is
`nil`.** `ifCore` reaches that state at 37792 of its 39759 sites, and the arm
that reads `nil` is the wrong one -- the falling arm's own text is `nil` before
`joinArm` at almost every site in the module, because `value(null, k)` returns
`"nil"`. Emitting `(do (if cond nil <exit>) <continuation>)` there gave **0
gained, 10 lost**, `differing=714 -> 724`, and the losses are the shape the rule
cannot tell apart: `cloiure/tools/deps/interop$validate_version` is
`(if version (when (< version 1347) (throw ...)) (throw ...))` and came back
`(do (if version nil (throw ...)) (if (< version 1347) (throw ...) nil))`, which
adds an `aconst_null; pop` the reference does not have.

**Second attempt: swap the two, putting the continuation's `throw` into the if
and the exiting arm's body after it.** That is the shape the reference has, and
it fired: `cloiure/core$let` came back `(if (vector? bindings) nil (throw ...))`
followed by the second guard. It measured **1 gained, 16 lost**,
`differing=714 -> 728`, and it also broke the Java half -- `differing_class=1`
on `CloiureBody.class` itself. The 12 it was built for did not reach identity
either way, so even the right shape only moves them within the tier.

**The discriminator is `aconst_null` immediately followed by `pop`, and it
separates 26 of 26.** Counted over the reference class files with `javap`, all
12 STMTIF classes carry 3 or 4 such pairs and all 14 of the classes the second
attempt regressed carry **0**. Counted per *site* from an instrumented
decompile -- `nilPop(Statement)` walking a `BasicBlockStatement`'s own
`BasicBlock` for the adjacent pair -- 37 of the 39 candidate sites in the 12
have `nilPop(then) == 1` and all 34 candidate sites in the 14 have 0. The dup
cleanup of Clojure's truthiness test is a bare `pop` with no `aconst_null`
before it, so it does not pollute the count; 6828 of 11288 candidate sites see
one and none of them counts.

**The `nilPop` score was right about the classes and wrong about the site, and
that was not established until 2026-09-06.** Counted per class over `javap` it
separates 26 of 26; counted per *site* it is reading a pair that belongs to
something else. `nilPop` of the arm that falls through is **0 at all 7813**
candidate sites of a whole-module decompile -- the guard's own `aconst_null;
pop` merges into the first basic block of the fall-to statement, at exactly
`fallTo.getStartEndRange().start`, which is outside both arms and outside
`nilBetween`'s open interval. `nilAtJoin` is that offset; `doc/RULES.md`,
"The statement guard's own discarded `nil` is at the join, not in either arm".

**Wiring that discriminator into the second attempt is inert.** Guarding on
`nilPop(then) + nilPop(els) > 0` measured **0 gained, 0 lost** at
`differing=676`: the guard is true at the `core$let` sites and the emission arm
of the rule is not reached there, because by the time the rule runs `reach` is
the whole continuation rather than the `(throw ...)` the test requires. The
predicate is right and the place it is asked is wrong -- the rule wants to be
decided before `armTail` folds the continuation in, not after -- so what is left
is a restructuring of `ifCore`'s arm handling and not a guard. Three rounds and
three instrumented decompiles; the `nilPop` score is the part worth keeping.

**And the helper cost a fixpoint.** `nilPop` was written `if (st == null) {
return 0; } int n = 0; ...` and came back from its own round as an `else` arm,
so `iterate.sh` reported `differing_class=1 differing_java=1` on
`CloiureBody.java` with the clj half unmoved. A new helper in this module has to
be written in the shape the decompiler emits, which is the fact `CLAUDE.md`
now records.

### The `end` fallback in `writeClass` was landed twice (2026-09-04)

**Not wrong, just paid for twice, and the second copy was smaller.** A `def`
whose value generates no class has no `SourceDebugExtension` span of its own, so
`formEnd(unit, at)` is -1 and the closing paren is never padded; before the
`itemLine` rule above the whole form was written at `formStart(unit, next)`,
which is the *next* form's span start and so this form's own end line, and the
padding was an accident of being written there. `cloiure/math.clj`'s `(def ...
PI Math/PI)` is 33-40 in the source, was written at 40, moved to 33, and
`math$sin`'s span then read `33#` against the reference's `40#`. This branch
added `if (end <= 0 && next > 0) end = formStart(unit, next);` and measured **13
gained, 0 lost**; master landed `formClose(unit, at, next)` in the same window,
which is the same fallback with two guards this branch did not have --
`trail >= at && trail < next`. The merge took master's side whole. **The lesson
is the ordering, not the rule**: a placement change that moves a form's start
also moves the *previous* form's recorded end, so measure the SMAP side of the
same round rather than leaving it for the next one.
### Two more shapes of the duplicate-placement rule, both measured (2026-09-04)

**Firm duplicate cuts: 21 closed, 18 opened.** Both offsets of a duplicated
placement are exact `LineNumberTable` entries, so treating the pair the way
every other exact placement is treated -- `firm`, hoisted, immune to the `floor`
filter -- is the obvious reading and it is a wash. The assignment "lower line to
the earlier occurrence" is right often but not always, and a firm cut that is
wrong cannot be withdrawn by anything downstream: 12 of the 18 it opened were in
`cloiure/core$generate_proxy`, where a duplicate's higher line fires before a
form that wanted an earlier one. Emitting the pair **soft** and letting the
existing `floor` filter arbitrate makes the same rule 14 for 2.

**A sixth cut field to drop an overshooting duplicate: 606 against 605, and it
broke the Java round-trip.** Marking a duplicate-derived cut and removing it
whenever any later cut wants an earlier line does fix the two `iname__1`
regressions -- `core_proxy.clj:53` comes back -- and costs 3 classes elsewhere,
so the tier is worse by one. It also cost a round: the nested loop it needs came
back from the decompiler in a different shape and `iterate.sh` reported
`total=2154 differing_class=2 differing_java=1` on `CloiureWriter.java` itself.
**A new helper in the decompiler has to be written in the shape the decompiler
emits**, and this is the second time in one day that rule has been paid for.
The first was `record`'s `had.intValue() > 0`, which comes back as `had > 0`.

**Keying placements by position rather than by text is the fix this one only
approximates, and it is not a small change.** The exact answer is to carry an
identity through the concatenation -- a sentinel in the text, stripped at emit
-- so that every occurrence is addressable and no uniqueness test is needed. But
every consumer of the body text matches on it: `CloiureSugar`'s form parser, its
`rekey`, `CloiureNs`, and `cuts`'s own `indexOf`. Two occurrences is the case
that pays; three or more remains unaddressable and is still voided.
## The mirror of the `let` hoist does not sink (2026-09-04)

**`SLOTS`' other half needs a binding pushed *into* the next binding's
initialiser, and the symmetric rule cost 7 classes and gained none.** The hoist
that closed the ours-lower half reads `init`; the sink reads `out`, and the
arithmetic looked identical: at `oneExprent`'s let site, if `out` is `(let [B b]
REST)` with `slot(B) <= slot(A)`, then `B` reuses a slot `A` cannot still be
holding, so `A` belongs inside `b`. Worked on paper for `pprint$write`: the
chain `optval 4, pred__ 5, expr__ 6, base_writer 5` sinks `expr__` into
`base_writer`, then `pred__` into that, and comes out as the original
`(let [optval A base-writer (let [pred__ = expr__ optval] (cond ...))] ...)`.

**Built, it never fired on `write` at all and fired seven times where it should
not have**: `differing` 606 -> 613, closing nothing and opening
`core$fn__6`, `core$fn__7`, `pprint$fn__19`, `test$fn__2`, `test$fn__3`,
`test/junit$fn__3` and `tap$fn__2` -- all seven top-level `$fn__N`, so the
misfire wants a form whose continuation is a top-level `do`. `write` is
untouched because by the time `expr__`'s let site runs, `out` is not a bare
`(let [base_writer ...] ...)`; the emitted text there is nested inside the two
`binding-map` `try`/`finally`s, and the single-pair test rejects it.

The lesson is the one the hoist got right by accident: **the hoist rewrites a
form it built itself one frame earlier, and the sink rewrites the form its own
continuation built, which is any shape at all.** A rule that reaches into
`rest.get()`'s result needs to be written against the shapes that continuation
can take, and the seven regressions are the enumeration nobody did.


## Hoisting a `recur` shared by both arms of an `if` (2026-09-04)

**Two builds, both inert on the clj half, and the second broke the Java one.**
The defect is real and is described in `doc/FRONT.md`, "`residue` is five
markers of one question": `cloiure/string/escape` emits the loop's `(recur (inc
index) buffer)` inside *both* arms of an `if-let` where the source has it once
after the whole form, and ASM's dead-block marker (`nop nop athrow`) counts 10
classes where we do that and the reference does not.

**First attempt: in `ifCore`, when neither arm falls and neither is reached,
strip a trailing `(recur ...)` common to both and emit `(do (if cond A' B')
(recur ...))`.** `differing=603` unchanged, **0 gained and 0 lost**, and
`differing_class=0` -- the helpers happened to round-trip. It never fired,
because the arms are not bare `(do ... (recur ...))`: the then arm of a
`when-let`/`if-let` is `(let [replacement temp__1__auto__] (do ... (recur ...)))`
and the test `arm.startsWith("(do ")` declines it.

**Second attempt: descend through one leading `(let [...] ...)` or `(loop
[...] ...)` wrapper, declining when any word of the `recur` text also occurs in
the binding vector**, which is a conservative stand-in for "the recur does not
read a name the wrapper binds". Also **0 gained and 0 lost at `differing=603`**,
and this time `differing_class=4 differing_java=1`: the longer helper changed how
the decompiler renders `CloiureBody.java` itself. Reverted.

**So the arms this shape produces do not pass through the site that was
patched.** `ifCore`'s final `iff` is reached only when the two arms were rendered
by `value()`; `escape`'s are not, and the next thing to establish is which of
`ifStat`, `ifHead`, `chain` or `nested` builds them -- one `getenv`-gated print
at each of the four, on one decompile, rather than a third patched round. Both
attempts together cost two builds and two rounds and moved nothing, which is the
price of patching a site before establishing that the shape reaches it.

## Five ways to close a `let` where its scope ends, and all five lost (2026-09-04)

**The evidence is unambiguous and every implementation of it was in the wrong
frame.** `Compiler.LetExpr.emit` ends a binding's `LocalVariableTable` entry at
the `let`'s lexical end, the round's entries are longer than the reference's on
92 of the 592 differing classes, and `CloiureBody.oneExprent` wraps the whole
continuation in every `let` it emits. So "close the `let` where the scope ends"
is a rule with a measurement behind it. Measured from `592` on the harness that
decompiles `alliin.cloiure` and AOT-compiles the emitted `.clj` against the
reference build:

| attempt | guard | result |
| --- | --- | --- |
| split `out`'s top-level `(do ...)` after the last form mentioning the name | `lv.getEnd() < max(lv.getEnd())` over the method | 592 -> **603**, 8 closed, 19 opened |
| the same | a `regionEnd` field set in `seq` when `after == null` | 592 -> **593**, 6 closed, 7 opened |
| the same | the next statement's start, carried in a field set in `exprsTail` and `ifHead` | 592 -> **601**, 2 closed, 11 opened |
| a real statement cut in `exprsThen` -- render `stats[i..cut)` with `after = null` and the rest beside it | the first `stats[j]` starting at or after `lv.getEnd()`, plus an `escapes` check | 592 -> **593**, 0 closed, 1 opened |
| the same cut added to `ifStat` | the same | **the AOT stopped**: `Syntax error compiling recur at (cloiure/core.clj:7574:14)` |

**The three string guards each traded one set of misfires for another**, which
is the signature of reading the right evidence in the wrong frame rather than of
a guard that needs one more condition. `core$throw_if` is the case that walks
through all three: its `let` is inside an `if` arm, so its scope ends before the
method does and the first guard split it; the second guard rejected it only when
`after` happened to be null; the third read a field that a deeper frame had
already overwritten.

**The fourth attempt is the right shape and it never fired on any of the 17.**
It cuts the statement list, which is where the split actually lives, and the
scope table before and after it is identical on all 17 -- because the bindings
in question are assigned in an `IfStatement`'s *head* block, which reaches
`oneExprent` through `ifStat` and `ifHead` rather than through `exprsThen`.
`pprint$fn__5`'s `temp__2__auto__1` is a `when-let`, so its store sits in the
head of the `if` the expansion produced.

**And the fifth says why that path is harder than it looks.** Cutting an if's
head separates the arm from the continuation it jumps into, and
`cloiure/core.clj:7574` is a `recur` whose recursion point went with it. Any
version of this rule has to cut *after* the if's arms have been rendered, not
before, and the cut has to leave the arms' continuation intact. That is a
change to how `ifCore` receives its continuation, not a guard.

`hoisted` is the opposite direction of the same fact and it landed, so the
asymmetry is worth stating: shortening a scope is a rewrite of a form
`oneExprent` built one frame earlier and is local; lengthening one -- which is
what closing a `let` early does to everything after it -- moves a statement
between two frames, and no string rewrite reaches that.
### The third attempt found the site and the hoist still does not pay (2026-09-04)

**The guard was wrong, not the site, and one print said so.** The entry above
records two inert attempts at hoisting a `recur` shared by both arms of an `if`.
The third instrumented `ifCore` instead of patching it: one `getenv`-gated line
at the `iff` construction over a single module decompile, **3443 sites where
both arms mention `recur`, 75 of them across 17 classes with the trailing
`(recur ...)` identical, and all 75 in the single state `tf=false ef=true
ctm=false cem=false ctr=false cer=false`.** Both earlier guards required
`!thenFalls && !elseFalls`; the else arm falls, and its `recur` is the
continuation `joinArm(b, armTail(...))` appended.

**With the guard corrected the rule fires and the output is right.**
`cloiure/string/escape` comes back with one back edge and the statement `if` the
source wrote. Against the 595 baseline it measures **0 gained, 0 lost** on the
clj half -- all 17 classes differ for other reasons too, so the removed dead
block is absorbed -- and `differing_class=4 differing_java=1` on the Java half,
the helper changing how the decompiler renders `CloiureBody.java` for the third
time in this file. It also drops the emitted `if-let` count from **45 to 44**,
because `CloiureSugar` matches `(let [temp] (if temp (let [x temp] A) B))` as a
whole form and the hoisted `do` breaks it.

**So it is declined on the arithmetic rather than on the mechanism**: a fidelity
gain at 75 sites, a fidelity loss at one, zero movement on every count, and a
`CloiureBody.java` re-adoption to pay for. It becomes worth landing the moment
either the `if-let` matcher sees through a trailing `do` or the other reasons
those 17 classes differ are closed, and at that point the guard above is the
whole change. Cost of the three attempts: three builds, four rounds and one
instrumented decompile; the decompile is the only one that produced a number
worth keeping.


### The N-occurrence rule without the compound-form guard (2026-09-04)

**11 closed, 10 opened, and the output is visibly wrong.** Pairing the i-th
occurrence of a placement key with the i-th distinct line it was placed at is
right for a form and wrong for a symbol, because a symbol is a substring of
everything around it and its occurrences are not the sites the lines came from.
`rf` in `cloiure/core.clj`'s `filter` transducer occurs three times at three
lines, so the rule cut inside the parameter vector:

    ([pred] (fn [
    rf] (fn ([] (
    rf)) ([result] (

and the ten transducer `$fn__1$fn__1` classes the previous round closed came
back. Requiring the key to start with `([{#` fixes it; the guard is the whole
difference between 11-for-10 and 12-for-2. **A placement key is a substring
match, so any rule that keys on one has to ask whether the substring is a form.**

### A killed compound command left a `verify.sh` running, and the numbers it
wrote were read as the new ones (2026-09-04)

A `make.sh && mkcorpus && nohup verify.sh &` chain hit the 10-minute tool
timeout during `make.sh`. The visible result was that nothing ran -- no output,
exit 143 -- but the shell had already been started, so 16 minutes later
`verify.sh` began, wiped `build/rounds/1` and appended to `.tmp/cdiff.1`,
while the `verify.log` still on disk was the *previous* run's. Reading it gave a
gate verdict for a build that no longer existed, and the "identical 11 closed /
10 opened" it reported was the earlier variant's, measured twice.

Two habits fall out. **Confirm which build is installed before reading a
number** -- `cmp build/modules/alliin.decompiler/<one class>` against the
candidate build directory is one line and it is definitive. And **start a long
run as its own command and wait on its artifact**, never inside a chain whose
earlier step can be killed; `until grep -qE 'all clean|FAILED' <log>; do sleep
45; done` is the wait, and `rm` the log first so a stale one cannot satisfy it.

### The `(def ...)` arm's cuts reach the closures and cost the directives (2026-09-04)

**8 gained, 19 lost, `class=2720 differing=560 -> 571`. Reverted.** The
`(def name value)` arm of `CloiureWriter.writeClass` appends its value with no
cuts, and `doc/DEAD-ENDS.md`'s earlier entry priced giving it the cut machinery
at **0 classes moved** because the forms it was built for are written at their
own end line. That reason is gone for `cl_format.clj`'s `(def directive-table
(hash-map ...))`, which since "A def's line is in the `bindRoot` its `setMeta`
opens" is written at 1327 with its paren padded to 1606 and 280 addressable
lines between, so the experiment was re-run.

**Two changes were needed and neither works alone, and that is the part worth
carrying.** `CloiureNs.record` renders the value at the *`bindRoot`* item while
the `Top` is created at the `setMeta` item, so `settle` snapshots an **empty**
placement map onto it -- the same off-by-one-item as the line. `replace(out,
def)` re-keys the `Top`'s `places` and `exact` from `CloiureBody.placements()`
after `record` returns, and `writeClass` then routes the value through
`closed(..., -1, top, bound)`. **Routing the value through `Fn.cuts` and `emit`
*without* the `replace` half changes 0 files and fires for no `def` at all**,
which reads as "`directive-table` does not take that path" and is not what it
means: it takes the path with an empty map. That is also the whole of the
"placements exist and never reach the cutter" symptom -- `place` called 3450
times above line 1330 while `hits` sees 1301, 1302, 1303 and then nothing until
1618 -- and `CloiureNs.settle` is indeed where it is lost, but the fix is at
`record`'s call site rather than in `settle`, because `settle` is called before
the item that renders the value has run.

**Ungated it is a 127-class regression**, `560 -> 687`, and the mechanism is
worth keeping: `bound` is `formEnd(unit, at)` and is **-1** for a `def` that
generates no class, and a bound of -1 admits a line from any later form. It
moved `cloiure/test.clj`'s `(def ^{:dynamic true} *testing-vars* (list))` from
line 261 to **369**, inside a later form's text, and everything below it with
it. Gating on `top.line > 0 && bound > 0` fixes that and leaves a two-file
radius, `instant.clj` and `cl_format.clj`.

**Gated it is still a net loss, and the reason is the form itself.** The 8 it
gains are exactly the deep-negative family the `LineNumberTable` partition named
-- `pprint$fn__26$fn__1`, `$fn__36$fn__1`, `$fn__38$fn__1`, `$fn__38$fn__2`,
`$fn__39$fn__1`, `$fn__41$fn__1` at `-40`/`-135`/`-168`, and
`instant$fn__2$fn__1`/`$fn__3$fn__1` -- so a cut inside a `def` value does reach
a closure body. The 19 it loses are `pprint$fn__27` through `$fn__53`, the
*outer* directive closures, every one of which the previous rule had just taken
to byte identity. `cl_format__init.load()` puts **all 70** of its entries for
that form on line 1327: the outer level of the `hash-map` is one line in the
class file and only the closure *bodies* are below it, so any cut at the top
level of the value is wrong by construction while the same cut inside a `(fn`
is right. **The closure-interior filter was then built, and it changes nothing.**
`closureDepth(text, at)` counts the `(fn ` and `(fn*` forms enclosing an offset
-- a single scan with string and character-literal handling, so `cl_format`'s
`\(` and `\)` do not perturb the paren depth -- and `inner()` admits only cuts
at depth greater than 0, which is exactly "not the outermost closure". Measured
against master at 550: **8 gained, 19 lost, the same 27 classes and the same
two-file radius**, `instant.clj` and `cl_format.clj`. `shape.sh` clean on both
files. Reverted.

**It changes nothing because the 19 were never placed by a cut of their own.**
They are pushed. `emit` writes `text[from, cut)`, pads to the cut's line and
continues, so a cut that puts `pprint$fn__26$fn__1` on 1367 puts every character
after it -- directives `\C` onward, whose own `(fn` the reference reads at
**1327** -- on 1367 or below. The reference tables say so directly:
`pprint$fn__26` is `[1327, 1367, 1368, 1369, 1370, 1371]`, `pprint$fn__26$fn__1`
is `[1367, 1368]`, `pprint$fn__27` is `[1327]` alone and `pprint$fn__38` is
`[1327, 1462]`. **The outer `(fn` carries the macro call's line and its body
carries the argument's own**, which is the `defdirectives` macro and not a
placement, and a monotone line cursor cannot return to 1327 after visiting 1367.
**No cut ordering, filter or bound reaches this family**; the inversion is to
emit the `(defdirectives ...)` call, which is a `CloiureSugar` resugaring.
## The split key that follows the bytecode does not follow the text (2026-09-04)

**`recordSplits` names a nested `let` by the pair `<outer run's last name>
<inner run's first name>`, and that name is wrong whenever the outer `let`
binds anything after the nested one; correcting it closed 0 and opened 3.**
The case that shows the defect is `cloiure/main$report_error$fn__2`, whose
reference `LocalVariableTable` reads `w@56+28`, `f@34+59`, `_@97+3`, `this`.
Two runs -- `[w]` inside `[f, _]` -- so the split recorded is `"_ w"`, where
the `let` actually nested is `f` around `w`: `_` is the `catch` binding of the
enclosing `try`, three bytes from the end, and nothing in the table says it is
not a `let`. `CloiureSugar.mark` looks up `"f w"`, finds nothing, and
`merged` flattens the two into one `let`, which is why that class reads
`f@34+59 w@56+37` with both ending at 93.

The correction is one line and reads right: pick from the outer run the last
binding whose *start* precedes the inner run's first start -- `f@34 < w@56`,
`_@97 > 56` -- so the key becomes `"f w"`. Built two ways and measured both.
Replacing the old key gives `class=2720 differing=612 -> 615`, and **recording
both keys gives exactly the same 615**: `pprint$choice_conditional`,
`execute_format` and `float_parts` open and nothing closes. Since the both-key
form can only add splits, and a split can only *prevent* a merge, those three
depend on merging at the pair the old key names -- the outer run's **last**
binding against the inner run's first.

**So the emitted text's nesting order is not the bytecode's start order, and
neither key is right on its own.** The old key is right when the nested group is
emitted after the outer run's later bindings, the new one when it is emitted
between them, and the `LocalVariableTable` alone does not say which. A rule here
needs the emitted form, not the table.

The first form of it also cost a round to a shape defect: `int at =
starts.get(i).get(0).intValue();` and `above.get(pick).intValue() > at` came
back from their own round without the `.intValue()`, so `CloiureBody.java` did
not reproduce and `iterate.sh` reported `differing_java=1` on the file the
change was in. Auto-unboxing is what the decompiler emits.

### The class literal is right output and costs 12 classes -- landed later at 0 cost (2026-09-05)

**Superseded. The entry below is kept for the measurement and because its
attribution of the 12 was wrong.** Re-measured the same evening on top of
`fcdbc415` and the host-call unboxing rule, the identical patch is **1 gained, 0
lost**, `class=2720 differing=531 -> 530`, with the two-way instruction mass
over the 531 differing classes going **25757 -> 25685**. Whatever coupled it to
the twelve had gone; the entry below blamed the ORDER family's `let`-nesting
rule, and that is wrong -- `recordSplits` builds `SPLITS` and `MERGES` from the
reference's own `LocalVariableTable` keyed on **local variable names**, which a
text-length change cannot flip. The rule that *can* change an emitted shape from
an unrelated text change is `cond`'s, whose `lineOf(f, places)` lookup is keyed
on the node's rendered text, so shortening any text in the same body changes
what else is in that map. `doc/RULES.md`, "A class literal is a symbol, not a
`classForName` call", has the landed rule.


**`RT.classForName("java.lang.Integer")` is how the Clojure compiler emits a
class literal, and the emitter renders it back as the call.**
`Compiler.ObjExpr.emitValue` pushes the class name and invokes
`RT.classForNameNonLoading` **inline**, wherever the value is needed, so a class
literal inside a lifted constant never reaches `CloiureConstants.build`, which
only inspects the top of a `static field = <value>` assignment. `CloiureBody
.invocation` then renders the initialiser as an expression and the source comes
back `[(cloiure.lang.RT/classForName "java.io.InputStream") (cloiure.lang.RT
/classForName "java.io.OutputStream")]` where `cloiure/java/io.clj:305` writes
`(defmethod do-copy [InputStream OutputStream] ...)`.

**96 of the 98 emitted sites are invented.** The shipped `.clj` write
`classForName` **four** times -- three in `genclass.clj`, one in
`reflect/java.clj` -- and **none with a string literal**; all four pass a
computed expression. So "a single argument that is a `String` constant naming a
valid type symbol" separates the compiler's emission from a source-written call
exactly on this corpus. The 98 are `cl_format.clj` **72** (49
`java.lang.Integer`, 23 `java.lang.Character`, all inside the directive table),
`io.clj` 24 and `core.clj` 2.

**The rule closes a COUNT sub-family exactly and `differing=` cannot see it.**
`classLiteral(inv)` in `CloiureBody.invocation` returns the symbol, 17 lines,
`shape ok`. Measured against master at 538: `cloiure/pprint/cl_format__init`'s
`LineNumberTable` goes **153 -> 81, the reference's exact count**, and
`cloiure/java/io__init`'s **199 -> 175, likewise exact** -- one entry per
sub-form, and the 72 invented calls were 72 sub-forms. `io__init`'s code length
goes 5328 -> 5340, the reference's. Neither class becomes identical, because
both differ for other reasons as well, which is the "a class already differing
absorbs a gain invisibly" trap read from the other side.

**It is 0 gained and 12 lost, and all 12 are the same thing.**
`cloiure/java/io$fn__48`, `core$emit_defrecord$eqhash__1`, `$iobj__1`,
`$irecord__1`, `core$preserving_reduced$fn__1`, `core$run_BANG_$fn__1`,
`core$with_redefs$fn__1`, `core$with_redefs_fn$fn__1`, `core/protocols$fn__17`,
`data$fn__12`, `io$fn__50` and `io$fn__55`. Every one has **identical
instructions and an identical set of lines**; what differs is the
`LocalVariableTable` **entry order** and the pool order that follows it --
`io$fn__48` swaps `buffer` and `in`. That is the ORDER family, the `let`-nesting
rule, which is keyed on rendered text, so shortening a text in the same file
changes what it matches. The coupling was not chased further: `merged` is
contended and the rule cannot land at -12 regardless.

**Not landed.** The patch is 17 lines in `CloiureBody.java` and is kept at
`.tmp/patch-defdirectives.patch`. It should land with, or after,
whatever makes the `let`-nesting order independent of the rendered text -- at
which point it is free and takes two `__init` classes' COUNT to zero.
is right. **The rule this family needs filters cut positions to those strictly
inside a closure's own text**, which is the same "an early cut with a large line
kills every later cut with a smaller one" fact `doc/FRONT.md` prices for
`emit-defrecord`'s `letfn`. Not built.

### Three text discriminators for the seam's 425, all scored and all wrong (2026-09-05)

**The 295 and the 130 were read as one family -- "a continuation duplicated into
both arms" -- and they are not one family and that is not what either of them
is.** The 7941-row dump was re-taken with the candidate predicates computed
*inside* the instrumentation, so the truncated `kept=`/`cut=` columns of the
first dump could not mislead, and all three candidates were scored over every
tier at once.

| candidate clause | 6854 | 488 | 295 | 130 | 121 | 53 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| the kept arm is a `do`-nest whose tail form **is** the cut | 30 | 0 | 0 | **0** | 0 | 0 |
| the kept arm's text ends with the cut, structure ignored | 637 | 2 | 8 | **0** | 0 | 0 |
| both arms end in the same trailing form | 864 | 0 | 16 | **0** | 0 | 13 |
| `reaches(kept arm, continuation)` | 0 | 0 | 0 | **130** | 0 | 0 |

**Not one of the three reaches a single row of the 130**, because the 130's kept
arm does not contain the cut anywhere: the defect there is that the cut went into
the *falling* arm and the kept arm never gets it, which is a `reached` question
and not a suffix one. And each of the three admits between 30 and 864 rows in the
`nilPop = 0` tier, which is the tier the guard rule declines *by evidence* -- 512
of the 864 being `cloiure/core$generate_class`, whose rendering is already right.

**The 295 is not a family either: it is 13 distinct sites in 7 classes, and every
one that was read closely is a correct decline or already priced.** 256 of the
295 rows are one site in `cloiure/core$generate_class`, where the source is
`(if init (do ... (. gen mark end-label)) (if (= pclasses super-pclasses) (do ...)
(throw ...)))` and the emitter's `(if init KEPT CUT)` is exactly that -- the
sibling `if` the structurer made of the source's `else` *is* the cut, and nesting
it back is the whole of the right answer. `cloiure/core$fn__30` is
`print-method String`'s `(if readably (do (.append w \") ...) (.write w s))`, the
source's shape. `cloiure/core$destmap_STAR_$fn__4$fn__1`'s cut is the loop's own
exit value, a map literal. `core$add_annotations` and
`pprint$pprint_ns_reference$fn__1` are 8 rows each of the `DEAD` hoist -- both
arms ending in the identical `(recur ...)` -- measured at 0 gained, 0 lost and
one lost `if-let`, and recorded above.

**So "a wider guard reaches the 425" is false in both directions**: the 295 are
mostly right already and the 130 needed evidence of a completely different kind.
Cost: two instrumented module decompiles and a scoring script. The second
decompile produced the table above, and twenty minutes of machine time retired
three candidate rules that would each have taken a build, a round and a gate to
disprove.

**One measurement note that bit while reading the first dump.** A row in
`cut.log` is a *candidate evaluation*, not a site: `ifCore` runs under `attempt`
and renders the same `if` many times, so 7941 rows are far fewer than 7941 places
in the source -- 130 rows are 2 sites and 295 are 13. Deduplicate by
(class, cut, kept) before reading any count as a population, or one function
reads as a family of hundreds, which is exactly how these came to be described as
tiers rather than as two functions and seven stragglers.

### Hoisting a loop's continuation needs a scope clause, and 98 of 159 sites fail it (2026-09-05)

**`loopValue`'s `hold` mode is the right mechanism and `uses == 1` is not enough
of a guard: the AOT stops at `cloiure/core.clj:259:76` with `Unable to resolve
symbol: ret`.** The continuation being hoisted out of a `loop` can read the
loop's own bindings, and `sigs` is the canonical case:

    (loop [ret [] fdecls fdecl]
      (if fdecls (recur (conj ret ...) (next fdecls)) (seq ret)))

`(seq ret)` **is** the exit arm because it reads `ret`. Hoisted to
`(do (loop [ret [] ...] (if fdecls (recur ...) nil)) (seq ret))` the symbol is
out of scope and the file does not compile. `grep -c 'Caused by'` read **2**,
which is the first number to look at and the only one that saw it -- the emitted
source is complete and looks right at 45 files.

**Scanned over the round's own emitted `.clj`: 159 loops hoisted, 98 whose
continuation mentions a loop binding, 61 legal.** So the clause is mandatory and
even with it the rule fires at 61 sites rather than 159 -- 38% of what
`uses == 1` admits. The scan parses each `(do (loop [...] ...) REST)`, takes the
binding vector's names by walking complete forms, and asks whether `REST`
mentions one as a whole symbol; `.tmp/scopescan2.py` is it, and it costs
seconds against a round.

**What was built and is not landed.** `loopValue` threading a `boolean[] inside`
out of the inner render, set when `uses == 1 && vector != null`, and preferring
`hold` only then. It is `shape ok`, it produces the source's shape at the target
site -- `cloiure/core$generate_class$emit_forwarding_method__1`'s loop form goes
from **2145 characters to 112** and `(.visitCode gen)` and everything after it
land outside the loop -- and it is in `.tmp/patch-holdfirst.patch`. What
it still needs is the scope clause: collect the binding names in `loopValue`
where `vector` is built, and in the `held` branch refuse when the rendered
continuation mentions one.

**The baseline for whoever finishes it**, taken from a finished round at
`fb93e040`: `clears.py` **14627 reference / 14647 round over 2717 classes**, and
`cdelta.py` **68 classes, extra 114, missing 94, net +20**, with
`emit_forwarding_method__1` at **17 clears against 4** and a `cdelta` of −13.
Expect the corrected rule to recover clears in classes it did not target, which
is the confirmation the mechanism predicts and the reason to run `clears.py`
front-wide rather than per class.

### The hold-first probe is exponential in nested loop depth (2026-09-05)

**The scope clause is right and the way it is reached is not: a module decompile
that normally takes eight minutes produced one file in twelve, and `jstack` says
why.** The live stack shows `loopValue` recursing through `attempt` at the held
probe --

    CloiureBody.loopValue(CloiureBody.java:1693)
    CloiureBody.lambda$loopValue$0(CloiureBody.java:1551)
    CloiureBody.attempt(CloiureBody.java:891)
    CloiureBody.loopValue(CloiureBody.java:1551)
    CloiureBody.seq(CloiureBody.java:1012)
    CloiureBody.value(CloiureBody.java:956)
    CloiureBody.loopValue(CloiureBody.java:1671)

-- with the pattern repeating. The wrapper renders each loop up to **three**
times: unheld to learn `uses`, held as a probe, and unheld again when the probe
fails, because the probe restored the interpreter state the first render had
built. A loop nested inside another multiplies, so the cost is **3^depth**, and
`cloiure/core.clj` nests loops three and four deep.

**It is not a hang and a repro is one thread dump.** `jstack <pid> | grep -c
CloiureBody.loopValue` on a decompile that has stopped writing is the whole
diagnosis, and it costs nothing next to waiting for a round that will never
finish. Reach for it whenever a decompile stops producing files rather than
assuming machine load -- this one ran at load 20 and still crawled.

**Three shapes that would fix it, none built.** Try `hold` *first* so the state
is clean and only the failing case needs a second render, which is 2^depth and
merely less bad. Bound the probe to the outermost loop, which makes it linear and
gives up the nested sites. Or -- the one worth designing -- decide the scope
clause from the *unheld* render's own output instead of probing, since with
`uses == 1` the continuation text is already inside `form`; that keeps the single
render the wrapper had before.

**So the rule as committed at `be13fef2` must not be merged**, and the reason is
cost rather than correctness: `shape ok`, the clause is the right one, and no
round has run because no round can.
## Peeling the continuation out of a `let` is a text rewrite and it does not pay (2026-09-05)

**`ATTR`'s `RANGE` 16 is 10 classes whose `let` we close too late, and closing it
by rewriting `oneExprent`'s `out` string costs more than it gains on both gates
tried.** The rewrite itself is three lines: when `out` is `(do X Y)` and the
bound name does not occur in `Y`, emit `(do (let [n init] X) Y)`, repeating
while it holds. It produces exactly the source's shape --
`core$print_tagged_object` comes back as `(do (let [c (class o)] (if (.isArray
c) ...)) (do (.write ...) ...))` against the reference's `c@36+58` -- and the
instructions are identical either way, which is why the family is `ATTR` at all.

Two gates, both measured with the java half pinned by `test/cljhalf.sh`:

| gate | closed | opened | net |
| --- | ---: | ---: | ---: |
| the local's LVT `end` is below the method's maximum `end` | 18 | 21 | **+3** |
| and its scope is strictly inside every scope live at its start | 6 | 12 | **+6** |

The second gate is the more principled one -- a binding of the same source
`let` shares its siblings' `end`, so requiring `lv.end < u.end` for every `u`
live at `lv.start` refuses to split a source `let` -- and it is **worse**,
because it also refuses the cases the first gate got right.

**What opens is not what the rule reasons about.** `cloiure/core/server$stop_servers$fn__1`
loses its `doseq`: the peel turns `(let [name (.nth chunk_1 i_1)] (do (future-call
...) (recur ...)))` into `(do (let [name (.nth ...)] (future-call ...)) (recur
...))`, and `CloiureSugar`'s `doseq` matcher requires the `.nth` binding to be a
**single-binding `let` wrapping the body** -- the refusal `doc/FRONT.md` already
records as "4 whose `.nth` binding is not a single-binding `let`". Six of the
twelve are `iter__N__1$fn__1$fn__1`, the chunked `for` bodies, for the same
reason. `core$throw_if` loses a five-binding source `let`, split into
`[message exception]` outside and `[raw_trace boring? trace]` inside a `do`,
because `exception`'s scope really does end before the method does.

**The lesson is `doc/DEAD-ENDS.md`'s own, one entry up.** A rule that rewrites
`rest.get()`'s result has to be written against the shapes every *later* pass
expects, not only against the shapes the continuation can take -- and the later
passes here are the resugarers, which match on `(let [x ...] BODY)` exactly.
A correct rule has to split the continuation while it is still a list of
statements, where the bytecode offsets that would decide the split point are
still attached; `oneExprent` receives it already printed.

## `merged` cannot be flipped to merge on positive evidence (2026-09-05)

**`CloiureSugar.merged` flattens every adjacent pair of `let`s that `SPLITS`
does not name, which makes it a function of what our emitter put next to what;
requiring `MERGES` to name the pair instead is `differing=538 -> 552`, 0 closed
and 14 opened.** The reasoning for the flip is sound on its face --
`LetExpr.doEmit` gives every binding of one `let` the same `end`, and
`recordSplits` records exactly those adjacent equal-`end` pairs -- so `MERGES`
ought to be complete for `let`s.

It is complete for the `let`s the *source* wrote and empty for the ones **we**
write. `CloiureSugar` invents bindings while resugaring: destructuring's
`vec__`, `seq__` and `first__` chains, `and`/`or`'s `and__1__auto__`, `if-let`'s
`temp__`. Those have to merge into their neighbours and no `LocalVariableTable`
pair names them, so positive evidence refuses them. The 14 are
`pprint$boolean_conditional`, `check_arg_conditional`, `choice_conditional`,
`execute_format`, `float_parts`, `format_ascii`, `general_float`, `round_str`,
`core$future_call`, `core$underive`, `core$generate_proxy$fn__2` and its
`$fn__1`, `data$diff_associative_key` and `java/process$io_task`.

**So the keys are already structural and the adjacency is not.** `SPLITS` and
`MERGES` are name pairs read out of the reference's own table and `Form.mark` is
the reader-macro prefix; neither is a function of rendered text or its length.
What is a function of our output is *which two `let`s end up adjacent*, and a
change elsewhere that removes an intervening form makes a pair adjacent that
`SPLITS` was never asked about. That is the exposure a fidelity fix upstream
hits, and it cannot be closed from this end.


## Modelling columns in the placement pipeline, priced and declined (2026-09-05)

**It is the only route to the 284 that `repl__init` has left, and it is three
new capabilities for 1.1% of the front.** `CloiureWriter.Lines` holds a
`TextBuffer` and an `int line`; `nl()` increments it and `to(target)` only ever
moves *forward*, by appending newlines. A column field is about ten lines and is
useless on its own, for two reasons that are not about `Lines` at all.

`CloiureBody.placements()` records a line per emitted **statement text**, so a
constant nested inside a `def`'s value has no entry: there is nothing to place
even if `Lines` could place it. And nothing in the pipeline breaks a rendered
constant's text at interior points -- the cut machinery cuts between statements
and between arities, not inside a map literal. To put `(monitor-exit x)` at line
43 column 27 the emitted `def` would have to span lines 19 to 66 with the
original's interior layout, which is reproducing a data table's *formatting*
rather than its line count, and no rule here does that for anything.

So: a per-sub-form placement map for constants, a column-aware `Lines`, and a
cut mechanism inside a rendered constant -- against `quotedList`, which is forty
lines and worth `-473`. The numbers are in `doc/RULES.md`, "A constant list in a
data position is a quote". Revisit only if the placement pipeline grows column
awareness for some other reason.

## Four ways to reach the loop-continuation hoist, and what each cost (2026-09-05)

The rule is in `doc/RULES.md`, "A loop whose value the reference discards puts
its continuation after the `(loop [`". Every clause in it replaced something
that looked sufficient and was not, and three of the four failures are invisible
to `differing=`.

**A `return` inside the loop is not the discriminator, and it fires on nothing.**
The obvious reading of `distinct?` -- `(loop [s s ...] (if xs (if (contains? s x)
false (recur ...)) true))` -- is that `false` is an early return out of the loop,
so walking `d`'s subtree for an `ExitExprent` with `Type.RETURN` and a non-null
value should find it. Instrumented at the decision point it prints `ret=false`:
there is no such exprent under `d`, and the guard fired at **0** sites on the
whole module. `false` reaches the text through the arm rendering, not through a
return statement. The tail walk over the rendered form is what separates it.

**Hoisting on `uses == 1` alone silently breaks `case`, and only the class-name
census sees it.** Without the tail clause, `cloiure/core$distinct_QMARK_` came
back as `(do (loop ... (if (contains? s x) false (recur ...)) nil) true)`, which
returns `true` for a duplicate. `maybe-min-hash` filters its `[shift mask]`
candidates with `(apply distinct? (map #(shift-mask s m %) hashes))`, so it
accepted the first mask, `case*`'s table came out wrong, and every `deftype`'s
`getLookupThunk` lost entries -- **9 `cloiure/reflect/{Constructor,Field,Method}$reify__N`
classes were never generated**. The AOT ran to the end with `Caused by` 0, the
census read 0, the emitted source was complete at 45 files, and `differing=`
*fell*, because the vanished classes left the comparison. The only measure that
moved was reference-only class names, 17 -> 26.

**Embedding a marker in the rendered text costs 14 classes in the
`LineNumberTable` and nothing else.** The first working form wrapped the
continuation in a pair of control characters so `hoisted` could find it, and
stripped them before returning. It is correct and it perturbs the placement
machinery, which reads the rendered text: 14 classes whose instructions were
identical to the reference newly differed, all in the line table, at sites where
the hoist was *refused* and the text was therefore supposed to be unchanged.
Recording the continuation string in a `String[1]` from the exit lambda and
locating it with `lastIndexOf` is free and exact. **Do not put anything in the
emitted text that is meant to be invisible.**

**Hoisting without `discards(d)` is 16 classes and 2 to 6 instructions each.**
`(loop ... X)` and `(do (loop ... nil) X)` have the same value and do not compile
to the same code: the second materialises the loop's `nil` and pops it. So the
sites where the source really wrote the continuation as the loop's else arm
regress -- `for`'s chunked expansion is `(if (loop [i 0] (... (recur ...)) true)
...)`, `cloiure.string/replace-by` writes `(do (.appendTail m buffer)
(.toString buffer))` as the else arm, and `cloiure.java.io`'s `do-copy` for
`[Reader OutputStream]` writes `(.flush out)` there. With the atom clause but
without `discards` the count is 2 classes, `+4` and `+6`; with `discards` it is
0, and the reference's own `aconst_null; pop` is what says which shape it was.

**And the single render is what made the rule measurable at all.** The prototype
decided the clause by rendering the loop a second time under `hold` and a third
time unheld when the probe failed, which is `3^depth` on a file that nests loops
four deep; the validation decompile produced one file in twelve minutes.
Deciding from the unheld render's own output is one render and the module
decompiles in its usual time. `jstack <pid> | grep -c CloiureBody.loopValue` on
a decompile that has stopped writing is the diagnosis.

### A gate run that measured an unmodified tree (2026-09-05)

**Two hours of gate, four sweeps and a commit, all of master's own numbers.** A
`python3 - <<'PYEOF'` heredoc that re-applied a one-condition edit to
`CloiureBody.java` did not take -- the working tree had been reverted and
re-merged between the first application and the second, and the re-application
ran in a step whose output was read for its `shape.sh` line only. The very next
command in that step was `git diff --stat` and it **printed nothing**, which is
the whole signal, and it was read past because the line above it said `shape
ok`. Everything after measured master: `class=2720 differing=523` is master's
number, the "1 firing at `core.clj:4510`" is master's own emission, and the
commit that recorded a landed rule recorded a rule that is not in the tree. It
was reverted.

**The check that would have caught it is one line and it is already in
`CLAUDE.md`**: know which build is installed before reading any log. The
specific form for a source edit is that **an empty `git diff --stat` after an
edit is a failed edit**, not a clean tree, and a `grep -c` of the new condition
in the file costs nothing:

```sh
grep -c 'exactOf(f)' src/.../CloiureBody.java   # 1, not 0, before building
```

**The measurement it invalidated has a real predecessor.** The same rule
measured against `aa861dc2` -- a build whose decompiler genuinely contained it,
confirmed by 51 firings in the emitted tree where master had one -- was
`class=2720 differing=525 -> 519`, **7 gained and 1 lost**. That reading stands;
the entry in `doc/OPEN-THREADS.md` keeps it and the open question about
`cloiure/repl/deps__init`. Whether the loop hoist has since closed those seven
by another route is **unmeasured**, and the way to find out is to apply the
condition, confirm it is in the file, and run one `cljhalf.sh` against master.
## Collapsing every `__auto__N` suffix, and the merge guard that made it worse (2026-09-05)

**Stripping the compiler's `__auto__N` suffix wherever the same-stem scopes are
disjoint is `531 -> 524`: 9 gained and 2 lost, and both losses are wrong
output.** `cloiure/pprint$dollar_float` has `and__1__auto__1@21[531,554)` and
`and__1__auto__2@21[707,733)` -- disjoint by the table and both hoisted out of
the same `(str …)` argument list by the emitter, so with one name they land in
**one binding vector**: `(let [and__1__auto__ (:colon params) and__1__auto__
(not (:colon params))] (print (str (if (if and__1__auto__ add_sign
and__1__auto__) …) (if (if and__1__auto__ add_sign and__1__auto__) …))))`. Both
tests read the second binding, where the source writes `(and (:colon params)
add-sign)` and `(and (not (:colon params)) add-sign)`. `cloiure/pprint$fn__6` is
the same with `temp__2__auto__`. Disjoint recorded scopes are **not** sufficient:
the emitter's own hoisting can put a use of the outer binding inside the inner's
textual scope.

**Refusing the merge instead is worse, `531 -> 530`, 8 newly differing.** A
`repeats(binds)` guard in `CloiureSugar.merged` and `joined` -- decline a merge
whose concatenated binding vector repeats a name -- keeps `dollar_float`'s two
`and` bindings in nested `let`s, which is still wrong (the inner still shadows)
and additionally costs `cloiure/core$sigs$asig__1`,
`core$generate_proxy$fn__2`, `core$proxy$fn__2`, `pprint$general_float` and
`pprint$write_token_string`, none of which carry an `__auto__N` name at all.
Two bindings of one name in one merged vector is a shape the *source* already
writes, and the merge was right at every one of those five sites.

**The slot is not the discriminator either.** The two regressions have their
same-stem locals in one slot (`and__1__auto__` both at 21, `temp__2__auto__`
both at 2) and `pprint_ns_reference$fn__1`'s four `cf__2__auto__` are at 2, 3,
7 and 4 -- but `pprint_let$fn__1`'s two are **both at slot 2** and both of its
inner classes close under the collapse, so a same-slot refusal loses 2 of the 9.

What works is in `doc/RULES.md`: collapse only a stem that some class of the
unit carries as an instance field, which is the only population the spelling can
reach a class file through, and there are four of them in the module.

### The `EMPTY` field read costs ten of `cljround.sh` (2026-09-05)

**5 gained and 1 lost on the clj half, and `cljround.sh` 114 byte identical to
104. Reverted.** The rule is one condition -- `&& !this.exactOf(f)` on
`CloiureBody`'s `cloiure/lang/*.EMPTY` arm -- and its evidence is exact:
`EmptyExpr.emit` and `StaticFieldExpr.emit` emit the same one `getstatic
PersistentArrayMap.EMPTY` and only the second calls `visitLineNumber`, so a
`LineNumberTable` entry at the field's own pc says the source wrote the field
read. It fires 51 times against master's 1, which is what confirmed the build
contained it, and every firing is right: they are the `{:keys [...]}`
destructuring expansions, whose template at `core.clj:4510` writes
`cloiure.lang.PersistentArrayMap/EMPTY`.

**The cost is not in the judgement, it is in the length.** `{}` is two
characters and `cloiure.lang.PersistentArrayMap/EMPTY` is thirty-eight, and the
emitter writes a whole top-level form on one line. Every sub-form after a firing
on that line moves right, and Clojure's reader attaches `:line` **and
`:column`** metadata to a quoted collection, so constants that were shared stop
being shared and an extra `IObj.withMeta` block appears in the `__init`.
`cloiure/repl/deps__init` is the visible one: `repl/deps$sync_deps` becomes
byte-identical and its `__init` grows 28 instructions building `{:line 85
:column 196}`. That is the **META** family `test/classify/mass.py` already names
-- "a list constant our text writes carries reader line/column" -- and it is
where `cljround.sh` lost ten.

**The coordinating hypothesis was wrong and is worth recording as such.** The
loss was expected to be a `{}` inside the `(defn sync-deps ...)` **metadata
map**, where the literal is genuine and the rule would be inverting a correct
emission; the guard would then have been "not inside an `__init` load method".
Read directly, all four firings in `deps.clj` are the destructuring expansion in
fn bodies -- the line-85 one included, at `map__1 p__1 map__1 (if (seq? map__1)
...)` -- so there is no such guard to write and the metadata map is not
involved.

**What would make it landable is the line width, not a discriminator.** Any rule
that lengthens emitted text pays this tax while `preferred-line-length` is
`Integer.MAX_VALUE` and a form is one line; the same rule under an emitter that
broke lines would be free. Two of the seven the earlier reading gained --
`core$throw_if` and `string$replace_first_by` -- had meanwhile been closed by
the peel's `shorterInTail`, which is why 7 became 5.
## The constructed head inheriting a placement: 5 gained, 4 lost, three widths (2026-09-05)

**The mechanism is right and the rule is not landable at net -1.** A fold that
replaces a form's head leaves the new head with no `places` entry -- `rekey`
moves a key only when the *whole span's* pre-sugar text was itself a key -- so
the cut for that line falls to whichever expansion piece kept one, always later
in the text and always inside the form. Giving the constructed head the line of
the **earliest placed piece inside its own span** is 20 lines: a `folded` flag
set in `carry` (the single choke point all seven fold sites go through), an
`earliest` walk over the form's subtree, and an `else` arm in `rekey` that
`put`s the head's printed text at that line when `places` has none for it.

**It works, and `pprint$end_block$fn__1` shows it exactly.** The original's line
466 is `(when-let [cb (getf :logical-block-callback)] (cb :end)))`; master
emitted `(when-let [cb ` at the end of 465 and opened 466 with
`(:logical-block-callback …)`, and with the rule `(when-let` opens 466. Five
classes close -- `pprint$end_block$fn__1`, `pprint$fn__9`,
`pprint$start_block$fn__1`, `core$cloiure_version` and `java/shell$sh`, three of
them members of the 32.

**Four break: `zip$prev`, `zip$remove`, `core$pmap$step__1$fn__1` and
`core/protocols$fn__18`.** On `zip$prev` the newline moves from *before*
`(if-let [child …` to *after* the `(if-let `, so line 252 -- which the original
opens with that form and which master got right -- comes back split. `class=2720
differing=514 -> 513`.

**Three widths give the identical 5 and 4, which is what says the losses are not
a width question.** The unrestricted form; restricted to folds where the head
*token* changes, which excludes `destructure`'s `let` -> `let`; and additionally
carrying the consumed piece's `exact` flag onto the head so the new cut is
`hard` and survives the monotone floor. Same five, same four, `differing=513`
every time.

**The most likely mechanism is an order sensitivity in `cuts()` that nothing
else has needed to know about, and it is unconfirmed.** `hits()` iterates
`places.entrySet()` of a `HashMap`, and `cuts()` updates `raw`, `firm` and
`nail` only under `was == null || line < was` -- so when a second key lands at
the same position with the **same** line, it is skipped entirely and `hard` and
`fixed` keep whatever the first key set. Which key is first is `HashMap`
iteration order, and adding any key perturbs it. That would explain losses in
classes the rule never meant to touch and why no narrowing separates them;
confirming it needs another instrumented dump keyed on `(position, line)` pairs
rather than on keys, which was not run.

**What it would take to land.** Either a discriminator for which placed piece
carries the head's own line -- the earliest is right five times and wrong four,
and neither the fold's identity nor the piece's exactness separates them -- or
first making `cuts()` order-independent at tied lines, after which the rule can
be re-measured on evidence rather than on iteration order. The second is the
better order of work, because it is a property the placement machinery should
have anyway.

**And it does not reach the 12 absent-key rows.** Those are keys on nodes a fold
*dissolves*; this rule adds a key for the node a fold *constructs*, which is a
different node. The five it closed are all `MIXED`/`cut fired at that line`
members, none of them absent-key, so that family stays priced shut.
## `cuts()` is already order-independent, and the tie hypothesis is retracted (2026-09-05)

**The previous entry's "most likely mechanism" is false and this measures it.**
It said that `hits()` iterating `places.entrySet()` of a `HashMap`, with
`cuts()` updating `raw`, `firm` and `nail` only under `was == null || line <
was`, leaves `hard` and `fixed` decided by iteration order whenever two keys tie
on line at one position -- and that adding any key perturbs it. The first half is
a correct reading of the code. The second does not happen.

One `getenv`-gated dump of every `raw` update over a whole-module decompile,
**18168 records, the tree `diff -rq`-identical to the round's**:

| | |
| --- | ---: |
| positions reached by at least one placement key | 17587 |
| positions reached by two or more | 322 |
| of those, two or more tying on the winning line | **34** |
| of those, tied keys disagreeing on `exact`/`nailed` | **0** |

**Every part of `cuts()` is a function of its inputs.** `raw` keeps the minimum
line per position; `firm` and `nail` are written by whichever record wins `raw`,
which is a minimum-line record, and in all 34 positions where two or more tie on
that minimum the tied keys agree on `(solid && exact, solid && nailed)`, so the
flags are the same whichever wins the race. `ends` merges with `max` and `lit`
with `min`, both order-free, and `found` is emitted into a list that is then
sorted by position, whose values are map keys and therefore unique. So there is
no determinism to fix and the owner-sort precedent does not apply here.

**Which means the sugar-head rule's four losses are substance, not order.**
`zip$prev`, `zip$remove`, `core$pmap$step__1$fn__1` and `core/protocols$fn__18`
get a genuinely wrong line from "the earliest placed piece inside the fold's
span", and the thread wants a discriminator for *which* placed piece carries the
constructed head's own line -- the earliest is right five times and wrong four,
and neither the fold's identity, the head token changing, nor the piece's
`exact` flag separates them. That is the open question; a determinism fix is not.

## The sink gate must read the continuation and not the block (2026-09-05)

**Widening the `let`-sink gate from the continuation to the whole exprent list
cost 30 classes: `class=2720 differing=512 -> 542`.** The rule in `doc/RULES.md`,
"A `let` sinks into the argument the earlier evaluation is outside of", fires when
some exprent of `es[j+1..]` -- the continuation -- has a bytecode offset lower
than the assignment's, which says the argument the let sits in was already being
evaluated. Only 3 sites in the module satisfy that, and the `ORDER` census says
15 more classes want the same sink with the earlier evaluation sitting in
`es[0..j-1]` instead: `cloiure/pprint$tuple_map`'s `getstatic
PersistentArrayMap.EMPTY` is at pc 0 against the assignment's 3, and reaches
`oneExprent` as `es[0]`, inlined into `env` and appearing in `out` only as text.

**The widening admitted exactly those, plus everything shaped like them, and the
guard that was supposed to separate them does not.** The test added was: an
earlier `AssignmentExprent` whose variable is in `this.env` and whose text
`out.contains(...)`. It is true of a genuinely preceding statement's temp as
readily as of a hoisted argument's, because `oneExprent` inlines both, and a
preceding statement's value belongs *outside* the let -- `(do s (let [n i] out))`
is right there and the sink turns it into `(do s (f (let [n i] ...)))`.

**What separates them is not in `env`.** It is whether the earlier exprent's text
lands inside the sub-form the let would sink into, and that is a question about
the position of a substring in `out`, not about the presence of one. A rule here
wants `envForms` carried alongside the text with its offsets, so the descent can
stop at the first sub-form whose own earliest offset is below the assignment's.
Nobody has built that; the narrow gate is what is committed.

## The `let` sink's gate cannot be widened past the target's own shape (2026-09-05)

**Scored over every class it touches, the natural widening is 5 right against 21
byte-identical, and a class that is byte-identical today is a loss by
construction the moment the rule fires in it.** That is the whole argument and it
needs no round to make: our emitted source already compiles to the reference
bytes there, the sink changes the evaluation order, so the class stops matching.
Two rounds were spent confirming it anyway; the useful half is the table.

The gate under test was: some exprent of `es[0..j-1]` has a bytecode offset below
the assignment's, its inlined text occurs in `out`, and it occurs *before* the
sink target starts. Sound as an argument-order statement, and it is what
`cloiure/pprint$tuple_map` needs. Scored from **one instrumented decompile**
printing the decision at every `let` site -- 5333 sites, `sort -u` from 59434
lines -- it selects:

| gate | sites | classes | of them byte-identical today | `ORDER` targets |
| --- | ---: | ---: | ---: | ---: |
| earlier exprent exists at all | 105 | 94 | -- | 5 |
| ... and its text is in `out` | 78 | 72 | -- | 5 |
| ... and before the target | 43 | 39 | **21** | 5 |
| ... and the target is `(name ...)` | 7 | 6 | 1 | 3 |
| ... and not inside a syntax quote | 6 | 4 | 0 | 3 |

**The 21 are why `env` cannot be the discriminator.** They are
`core$condp`, `core$defrecord`, `core$emit_impl`, `core$io_BANG_`,
`core$emit_deftype_STAR_`, `core$generate_class$fn__1` and `$fn__2`,
`reflect$access_flag`, `instant$parse_timestamp` and eleven more, and what they
have in common is only that *something* was evaluated before the let -- an
enclosing binding, a destructuring temp, a map key. `env` holds all of those
exactly as it holds a hoisted argument.

**The shape of the target is what separates them, and it is a narrow instrument.**
Requiring the target to be `(name ...)` -- the `for` expansion's own signature --
takes 39 classes to 6, and excluding a descent through `seq`/`concat`/`list`
takes the one remaining byte-identical class out. It closes 6 and it does not
generalise: `core$build_positional_factory` and
`core$iteration$reify__1$next__1` want the same sink and their targets are
`(list docstring)` and an `(if ...)`, so neither is a call of its own name.

**And 2 of the 16 never reach `oneExprent`'s `let` branch at all.**
`core$send_via` and `core$load_all$fn__1` have **zero** let sites in the dump:
their hoisted material is a void statement -- `push-thread-bindings` from a
`binding` -- and it is rendered by the `(do s after)` branch, which does the
mirror of this and has no gate. `cloiure/test/junit$message_el` is the same
branch with the sign reversed, sinking `(indent)` into `start-element`'s third
argument where the reference keeps it in front. A rule there is a different
piece of work and the evidence for it is the same bytecode offsets.
## The constructed head: reopened and landed at 4 gained, 0 lost (2026-09-05)

**"The mechanism is right and the rule is not landable at net -1" was right
about the mechanism and wrong about the verdict.** Two conditions the three
widths above did not try take it to `differing=504 -> 500`, 4 gained and 0
lost, and `doc/RULES.md` has both: do not descend into a nested fold when
looking for the earliest consumed piece, and let a key placed at more than one
line set the head's line but never veto it.

The entry above is still the right record of what the three widths cost. What
it got wrong is the diagnosis: it said "neither the fold's identity, the head
token changing, nor the piece's `exact` flag separates them", and concluded the
thread wanted a discriminator for *which* piece. It wanted neither -- the
earliest piece is the right one every time. What was wrong was the **set** the
earliest was taken over. Three of the four losses were reading a piece that
belongs to a fold nested inside, and the fourth was vetoed by a key whose
recorded line is a minimum over several placements rather than a line.

**`exact` was the tempting lever and it is the wrong one.** Restricting the
candidates to `exact` pieces measures 3 gained and 1 lost -- it drops
`cloiure/pprint$fn__9` and `cloiure/core$cloiure_version`, whose right lines are
carried by pieces that are not exact, and it breaks `cloiure/test$test_ns`,
whose only exact piece is `((var-get v))` on the line *below* the `if-let` head.

## `armRest` is four sites, and there is no shared continuation anywhere to render once (2026-09-05)

**`armRest` decides at four sites in the whole `alliin.cloiure` decompile, and
three of the four classes are already byte-identical.** A `getenv`-gated print at
both `armRest` calls in `ifCore`, dumped over a module decompile, is 14 lines;
keyed on `is.getFirst().getStartEndRange().start` they are four sites --
`cloiure/core$cond` @38, `cloiure/pprint$base_str` @80 (8 of the 14, from
`attempt` retries), `cloiure/core/server$resolve_fn` @86 and
`cloiure/pprint$indent$fn__1` @248. `clsdelta.py` over a `cljone.sh` build gives
`delta 0` for `pprint$base_str`, `pprint$indent$fn__1` and
`core/server$resolve_fn`. So the whole seam is worth at most one class.

**Every one of the 14 rows is the same shape, and it is not a shared one.**
`t=1 e=0 tf=0 ef=1`: the then arm is empty, takes the continuation through
`fallInto` and stops falling; the else arm is `nil` and falls. There is no site
where both arms fold, so `armRest` never has two renderings of one continuation
to collapse into one. The question "can `armRest` render a shared continuation
once, after the `if`" has no instance to answer it on.

**The output side says the same thing independently.** Of the 1712 `(if ` forms
in the emitted `.clj`, 1644 parse as three-argument, and **10** have arms with a
common trailing sub-form -- all 10 `(recur …)`, which is the `splitRecur` hoist
already in `ifCore`. The emitter does not duplicate a continuation anywhere in
the module. What it does is *fold* the one continuation into the one arm that
reaches it, and moving that out of the `if` is legal only when the other arm
never completes, which is the guard cut and the `reaches(kept, fallTo)` cut at
151 of 7941.

**The fourth class differs for an unrelated reason and it is a real target.**
`core$cond` is `delta 15 plus 15 minus 0` and the 15 are one duplicated
`(next clauses)` test and one duplicated
`(throw (IllegalArgumentException. "cond requires an even number of forms"))`.
The reference tests once, at pc 34, **inside** an `anewarray`/`aastore` chain --
the source writes the `if` in argument position, `(list 'if (first clauses) (if
(next clauses) (second clauses) (throw …)) (cons …))` -- and the throw at pc 67
leaves a partially built array on the stack. That is an expression-position
`if`, not a continuation; it is carried in `doc/OPEN-THREADS.md`.

## The `(if ` wall of `peeled` is 339 sites, and its legal residue is one class already at 0 (2026-09-05)

**14933 refusals are 339 distinct class/method sites.** The same print at
`peeled`'s `tail == null` return names the class, the method and the head token
of the text the walk stopped on; `attempt` re-renders each body about 44 times,
so the row counts are 44 times the site counts. `(if ` is 14933 rows over 339
sites, `(let ` 20868 over 171, `(recur ` 2970 over 74, `(loop [` 889 over 23.
`(if ` is still the widest by sites, and it is the one that cannot move.

**Partitioned by whether a hoist out of the `if` would be legal at all:**

| | rows |
| --- | ---: |
| neither arm never-completes -- illegal on both sides | 13154 |
| both arms never-complete -- nothing runs after the `if` to peel | 1257 |
| exactly one arm never-completes | 522 |
| any arm with a peelable `(do …)` suffix at all | 904 |
| **peelable arm whose sibling never completes -- the one legal shape** | **16** |

The 16 are one site, `append_zero` in `cloiure/pprint$exponential_float`, and
`cljone.sh` prices that class at **delta 0**: it is byte-identical with the peel
refused. The legal residue of the `(if ` wall is worth zero classes.

**The never-completes predicate is a lower bound and the conclusion does not
depend on it.** It recognises a leading `(throw `/`(recur ` and follows the tail
of `(do …)`, `(let …)` and `(loop …)`; it does not see an `if` both of whose
arms throw, or a call that never returns. It found 1779 rows with at least one
such arm and only 16 of those had a peelable sibling, so a wider predicate would
have to find a shape the narrow one missed *and* find it where a peel is
available.

**And the ceiling is small even if a shape were found.** What `peeled` decides
is where a binding's textual scope ends -- `(do (let [x E] HEAD) TAIL)` against
`(let [x E] HEAD TAIL)` -- which reaches the class file as
`LocalVariableTable` ranges and `LineNumberTable` entries, the smallest of the
four tiers in `doc/FRONT.md`, and pays the `:column` tax on the way for being
two forms where there was one.
### The `(def ...)` arm re-run at 504, and it lands in the same place -- until the losses are refused by name (2026-09-05)

**Superseded the same day.** The wall below is real and it is one identifiable
shape rather than a tuning failure; refusing that shape by a predicate rather
than missing it by a bound takes the branch to `500 -> 496`, 4 gains and 0
losses. `doc/RULES.md`, "A plain `def`'s value gets the cut machinery, and
refuses a non-rising cut list", has the rule. What follows is what the three
bounds cost before the predicate was found, and it is still the reason a bound
alone is not the answer.


**Re-derived independently and reverted again: 504 -> 636 -> 574 -> 518, never
below.** The section above priced this on 2026-09-04 at `560 -> 571` gated and
`560 -> 687` ungated. Re-run from a partition of the *own-line* front rather
than of the line tables -- 55 of the 107 classes whose own `LineNumberTable`
entry is wrong sit inside a plain `(def name value)` -- it reaches the same
wall, which is worth recording because the two routes to it are independent.

The snapshot half was taken differently and it makes no difference to the
verdict. Rather than `replace(out, def)` re-keying the `Top` after `record`
returns, `CloiureNs.Def` carries its own `places` and `exact`, filled in
`record`'s `bindRoot` arm at the moment `body.render` finishes, and the `def`
branch cuts with those. That removes the empty-map problem outright -- 730 of
the 773 `def` tops carry `places=0` without it -- and needs no gate on
`top.line`.

| bound on the cuts | `differing=` |
| --- | ---: |
| master | **504** |
| `formEnd(unit, at)` | 636 |
| the immediate next top's line | 574 |
| a forward scan for the next top with a positive line | **518** |

The forward scan is the one improvement over the earlier attempt and it is worth
keeping in mind: `topLine` returns -1 for the top after
`cl_format.clj`'s `old-roman-table`, so the immediate `next` falls back to
`formEnd` and admits a cut at **1327** -- `directive-table`'s line, 895 below --
which pads the roman table's contents down to 1327 and squeezes out every form
between. Scanning forward for the next top with a positive line kills that one.

**What is left at 518 is the directive family and nothing else**: 5 gains -- 2
`java/basis/impl`, 2 `instant`, 1 `pprint` -- against **19 losses, every one in
`cloiure/pprint`**, the same outer directive closures the closure-interior filter
lost 19 of a day earlier. `shape.sh` clean on all three files, AOT clean, the
Java pair at 0 throughout.

## The `if` in argument position looked like a tier and is 10 sites (2026-09-05)

**Counting it first was the whole of the work, and the count says do not build
the rule.** `test/classify/ifarg.py` reads the operand-stack depth at every
branch target out of the `StackMapTable`; the clj half's reference carries
**1072 argument-position `if` sites in 387 of 2734 classes** and the round
already reproduces 1062 of them. Ten are lost across nine classes and five
gained across five, all ten of the touched classes already differ, and their
combined instruction mass is **341 of 24273, 1.4%**.

**The gate is 503 against 10.** 207 of the 387 site-carrying classes are
byte-identical and carry 503 of the 1072 sites, so a render-time rule that moves
where an argument-position `if` is emitted is scored against those first. Three
of the nine lost sites belong to families already named -- two RECURDUP classes
and the one remaining placeholder -- leaving the argument-position `if` as the
whole delta of exactly one class, `cloiure/core$cond`, plus the pool ordering of
`cloiure/reflect/AsmReflector$fn__6`. And `core$cond` needs *two* rules: its
outer wrapper is a redundant arm-continuation duplication, which is the seam
measured at 0 usable discriminators over 4928 sites, and only after that is
removed does the positional question arise at all.

**The proposal in the thread was to walk the instruction sequence with
`InstructionImpact`. That was unnecessary** -- the compiler writes the depth at
every branch target into the class file already, because the verifier reads it,
so the census is a `javap -p -c -v` parse and 3546 classes take 17 seconds.
Before proposing a simulation, check whether the verifier has already run it.

**What the census surfaced is a different family and it is also small.** The two
largest losses are a sub-expression hoisted out of the collection being built
rather than an `if` rendered as a statement, and pure reordering across the whole
front is **16 classes of 500** -- see `doc/FRONT.md`, "The 500 split by whether
the instructions moved or only their order".

## The hoist cannot be inverted with the offsets `sunk` has (2026-09-05)

**`sunk`'s gate is structurally dead on exactly the shape the hoist family
is.** The rule descends a `(let [x I] out)` into the smallest balanced sub-form
of `out` holding every occurrence of `x`, and it fires when `earlier < mine` --
the minimum first bytecode offset over the *remaining exprents of the same
block* against the binding's own. A binding that is the **last exprent of its
block** therefore sees `earlier = Integer.MAX_VALUE` and can never pass, and
that is precisely a `let` whose body is the call it belongs inside. Over
`cloiure/pprint`, instrumented at the decision point: **973 distinct `sunk`
entries, 215 of them (22.1%) last in their block**, and `earlier < mine` holds
for **6 of the 973**.

**Two candidate widenings were built and measured, and both are inert.**

- **`earlier` falling back to `contAt.get(out)`.** `exprsTail` already records
  the first offset of the following statement against the text it renders, so
  the map is there and the lookup is three lines. It is the wrong number: for
  `cloiure/reflect/AsmReflector$fn__6`'s `flags` binding it returns **288**
  where the offset that decides is **23**, the first byte of the `swap!` whose
  last argument the `let` belongs inside. With the fallback in, `earlier < mine`
  went from 6 of 973 to 6 of 973 and **0 of the 6 were last-in-block**; the
  emitted `cloiure/reflect/java.clj` was unchanged.
- **Allowing the descent through a `do` head.** `UNSUNK` holds `do`, and
  `flags`'s `out` is `(do (swap! …) nil)`, so the descent is refused at step
  one. Relaxing it under `start == 0 && earlier < mine` changed no output,
  because the offset gate refuses anyway. The head census says why the
  relaxation would not have been enough on its own: at the first descent step
  the head is `let` **1847** times, `if` **465** and `do` **176** against 86
  ordinary calls, so **96% of descents are refused at step one** and the reason
  is the nesting this emitter itself produces -- a `let`'s body here is almost
  always another `let`, an `if` or a `do`.

**The enclosing block's own start is available and is not a discriminator.**
Threading it down would make `earlier < mine` true for essentially every binding
in a nested block, which fires the rule everywhere rather than at the 8 classes
it is worth -- and a reordering rule is scored first against the classes that
already match.

**The fact that does decide is the operand-stack depth at the binding's
`astore`**: depth greater than zero means the binding is being made inside an
argument the enclosing call is building, which is the hoist by definition. A
store is not a branch target, so the `StackMapTable` does not carry it -- the
reason `test/classify/ifarg.py` could read the `if` census for free does not
apply here -- and getting it needs the `InstructionImpact` walk over the
instruction sequence, recorded at parse time on the `RootStatement` the way
`IfHelper.recordJumpOffsets` records its two maps. That is the gate the hoist
needs, and nothing short of it separates the 8 from the rest.

**What is *not* the answer, for the next reader.** `hoistedOut`'s LVT evidence
does not invert. It fires on `(f (let [x I] B) r)` -> `(let [x I] (f B r))`
gated on every bound name's entry **ending** exactly at the invocation's
`getBytecodeRange().length()`, which is what "the call is the last thing in the
`let` body" looks like. The mirror -- a binding whose entry *opens* inside the
call's range -- is true of every `let` nested anywhere in an argument, hoisted or
not, so it does not tell a defect from correct output.

## The stack-depth gate is right and its first two shapes were not (2026-09-05)

**The record itself is not the hard part.** `decompiler/code/interpreter/
StackDepths.java` is 84 lines and agrees with the `StackMapTable` at 33575 of
33575 frames -- `CLAUDE.md`, "The operand-stack record". What cost the time was
which number to read off it and what else has to be true before the sink may
fire. Three shapes were built and measured against master's `differing=458` in
this worktree.

- **Depth at `firstOffset(as)`, no other guard: 458 -> 510.** 19 of 45 emitted
  files rewritten, **54 classes lost against 2 gained**. Two causes, both
  systematic. The arm bypassed the `quoted` guard, so a `let` was sunk into a
  syntax quote in a dozen macro bodies of `cloiure/core.clj`. And every
  destructuring chain broke: `(let [[_ path] loc] …)` came back
  `(let [vec__1 loc] (do (nth vec__1 0 nil) (with-meta [node (let [path (nth
  vec__1 1 nil)] …)] …)))`, because `CloiureSugar` rebuilds `[a b]` from a
  contiguous `let` chain and the sink moves a link out of it.
- **The same, with the `quoted` guard restored and destructuring inits refused:
  458 -> 468**, 11 lost against 1 gained. The residue is a second thing the
  depth at `mine` is not: for a `let` whose init is a bare local read the
  assignment's whole bytecode range is the `astore`, so the depth there is 1 for
  the value being stored. `pprint$integral_QMARK_`'s
  `(let [^cloiure.lang.Ratio r x] (= 0 (rem …)))` reads `mine=136 depth=1` with
  nothing enclosing it, and the arm sank the `let` into `(= 0 …)`. The truthy
  test's `dup` reads the same way at a different offset: `pprint$capitalize_
  string`'s `and__1__auto__2` sits one instruction after `dup; ifnull; getstatic
  FALSE; if_acmpeq`, whose duplicated value the fall-through still carries.
- **Depth after the last instruction of the assignment's range, plus a refusal
  of a bare-symbol init: 458 -> 456**, 2 gained and 0 lost. Both false families
  read 0 there. The bare-symbol refusal is the third guard and it is worth 11
  classes on its own: a `let` binding an alias moves no evaluation, so sinking
  it cannot fix an order and can only break a chain -- `or`'s
  `(let [or__1__auto__ root] (if or__1__auto__ or__1__auto__ o))` and
  `when-some`'s `(let [k temp__4__auto__] …)` are both exactly that.

**What the doc above got wrong, and it is the reusable part.** "Nothing short of
[the depth] separates the 8 from the rest" was half of it. The depth is
necessary and it is nowhere near sufficient: over the whole module the raw arm
newly fires at more than a hundred sites and the guarded one at **6, in 5
classes**. A reordering gate wants its false population counted before it is
built, not its true one.

## Two models of the dropped Cloiure binding, and the cost of each (2026-09-05)

**A binding the source wrote and nothing reads is missing from the emitted text,
and the first two explanations of why were both wrong.** The class is
`cloiure/main$legacy_repl`, whose `(let [[inits [sep & args]] …] …)` gives the
reference a `LocalVariableTable` row `8 sep` that our round has no counterpart
for.

**Wrong model 1: `StackVarsProcessor` deletes it.** Its `right instanceof
VarExprent` arm removes an assignment whose left var has no used versions unless
`declaredByStore`, `coveredByLVT` or `slotNeverLoaded` holds, which is exactly
the shape of a dead copy between two named locals. A `getenv`-gated print at that
arm over a whole-module decompile makes **735** decisions and **none of them is
one of these bindings**; of the 58 with any name at all, every one is a catch
parameter or a re-assignment and every one is kept. Cost: one build and one
module decompile.

**`VarDefinitionHelper.mergeVars` is not it either**, and that one was excluded
by reading: it keys on `varproc.getVarOriginalIndex`, so it only ever merges two
variables occupying the **same** slot, and `sep` is slot 8 against `first__2`'s
slot 5. It also already carries a `distinctByLVT` guard.

**Wrong model 2: the store is a copy.** With the deletion sites excluded, the
remaining explanation was that Clojure emits `aload 5; astore 8` and something
folds it, so the rule scanned the instruction sequence for an `astore` whose
following offset is a table `start`. It found **nothing**, twice -- once because
`MethodProcessor.releaseResources()` has already run by render time and
`getInstructionSequence()` returns null (fixed with `expandData`), and once
because **there is no `astore`**: the reference emits `aload 5; aconst_null;
astore 5; pop`, and Clojure pops a binding nothing reads while writing its table
row anyway. Cost: two builds and two module decompiles.

**Reading the reference's own bytecode at the offset the table names would have
answered it in one `javap`, and it was the fourth thing tried rather than the
first.** The table said `sep` starts at 82; four instructions of context around
82 is the whole of the finding.
## A textual rewrite of assembled call text loses its placement key (2026-09-05)

**The operator sink was a net loss of 4 before `repin` was added to it, and
every one of the 5 classes it opened was byte-identical before.** `PLACED` maps
*rendered text* to a line, so `((fn [& args#] …) x)` carries the placement that
puts the call on its own line; rewriting it to `((let [… ] (fn [& args#] …)) x)`
makes that key vanish and the `(fn …)` classes of `pprint_defn`, `pprint_let`
and `pprint_ns` come back at `line 317` for the reference's `line 319`, with
nothing else in the class differing. One `repin(out, neu)` closes it: 1 closed
and 5 opened becomes 2 closed and 0 opened. **Any rule that rewrites assembled
text has to carry the placement across**, and the symptom is a `LineNumberTable`
regression in a *child* class the rule never named.

## Declining `peeled` on a bare `nil` tail is not the one-byte `pprint` nest (2026-09-05)

`pprint$pprint_ns_reference` and four siblings emit `(do (let [… ] BODY) nil)`
where the reference keeps the `aconst_null` inside the `let`, and the shape is
exactly what `CloiureBody.peeled` builds, down to the `(do (let [` prefix. It is
not `peeled`. Adding `!"nil".equals(rest)` to the peel's gate changes **one**
emitted file -- `cloiure/pprint/pprint_base.clj`, and not `dispatch.clj` where
all five live -- and costs a class: `469 -> 470`. The `nil` in the five is the
arm's continuation appended after the `let` was already closed, at the statement
level, so the peel never sees it and never fired. **Reproduce the shape before
attributing it to the pass that also produces that shape.**

## Naming a nested `fn` from its class stem, twice wrong before it was right (2026-09-05)

The rule is in `doc/RULES.md`; these are the two shapes of it that measure badly,
and both are the same mistake -- deciding after the text exists rather than
before.

**Unconditionally, `+7 −73`.** `self[0] = topName(cn) != null ? topName(cn) :
selfName(cn)` in `CloiureBody.newExpr` fires at about sixty sites, not the one
`cloiure/core/reducers$monoid$m__1` predicted, because a nested `fn` usually gets
its stem from the `let` or `letfn` binding it initialises rather than from a name
in the source. **32 of 32 of the new names sit immediately after a binding of the
same name**, which is the discriminator, and writing them anyway lengthens the
text: `454 -> 520`, closing `reducers$monoid`, `$fn__1`,
`core$iteration$reify__1`, `$next__1`, `core$find_protocol_impl$impl__1`,
`core/server$prepl$tapfn__1` and `main$java_loc__GT_source$degen__1` and losing
73 to newline and column shifts, 58 of them in `cloiure/core`.

**Stripping the redundant name at the binding site does not undo the layout.**
`(fn <name> ` is written by `newExpr`, and the newlines inside the body are
placed by `pin` against that text, so removing the name afterwards leaves them
where the longer prefix put them: five files still differ with only five names
added and two removed, and `cloiure/pprint/print_table.clj` moves a whole form
onto the previous line with no name in it at all. **It also breaks the AOT.** A
`let` binding is not recursive in Clojure -- `(let [cat (fn [xys zs] …)] …)`
names the *class* `cat` and leaves the *symbol* out of scope inside the fn -- so
the name is load-bearing wherever the body self-references, and stripping it left
`cloiure/core$concat$cat__1$fn__1` calling `#'cloiure.core/cat` unbound. A
token-level test that keeps the name when it occurs again in the body fixes the
crash and not the layout.

The working shape is the binding name pushed **down** into `newExpr` before the
body is rendered, on a one-shot field that `newExpr` reads and clears on entry.

## Comparing a munged stem against a demunged binding name (2026-09-05)

The guard above declines the name when the stem is the binding's. Compared
munged -- `boring_QMARK_` against `boring?` -- it misses every predicate and
every `-`-containing name, and the miss is not a wash. A named `fn` cannot be
written `#()`, so `boring? #(not= (.getMethodName %) "doInvoke")` came back
`boring? (fn boring? [p1__31#] …)`, and **an explicit `p1__31#` where the reader
would have minted one shifts the auto-gensym numbering for the rest of the
compilation unit**: 58 classes of `cloiure/core` newly differing, every one of
them a `p1__79_SHARP_` that became `p1__78_SHARP_` in its
`LocalVariableTable` and pool, with `javap -p -c -constants` identical. Only
`javap -v` or `cmp` sees it.

## Grouping a `case`'s shared tests into one clause is wrong for the class file (2026-09-06)

**`main$ex_triage`'s source has `(:compile-syntax-check :compilation
:macro-syntax-check :macroexpansion)` as one clause and the emission writes four,
and the four are right.** `case` maps every test in a grouped clause to the same
*unexpanded* body form and `case*` analyses that form once per test, so the
`cond->` inside it macroexpands four times and mints four gensyms. The reference
build's `cloiure/main$ex_triage` carries `G__1` through `G__9` and so does ours:
nine names, the same nine. Grouping collapses four of them into one and takes
three `Utf8` entries out of the pool.

Measured as a hand patch on the emitted `main.clj` with `cljone.sh`, against the
reference's own class:

| variant | `javap -p -c -constants` lines differing | pool offset at `RT.keyword` |
| --- | --- | --- |
| as emitted | 508 | −2 |
| grouped, emitted order | 770 | −6 |
| grouped, source order | 770 | −6 |
| grouped, the two-test clause only | 512 | |
| unused bindings restored, not grouped | **420** | −1 |
| unused bindings restored *and* grouped | 722 | |

The order of the tests inside the group makes no difference -- `case` builds its
`pairs` map and sorts by hash -- which is worth knowing, and the three grouped
rows are all further from the reference than the two ungrouped ones.

**The residue of that class is the unused-binding family and nothing else.**
`:read-source`'s `(let [{:cloiure.error/keys [line column]} data] …)` binds `line`
and `column` and reads neither, and the emitter writes `(do (get map__5
:cloiure.error/line) (do (get map__5 :cloiure.error/column) …))` rather than two
bindings. Restoring them by hand takes the class's `clsdelta` loadstore delta
from **20 to 0** -- ours was using slots 24 and 25 where the reference uses 26 and
27, exactly the two slots the two bindings occupy -- and the whole remaining
difference is one constant-pool entry.

## `settled` applied to every plain `def`, not only to the ones it lowers (2026-09-06)

**Cost 2 classes for 12, and the two are the same two that three earlier attempts
paid.** `settled(cuts)` returns the cuts at or above the lowest line floor whose
remainder rises, which is the right filter when the junk it removes sits *below*
the wanted lines -- `:make-reader` at 72 in `io.clj`, `:int` at 496 in
`gvec.clj`. It is the wrong filter when the junk sits *above* them.
`cl_format.clj`'s `directive-table` opens at 1327 and carries a cut at 1576;
walking the floors upward, every floor at or below 1576 leaves a descent, so
`settled` strips the list down to `[1576]` alone, that cut fires, and
`cloiure/pprint$fn__52` and `$fn__53` move 249 rows each. Under `rising` the
whole list had been refused and both classes were byte-identical.

The fix is a gate rather than a better floor: use `settled` only where it
actually lowers the form's opening line, and fall back to `rising(raw) ? raw :
none` everywhere else. That is 12 gains and 0 losses. Nothing in the shape of the
1576 cut distinguishes it from a wanted one -- it is a real placement of a real
text at a real line, in a `def` whose own line is 1327 -- so no predicate over the
cut itself was tried.

**And it is the fourth time `pprint$fn__52`/`$fn__53` have been the price.** The
closure-interior filter of 2026-09-04 lost `$fn__27` through `$fn__53`, and so did
all three bounds tried on 2026-09-05. `directive-table` is the extreme of the
plain-`def` population by every measure -- 433 placements, 151 of them on line
1327, 92 cuts of which 62 go backwards -- and any change to the plain-`def` branch
should be scored on it first.

## `(def name)` as a forward declaration (2026-09-06)

It is what `declare` expands to, it reads as the obvious stub, and it is wrong
under AOT: `DefExpr.Parser` always builds a metadata map -- `sym.meta()` with
`:line`, `:column` and `:file` assoc'd on -- so `DefExpr.eval` calls
`Var.setMeta` on every evaluation whether or not an init was given. The boot
load evaluates the stub before anything else touches the var and nothing is
lost; the AOT pass evaluates it again over a namespace that is already loaded,
and the var's `:inline`, `:tag`, `:arglists` and `:doc` are replaced by three
keys. Every form between the stub and the definition then sees a bare var. It
cost the `isZero(long)` intrinsic in `chunk-cons`, the `long` and `<` intrinsics
in `map`'s chunked loop, `==` in `sigs`, and `str`'s `^String` in
`assert-valid-fdecl`, where `IllegalArgumentException` went through
`Reflector.invokeConstructor` -- one reflective constructor over the reference's
17 that the `invokeStaticMethod|invokeInstanceMethod` grep does not count. None
of the four was visible on any measure but the per-class delta. `(declare name)`
is the same `def` and the same cost. `(cloiure.lang.Var/intern *ns* 'name)`
interns without touching metadata; `doc/RULES.md` has the rule.

### The `definline` `:inline` fn is not reached by placement (2026-09-06)

`doc/FRONT.md` priced `core$booleans__1` and its seven siblings at two
placement changes, `places` flowing through `CloiureSugar.backquote` and a
line-aware `:inline` emission in `writeBootstrap`. Neither reaches the class.
The fn body is one line with no interior cut to lose, and the line every row
wants is the `LINE` the reader form was compiled under, which no cut inside
the text can change; and the `SourceDebugExtension`, which `part.txt`'s
`other=0` column does not count, was `5484#1,1:5484` against the reference's
`5479#1,6:5479`, a span only a *shared reader form* produces. Fixing the rows
alone would have left every one of the eight differing. `doc/RULES.md`, "Two
bootstrap tops sharing one reader form are written as one `(do ...)`", is what
closed them, and the SDE was one `strings <class> | grep '#1,'` per side.

### Three ways to place a rowless form better, and what each cost (2026-09-06)

A direct-linked `StaticInvokeExpr`, a `MapExpr` and a `str` call emit no
`LineNumberTable` row, so `CloiureBody.expr` places them at the row in force at
their own first instruction -- the invoke, after the arguments -- which is the
*last* argument's line. `(print (str (if (neg? arg) "minus ") (cond ...)))` in
`cl_format.clj` is placed at the `cond`'s 412 and pushes the `if` off 411;
`(format-error (str ...) (nth ...))` at 1668/1669 the same. 17 classes of the
`LINES` population are this shape. Three rules were built against it on one
instrumented decompile each and measured with `cljhalf.sh`:

- **Do not place a rowless form when a row lies inside its range** -- the
  children will cut for themselves. **+2 / -18** (`data$diff_sequential`,
  `pprint$check_flags` gained; `string$index_of`, `core$symbol`,
  `core$update_vals`, 15 more lost). The parent's inherited cut was protecting
  its children: with `(if (== result -1) nil result)` unplaced, the only child
  with a placement was the constant `-1`, inheriting the intrinsic predicate's
  row at `result`'s load, and the cut fired *inside* the form --
  `(if (== result\n-1) nil result)`.
- **Place a rowless form at the least row inside its range.** **+2 / -5**
  (`core$seque`, `java/io$fn__34` gained; `core$let`, `core$loop`, `core$for`,
  `core$doseq`, `core$binding` lost -- every `assert-args` site).
  `(even? (count bindings))` moved from the `count` row 4633 up to 4632 and
  the message string took the cut instead. The row that pulled it up is inside
  the range the decompiler assigns the exprent and is not the form's own.
- **A `VarExprent` or `ConstExprent` is never exact.** A local read owns no
  row, and `destructure`'s `push1` had a bare `pb` placed exact at 4512, which
  as a hard cut set the monotone floor and filtered every cut of the body above
  it. Inert: three files' text moved, **0 verdicts changed**, because the
  symbol's placement survives as a soft cut that the floor then removes.

None of the three is a rule. What separates the 17 from the 18 lost is not a
property of the form but of what the source wrote around it, and the class
file does not carry it.

### The `dotimes` resugar mints `n__1__auto__` where the reference has `n__2__auto__` (2026-09-06)

`doc/NOTES.md` recorded the resugar losing `test/junit$indent` and gaining
nothing; the cause is now known. `core.clj` defines `dotimes` twice, at 2714
with `RT/longCast` and at 3315, and each definition's `n#` is numbered by the
reader from its position in the compilation unit, so the second `dotimes`
mints `n__2__auto__`. The emitted `core.clj` writes the first definition's
syntax quote out as an expansion with no `n#` in it, so in the round the
second definition's `n#` is the unit's first and every `(dotimes ...)` the
resugar writes compiles to `n__1__auto__` in the `LocalVariableTable`. The
expansion text the emitter writes today carries the reference's
`n__2__auto__` literally, which is why it matches. Standalone, both arity
shapes and both var spellings compile to `n__2__auto__` (`ct/run2.sh`), so the
shape of the `defn` is not the cause. Until the first `dotimes`'s syntax quote
is resugared, a `dotimes` resugar costs every `dotimes` site in the module its
LVT name; 7 classes of the `LINES` population wait on it.

## `'^{:line L :column C} (...)` cannot mint a reader list's constant (2026-09-06)

**It looks like the whole answer to the META write-off and it fails on the
type of the integer.** `MetaReader` takes an explicit `:line` and `:column`
over the ones it would attach, so `'^{:line 488 :column 49} (setMacro)` puts
the list's metadata anywhere our layout leaves it; hand-patched into
`core$defmacro` and `core$with_local_vars` it compiled `ldc2_w 488L;
Long.valueOf` against the reference's `sipush 488; Integer.valueOf`. The
reader reads every integer as a `Long` and `ListReader` attaches
`Integer.valueOf(line)`, and there is no source spelling of an `Integer`. That
closes the same door for the data-position variant that would have reproduced
`core__init`'s 517 reader maps, and the `^{:column 1}` on a `def` recorded
above as working would by the same mechanism put a `Long` where `DefExpr
.Parser` puts the compiler's `Integer` -- inferred from this probe, not
probed on a def. Cost: two `cljone.sh` runs.

## The reader list's constant is minted by its column, not by its metadata (2026-09-06)

The entry above stands for the spelling it tried: `'^{:line 488 :column 49}
(setMacro)` puts a `Long` where `ListReader` puts an `Integer`, and no
metadata literal changes that. Its conclusion that no source text can mint
the constant was wrong. `core$defmacro` is byte-identical with `'(setMacro)`
written at line 488 with 47 spaces before the quote, which is where the
reference's reader read it; `CloiureSugar.quoted` and the column slot of a cut
do that for every `(.withMeta ^cloiure.lang.IObj (list ...) {:line :column})`
our text built at run time, 13 in the base emission and 0 after, and the same
channel is what places `(assert x)`. What remains true is the half about the
`def`: a `^{:column 1}` on a `def` would still be a `Long`, unprobed.

## Opening a def at its declared line, in `settle` alone (2026-09-06)

Setting `top.line` to the var metadata's `:line` where it is earlier than
`itemLine`: `337 -> 348`, `impl__init` gained, twelve lost -- `core$reify__1
..8` and `io$fn__20..23`. Two causes. The writer's `head >= at` branch
replaces the settled value cuts with `rising(raw)`, so the fn values of `(def
default-streams-impl {...})` that wanted 168, 169 and 170 all landed on 167;
and `(def unquote)` at 12 sits behind a header ending at 13, so `gap` joined
it and `(def unquote-splicing)` onto one line. Both wanted the writer, where
the cursor is known: `336`, then `334` with the position-0 value cut. Cost:
one build and stage.

## Counting trailing `aconst_null`s with the `return` in the loop (2026-09-06)

`nulls = opcode == 1 ? nulls + 1 : 0` over the whole sequence resets on the
final `return`, so every `load()` reported none and `pprint__init`,
`set__init` and `zip__init` lost their one `(comment)`: `334 -> 337`.
Skipping the `return`: 334, nothing moved. Cost: one build and stage.

## The `const__` gap cannot see past a direct-linked var (2026-09-06)

`CloiureBody.requote` decides `'#{a b}` against `#{'a 'b}` by whether the
absent `const__` indices below the collection have room for its symbols. A
direct-linked call registers its `Var` constant and never loads it, so
`core$emit_defrecord$imap__1$fn__3`'s `replace` and `remove` leave exactly the
two absent indices `'__hash '__hasheq` would need, and the rule keeps the
element-wise form the reference did not write. Modelling registration order
over the body would be the fix and is not small; the error runs one way only,
so nothing already matching is at risk. Priced by the hand patch that closed
the class: one of 24.

### Moving the `:inline` fn to its line inside `(def ^{...} name (fn* ...))` (2026-09-06)

The seven `__inliner__1` classes differ by one row: the `(if *unchecked-math*
...)` inside the `:inline` fn is read at the attr-map's line (920 for `inc`)
where the emission has it on the def line (917). Two hand patches on the
emitted `core.clj`, priced with `cljhalf.sh`. Cutting the meta so that
`:inline (fn ...)` starts on 920: **+0 / -7** -- the inliner's *own* method
rows are the def line in the reference, because `defn` conses the name onto
the fn and the cons has no `:line`, so the named `(fn inc__inliner ...)` we
write is right only while it sits on 917; moved, it takes 920 with it and
`core$inc__inliner__1` still differs, now by three rows, while `core$inc` --
whose `(fn*` moved too -- is lost. Cutting only the fn's *body* to 920 and
adding `(. cloiure.lang.PersistentArrayMap EMPTY)` for `array-map`: **+8 / -7**,
all seven inliners gained and `array_map` with them, and the same seven hosts
lost, because the body cannot go to 920 without dragging ` inc (fn*` after it.
In a `def` the meta precedes the value; no cut inside it leaves `(fn*` on 917.
The `defn` shape is the only spelling that carries both lines, and it needed
the bootstrap's `needs` fixed first -- `doc/RULES.md`, "The bootstrap writes
`defn` from line 339".

### `needs` cannot be a word scan, and skipping strings is not enough (2026-09-06)

Skipping string literals in the scan moved the first emitted `defn` from 1713
(`map`, in the docstring) to 1599 -- `name`, a *parameter* of `defn`'s own fn,
which `(defn name ...)` at 1591 declares. Locals, docstrings and quoted symbols
all read as needs. The var constants of the expander's class are what the
compiled body actually resolves; `CloiureNs.referenced` reads them.

### Removing the `cond`'s `:else` key from a null map (2026-09-06)

`cond()` is reached from the value path with `places == null`, so the first
version of the floor fix threw inside the sugar, `arity()` caught it and
returned null, and the 11116-character directive table lost every `#()`
resugar: 14 fewer `#(` were read in `cloiure.pprint`, `p1__25#` became
`p1__11#` in every later closure of the namespace, and 9 byte-identical classes
in `cl_format.clj`, `pprint.clj` and `dispatch.clj` were lost with the
emitted text changed only in line layout. A sugar that throws is a sugar that
silently declines; **the reader gensym counter is per namespace across its
files**, so a lost `#()` in one file renames closures in the others. A null
guard fixed it: 337 -> 328.

### The bootstrap's negations were calling a var defined 200 lines later (2026-09-06)

With `defn` in use from 339, the emitted `defn` body's `(not (instance?
cloiure.lang.Symbol iname))` threw "Attempting to call unbound fn: not" at the
first `defn` form, 437. The baseline compiled the same text to `invokestatic
core$not.invokeStatic` and loaded, because `RT`'s first load of `core.clj`
binds every var before the compiling load runs, and the reference wrote
`(if (instance? ...) false true)` with a comment saying it stands for `not`.
Gating one site was not enough: `BOOL_NOT` in `condition()`, `BOOL_NOT` in
`expr()`, the `false`/`true` ternary in `boolExpr`, the truth-half `EQ` and
the reference `NE` each spelled `(not ` on their own, and `negate()` wrapped a
second `(not ` around the `(if x false true)` the first gate produced. One
helper, `CloiureBody.not`, and a `negate` that peels both forms.

## Clamping a cut's line to its nested children's earliest line (2026-09-06)

A form starts before any of its sub-forms, so a cut wanting a later line
than a cut nested inside its reach looks like a wrong placement that can be
corrected by clamping the parent down. Over the whole module it gained 10
and lost 243, `cljhalf.sh` 312 -> 545. The child's line is inherited one
line early far more often than the parent's is late -- a direct-linked
`StaticInvokeExpr` emits no row at all and takes the previous row's line --
so the clamp drags a correct parent up to a wrong child and both cuts are
then skipped at the cursor. The ten it reached, `main$root_cause` and
`repl$root_cause` among them, are the `(if (and ...))` heads whose head
exprent starts after the and-chain; they want the `if` statement's own start
offset, not a clamp.

## Sorting a `deftype`'s methods by their body's line (2026-09-06)

`core/Vec`'s methods come out of the class in `parse-impls`'s hash-map order
because the type implements more than eight interfaces, so `iterator` and its
`(reify java.util.Iterator ...)` at 425 are rendered after `listIterator` at
470 and a monotone cursor cannot place it. Sorting `CloiureForms.specs`'s
method list by `bodyLine` lost 3 and gained 0 on the round: the emitted order
is the order the methods compile in, the closures inside them are numbered by
that order, so `core/Vec$fn__1` and `$fn__2` swapped contents; and
`core/reducers/Cat`, a type under eight interfaces whose reversed class order
was already its source order, was reordered by a body line that is not
monotone with the source and lost byte identity. The shape that keeps both is
the source's: methods grouped under their interfaces, groups in source order,
which the reader scrambles into exactly the reference's class order.

**Closed on 2026-09-07, and the flat sort's failure has a name.** `parse-impls`
assigns every method to the interface symbol that precedes it, so a flat sort
moves methods across group boundaries and changes the *keys* of the `impls`
map; `(vals impls)` is then a different concatenation, the compile order moves,
and the closures inside are renumbered by it -- which is exactly what swapped
`core/Vec$fn__1` and `$fn__2`. Grouping keeps every method under the key it
had, and above eight keys the map is a `PersistentHashMap` whose `vals` order
is a function of the keys alone, so the text order is free. `CloiureForms
.regroup` reads the class's own method sequence, cuts it into the maximal runs
that are contiguous there and rise by `bodyLine`, and hands run *j* the *j*-th
key in the hash order `symbolHash`/`digitsBefore` computes. See `doc/RULES.md`,
"A `deftype`'s method order is the hash order of its interface symbols".

## Three more ways at the `LINES` front, each measured on its own decompile (2026-09-06)

All three were built against master `320a73dd` (`differing=290`) and measured
with `cljhalf.sh` over a whole-module decompile of the worktree's own build.
None is a rule.

**A rowless call taking the least line of its invocation children: inert.**
`CloiureBody.expr` places an exprent at `lineOf(e)`, the row in force at the
exprent's *own* first offset, which for an `InvocationExprent` is the invoke --
after the arguments -- and so is the last argument's line.
`pprint/check-flags`'s `(format-error (str ...) (nth (:at flags) 1))` is
recorded at 1669 where the reference writes it at 1668, and `(str ...)`'s own
placement at 1668 is then skipped at the cursor. Taking
`min(lineOf(e), min over InvocationExprent children lineOf(kid))` moved **three
files' text and changed 0 verdicts**, and the instrumented reason is worth
keeping: the decompiler had already sunk `(str ...)` into a stack temp, so
`format_error.invokeStatic(var16, RT.nth(...))` has exactly one invocation
child -- the `(nth ...)` at 1669 -- and the rule had nothing smaller to find.

**Resolving that sunk child through `env` and `PLACED`: +3 / -3.** A
`VarExprent` child whose `env` text starts with `(` is a sunk expression, and
its recorded placement is the line the child was given. With that in the
minimum, `pprint$check_flags`, `pprint$format_simple_number` and
`core$generate_class$emit_unsupported__1` reach byte identity and
`core$for$emit_bind__1$do_cmod__1`, `$do_mod__1` and
`java/process$start$to_redirect__1` lose it. Net zero at 290. This is the
fourth attempt at "a rowless form placed at its last argument's line" and it
fails the same way the first three did (above, "Three ways to place a rowless
form better"): what separates the sites the rule helps from the ones it breaks
is what the source wrote around the call, and the class file does not carry it.

**Not letting a hard cut at the block's least line lower the monotone floor:
0 / -7, `differing=290 -> 297`.** Every `FILTERED` row of the population dies
to the floor, and in 17 of the 19 filtered classes the hard cut that set it
carries the block's own opening line at a text position *after* the body -- a
macro expansion re-emitting the form's line in its tail, which is the whole of
`ctor-sigs`'s and `generate-proxy`'s `for`. Such a cut can never fire, since
`emit` tests `cut[1] > out.line` and `out.line` starts at that line, so
excluding it from the floor looked free. It is not: `core$ctor_sigs`,
`core$emit_defrecord$fn__1`, `core$filter_methods$fn__1`, `core$some__GT_$fn__1`,
`core$some__GT__GT_$fn__1`, `pprint$split_at_newline$fn__1` and
`repl$find_doc$fn__1` were byte-identical and stopped being so, and not one of
the classes the rule was written for closed. The floor is doing real work at
the block's own line.

## A `^Tag` restored on a parameter vector kills the AOT, and the cause is 300 lines above the change (2026-09-06)

Restoring the source's return hint on a `defn`'s parameter vector -- correct,
and the reference's own `:arglists` is where the evidence comes from -- took
`cljhalf.sh` from `class=2718 differing=288` to `class=0 differing=0`.
`defn`'s `sigs` calls `resolve-tag` only when a tag is present, so the first
tagged parameter vector in the emitted `cloiure/core.clj` was the first time
that code ran, and it runs `(== (.indexOf ...) -1)` at our line 247, 847 lines
above `(defn ==)`: `Attempting to call unbound fn: #'cloiure.core/==`.

The emission was not new. Clojure compiles `cloiure.lang.Util/equiv(JJ)Z`
through its intrinsics table to `lcmp; ifne`, so the class file carries no call
and `CloiureBody.condition` correctly reads a long comparison -- and its
`< <= > >= ==` arm was gated on nothing, where the `zero?`/`pos?`/`neg?` arm
beside it was already gated on `sugared(pred)`. **The lesson is that a
bootstrap-order defect is invisible until something makes the code run**, and
the check that finds the rest of them is arithmetic, not a build: count, per
comparison operator, the uses in the emitted `core.clj` that sit above the
operator's own `defn`. That count is `== 2`, and zero for the other four.

## `mass.py` rises on a correct fix in a class that is already in surplus (2026-09-06)

`cloiure/core__init` went 2748 -> 3133 on a change that made its `ldc "tag"`
site count go 205 -> 227, which is the reference's own 227, and whose emitted
values were verified identical by running both builds. The class already carries
76 `:arglists` the reference computes, so it already has more of every opcode
than the reference; `extra = sum(ours - ref)` over an opcode multiset therefore
rises whenever anything is added, right or wrong. **Read `missing` beside it** --
it stayed at exactly 123 -- and, for a metadata question, read the value the
build actually produces.

## `Numbers.num(J)` is the compiler's own box for a `long`, so keeping it costs 40 classes (2026-09-06)

**Rendering `Numbers.num` as `(num x)` rather than erasing it measured 5 gained
and 40 lost**, `cljhalf.sh` 285 -> 325, and the reason is one line of the
compiler that a grep for `"num"` does not find. `Compiler.emitBoxReturn` boxes a
primitive `long` with
`gen.invokeStatic(NUMBERS_TYPE, Method.getMethod("Number num(long)"))` --
`Compiler.java:2189`, the method name living inside a *descriptor string*. So
`Numbers.num(J)Ljava/lang/Number;` is emitted both by the compiler boxing a
primitive and by `cloiure.core/num`'s own `:inline` when the argument is a long,
and `CloiureConstants` mapping it to `""` is right for the common case.
`CloiureBody.erasable`'s surviving guard -- `num` is kept when its descriptor
starts `(Ljava/lang/Object;` -- is the correct half, because the compiler's box
only ever takes the primitive.

**What sent me there was a real defect, and it is still open.** `cl_format.clj`
writes `(loop [... last-pos (num -1)] ...)` and we emit `last-pos -1`, so the
loop local is a primitive where the reference's is an Object. `(recur ...
(:pos args))` then passes an Object, which is a recur type mismatch, and
`Compiler.LetExpr` responds by **re-analysing the whole loop body** and wrapping
the init with `RT.box` (`Compiler.java:7318`). The re-analysis registers every
keyword call site in that body a second time: `pprint$iterate_sublist` has 8
`KeywordLookupSite` fields in the reference and **14** in ours, the extra six
being `pos rest right-params colon base-args pos`, exactly the six inside the
loop. `pprint$iterate_main_list` is the same, and the two are 108 of the front's
6428 instruction mass. Across the 288 differing classes the reference has 22
`Numbers.num` sites and we have 20; the two missing are these.

**The discriminator that would reach them, unbuilt and unmeasured.** The
compiler's *loop-local* box is `RT.box`, not `Numbers.num` -- 7318 against 2189
-- so a `Numbers.num(J)` whose result is the initialiser of a `loop` binding
cannot be the compiler's own and must be source-written. That is local evidence
the emitter can see. It is narrow by construction and would touch only the loop
path, which is why the general rule cost 40 classes and this one might cost
none. **Built on 2026-09-06 and it costs none** -- `doc/RULES.md`, "A
`Numbers.num(J)` that is a loop binding's initialiser is source-written". It
fires at exactly the two sites `grep -rn '(num '` over the shipped `.clj` names,
`cl_format.clj:890` and `:936`, 0 gained and 0 lost. The identity test is
against the *raw* right-hand exprent of the assignment that opens the loop slot,
so `RT.box(Numbers.num(x))` -- the shape the compiler writes for a recur type
mismatch -- does not match it.

## `CloiureBody.sunk` is not what puts a `let` inside an argument (2026-09-06)

`pprint$exponential_float` emits `(round-str scaled_mantissa 0 (cond ...) (let
[w_mantissa (if w (- w exp_width) nil)] (if w_mantissa ...)))` where the source
binds `w-mantissa` as a sibling `let` binding, and the reference computes it at
offset 716 against the round's 774. `sunk`'s third arm -- the operand-stack
depth after the assignment -- reads like the culprit, and it is not:
instrumented at the decision point, `sunk` prints `start=0` for `w_mantissa` at
all eight of its renderings, so `covering()` finds no proper child and the
method returns null before any gate is consulted. Over the whole
`cloiure/pprint` namespace `sunk` fires **six times and every one is
`iter__1__auto__`**, the `for` macro. The `let` is built by `oneExprentAt`'s
ordinary let path out of a statement tree that already has the binding inside
the argument, so the fix is upstream of `sunk` and not in it. Cost: two
instrumented decompiles, about twenty minutes with the four-second
per-namespace loop.

## Two guards for the `do`-chain let hoist that decline everything (2026-09-06)

The rule in `doc/RULES.md` needs to know whether the inner binding's slot is
re-used later. Two forms of that question were built and both are wrong:

- **"no other `letSlots` name at that slot occurs in `out`"** declines every
  site including the one that must fire, because the body's later locals share
  slot 1 freely once the binding really has died.
- **"`slotStores` has exactly one store at that slot"** declines everything too:
  `slotStores` is built from every `AssignmentExprent` including the clearing
  `var = null` ones, so a slot with one real binding and two clears counts three
  --  `pprint$pprint_defn$fn__1` reports `stores=[25, 48, 60, 115, 138, 150,
  197, 220, 232, 301, 315, 368, 382]` for slot 1.

What works is the plain name test with no `out` filter: another `letSlots`
entry carrying the same slot, anywhere in the body. Cost: two builds and two
four-second decompiles each.

## Three shapes of the loop-extent fix, and only the third is inert (2026-09-06)

**`analyseLoop`'s `tail` had to shrink when Vineflower folded the loop's exit
continuation inside the `DoStatement`, and two of the three ways of shrinking it
are wrong.** The case is `cloiure/pprint$exponential_float`, where the loop's
statement range is `101..1685` and every loop-local `LocalVariableTable` row ends
at 1680, the `areturn` block at 1680..1685 having been folded into the arm the
loop breaks from.

**Taking `tail` from the last continue edge admits a second binding.** The back
edge is `goto 101` at offset 1677, so `tail = 1677` lets in every row that
reaches it -- including `navigator`, slot 5, `31..1685`, which the folded
continuation's clearing store at 1680 makes look assigned inside the loop. The
emitted head becomes `(loop [navigator … G__1 …])`, a two-binding loop where the
source wrote one.

**Excluding clearing stores from `collectAssigned` without moving `tail` leaves
`best` empty**, which takes the `head != 0` arm and records an *empty* binding
list rather than none: `(loop [] …)` with a bare `(recur)`. Right about the
clear, wrong about the extent.

**And passing the shrunk limit unconditionally cost 3 classes.**
`getStartEndRange().end` is the last instruction offset rather than one past it,
so `firstOffset(as) < tail` drops a `recur` store that happens to sit on it.
`cloiure/java/shell$aconcat` came back `(let [i 0] (loop [idx 0] … (let [i (inc
i)] (recur …))))` where the source is `(loop [i 0 idx 0] …)`, and
`cloiure/repl/deps$add_loader_url$fn__1` and `cloiure/core$bounded_count` the
same -- `differing=285` against master's 282, 3 lost and 0 gained. `loopClose`
returns `-1` where nothing was folded in and the limit is then absent, which is
what makes the rule inert on every loop that did not need it.

## The `letfn` rewrite done where the `let` is built, and done without a rekey (2026-09-06)

Two shapes of the same rule, both wrong, and each cost a build and a
measurement.

**At `fold` time the sugar has not run, so the rewrite eats the
destructuring.** `CloiureBody.fold` returns the body before
`CloiureSugar.arity` sees it, and the letfn inits are still
`(fn [p__1] (let [vec__1 p__1] (let [i (nth vec__1 0 nil)] ...)))`. Converting
there gives `(irecord [p__1] ...)`, which is no longer an `fn` form, so the
destructuring resugar never fires and the parameter comes out `[p__1]` instead
of `[[i m]]`. The detection itself was right at that point -- instrumented,
`core$emit_defrecord` reported the run `[14..19]` and the six names correctly --
which is exactly what makes this attractive and wrong.

**After the sugar but without moving the placement keys, it costs three classes
and gains none.** The cut that puts `(let [irecord ...` on its own line is keyed
on the form's whole text. The rewritten form is a different string, so the
placement is orphaned and the block collapses onto the previous line.
`cljone.sh` on `core_deftype.clj`: `eqhash__1`, `iobj__1` and `irecord__1` go
from byte identical to differing, `imap__1` and `ijavamap__1` stay differing
rather than being gained, so **-3 where the same text applied to the finished
file is +2**. Moving only the outer `let` form is also not enough: each fn
class's own `LineNumberTable` comes from its init's key, so every
`(fn ...)` -> `(name ...)` pair has to be moved too.

The general lesson is `rekey`'s, restated: **any rewrite of emitted text after
the placements are computed has to carry every key it changes, including the
keys of the sub-forms whose text it changed as a side effect.**

## Clamping a cut to the sub-form that opens within five characters of it (2026-09-06)

The narrow form of the clamp above, and it fails the same way. `(if (and A B)
X Y)` puts `(if` and `(and` four characters apart with nothing between them but
the head symbol and a space, so the two cannot be on different source lines and
the earlier line is the true one: `main$root_cause`'s `if` is placed at 42 from
`lineSpanning(headexprent)` -- the second conjunct's own first offset -- while
`(and` and `(instance? ...)` both want 41, and both are skipped at the cursor.
A clamp restricted to `cuts[i+1][0] - cuts[i][0]` between 3 and 5 with only
letters between, applied after the sort and before the two backward filters,
**gained 4 and lost 19**: `differing=276 -> 291`.

Gained `main$root_cause`, `repl$root_cause`, `core$partition_by$fn__1$fn__1`
and `pprint$format_simple_number`. Lost `core$isa_QMARK_`,
`core$libspec_QMARK_`, `core$print_meta`, `core$requiring_resolve`,
`core$sequence`, `core$the_ns`, `core/server$prepl`, `core/server$resolve_fn`,
`instant$leap_year_QMARK_`, `pprint$c_write_char$fn__1`, `pprint$format_ascii`,
`pprint$format_roman`, `pprint$format_simple_ordinal`,
`pprint$pprint_simple_default`, `test$are`, `test$do_report$fn__1`,
`test$function_QMARK_`, `tools/deps/interop$cli_build` and `zip$next` -- every
one of them byte-identical before the rule fired in it.

**The scan that priced it is worth more than the rule.** Over one instrumented
whole-module decompile the shape -- a cut that fires immediately followed by a
cut 1 to 5 characters later that is skipped for a smaller line -- occurs at
**106 sites in 95 classes**, and only 4 of the 95 are in the `LINES`
population. The clamp is true about the *text* and says nothing about which of
the two lines is the right one: where the inner form emits no row of its own,
the outer's line is the one that matters and dragging it up moves everything
below. No property of the pair separates the 4 from the 19 -- `hard` is 0 on
the inner cut at `main$root_cause`, so the obvious gate excludes the gains.
This is the fifth measured attempt at the family and the second at a clamp.

## The same `nil` at an arm's own head, priced at 46 byte-identical classes (2026-09-06)

`nilLead` reads an `aconst_null; pop` at the head of a *continuation* and emits
the `nil` the reference has. The obvious widening is to read it at the head of
any rendered statement -- `value(st, k)` where `st instanceof
BasicBlockStatement` and `nilAtJoin(st)` -- which is the shape
`cloiure/core$destmap_STAR_$bk__1` wants: the reference has
`106: aconst_null / 107: pop / 108: aload_2 / 109: aconst_null / 110: astore_2`
at the head of a falling arm and we start at the `aload_2`, with everything
after it two bytes low.

**Instrumented over a whole-module decompile it is 5259 visits in 101 distinct
classes, and 46 of the 101 are already byte-identical.** `core$generate_class`
alone accounts for 2496 of the visits and `core$generate_class$emit_forwarding_method__1`
for another 1024, so the predicate is a property of the *input* rather than of
the decision: those 46 classes already account for their `nil` through the arm's
own `"nil"` value or through `nilGuard`, and firing on the offset alone would
break every one of them by construction. 55 of the 101 are in the 277 differing,
so the best case is 55 candidates against 46 certain losses before any of the 55
is shown to be reachable.

The widening wants a discriminator that says whether the emitted text *already*
accounts for the pair, which is not what `nilAtJoin` measures. Not attempted
further.

## Suppressing `armRest` so the guard cut can see the arm fall (2026-09-06)

**`doc/FRONT.md`'s explanation of the folded continuation is wrong, and a rule
built on it is inert.** "`RECURDUP` and `SLOTS` are one question seen twice"
says `breakDest` requires an arm to be empty, so `armRest` hands the
continuation to the empty arm through `fallInto` and sets `thenFalls = false`,
which is why `ifCore`'s guard cut -- the block that emits `(do (if c nil KEPT)
TAIL)` -- can never see both arms. The rule that follows is to re-enter `ifCore`
once with `armRest` suppressed and keep the result only if this level's guard
cut produced it: a `noArm` field read and cleared at the top of `ifCore`, an
`attempt` re-entry, and an `IfStatement cutIs` field to identify the level.
Written, `shape ok`, and **completely inert**: the emitted tree is
`diff -rq`-identical to the round's over all 229 files and `cljhalf.sh` reports
`class=2718 differing=262` unchanged.

**The reason is that `armRest` is not the channel.** A `getenv`-gated print
inside `armRest` over a decompile of the 1513 classes of the `cloiure.core`
group records it returning non-null at **4 call sites in 2 classes** --
`core/server$resolve_fn` twice, `core$cond` twice -- and at **0** in any member
of the `RECURDUP`/`SLOTS`/`RECURSHARE` population. The continuation is folded
into the arm somewhere else, and the next thing to establish is where, with a
print at the four sites that can build an arm rather than at the one the note
named. Cost: one build, one gated module decompile and one `cljhalf.sh`.

## Widening `nilGuard` to accept a bare-throw kept arm (2026-09-06)

**The evidence the guard cut refuses on is real and dropping it buys four
instructions on one class and loses two on another.** `ifCore`'s guard cut is
gated on `nilGuard` -- `nilAtJoin(fallTo) || nilPop(then) + nilPop(els) > 0 &&
!nilBetween(is, fallTo)` -- which asks whether the class file carries the
`aconst_null; pop` a statement-context `nil` arm emits. Instrumented over the
`cloiure.core` group, the gate is reached 4000 times and refuses 287 of them
with the kept arm a bare throw, in 13 classes: `core$generate_class` 128,
`core$destmap_STAR_` 128, `core$case$assoc_test__1` 8,
`core/server$validate_opts` 4, `core$destvec_STAR_` 4,
`core$assert_valid_fdecl` 3 and seven more at 1 or 2. Since a throwing arm
never joins, both renderings are semantically identical and the widening looks
free.

Priced with `cljone.sh`: `cloiure/core$generate_class` **902 -> 898** and
`cloiure/core$destvec_STAR_` **158 -> 160**. The emission is longer at every
site it fires -- an extra `(do ` and an extra `nil` -- which is the column tax,
and `genclass.clj` picks up `(do (if mname (throw …) nil) nil)` where it had
`(if mname (throw …) nil)`. Not landed, and the whole-tree `cljhalf.sh` number
was **not** taken -- the gate was held for the rest of the session -- so what is
priced here is the two members of the population it reaches and nothing about
the eleven classes outside it.

## `cloiure.core.Eduction`'s interface order cannot be fixed by ordering (2026-09-06)

The class declares `implements Sequential, Iterable, IReduceInit, IType` and we
emit `Sequential, IReduceInit, Iterable, IType`; the `Code` of every method is
byte-identical and the class header is the only difference. It reads like a
`deftype` emitter that should preserve the class file's interface order, and
preserving it is impossible.

`core.clj`'s `parse-opts+specs` takes `(keys impls)` -- the specs in source
order -- through `set` and then `vec`, so what reaches `deftype*` is the
iteration order of a `PersistentHashSet`, which is a function of the elements
and not of the insertion order. The shipped source writes `Iterable`,
`cloiure.lang.IReduceInit`, `cloiure.lang.Sequential` and gets `Sequential,
Iterable, IReduceInit`; we write `cloiure.lang.Sequential`,
`java.lang.Iterable`, `cloiure.lang.IReduceInit` and get `Sequential,
IReduceInit, Iterable`. **No permutation of our own text moves it.** The only
lever is the *spelling*: `Iterable` and `java.lang.Iterable` are different
symbols and hash differently, so writing a `java.lang` class by its simple name
would reproduce the reference here -- at the cost of shortening every
`java.lang.*` mention in the module, which is the column tax in the other
direction and is priced module-wide for one class.

**Reopened and closed on 2026-09-07: the spelling is a search, not a module-wide
policy.** The lever is right and the price was overstated. `CloiureForms.spell`
shortens a name only inside the `deftype`/`reify` spec list, only when the
class's header order is already wrong, and only when the shortening makes the
hash order of the symbol set *equal* the class's interface order -- so it fires
on exactly the two classes whose header is wrong, `Eduction` and `VecSeq`, and
nothing else in the module moves a column. The candidates are `java.lang.*`
simple names, which `RT.DEFAULT_IMPORTS` guarantees resolve, plus any name that
appears as a string constant in the unit's own `__init`, which is where
`import*` puts it. `Eduction` wants `Iterable`; `VecSeq` wants `Iterable` and
`IHashEq` together, and neither alone is enough.

## Widening the nested-cut filter from `nailed` to `hard` (2026-09-06)

`cuts()` already removes a cut when a **nailed** cut inside its `reach` wants an
earlier line, which is the source's own invariant -- a form starts before any of
its sub-forms, so a parent placed after a child is a wrong placement. Widening
that test to any **hard** inner cut is the natural next step and it is not one:
`cljhalf.sh` **264 -> 297, 0 gained and 33 lost**, every one of the 33
byte-identical before the rule fired in it, `core$await`, `core$loop`,
`core$if_let`, `pprint$cl_format`, `pprint$write_out` and `java/io__init` among
them.

**The scan that priced it is the reusable part.** Over one instrumented
whole-module decompile the containment inversions -- a cut whose `reach` covers
a later cut wanting a smaller line -- are **762 in 254 units** for any inner
cut, **271 in 123** when the outer is not hard, and **100 in 54** when the inner
is hard. And `hard` on the inner implies `hard` on the outer at **every one of
the 100**, because the firm climb in `cuts()` hoists an exact key out to its
enclosing form, so the obvious gate "a soft parent overruled by an exact child"
has an empty population. This is the third measured attempt over the containment
relation -- after the clamp at 10/-243 and the five-character clamp at 4/-19 --
and the sixth at the rowless-call family it serves.

## `deauto`'s renames through the same substitution channel: byte-identical (2026-09-06)

The `#()` parameter substitution orphans placement keys and `resub` fixes it, so
`deauto`'s `or__1__auto__ -> or__auto__` looked like the same defect. Feeding
its `rename` map into `SUBS` too leaves the emitted tree **byte-identical**,
`diff -rq` over all 45 files, and `differing=258` either way. `rekey` walks the
form whose `src` substring is the old text and whose `print()` is the new one,
and for a rename that only touches atoms already in the tree that path finds
every key. Only the `#()` substitution escapes it, and the reason is *when* the
orphaned keys are recorded rather than what they say.

## The four `print-length-loop` closures of `dispatch.clj` (2026-09-06)

`pprint$pprint_set$fn__1`, `pprint$pprint_simple_code_list$fn__1`,
`pprint$pprint_simple_list$fn__1` and `pprint$pprint_vector$fn__1` are one
shape and a monotone cursor cannot reach any of them. Each is the body fn of a
`pprint-logical-block` whose `LineNumberTable` runs
`93:0 93:3 93:17 94:38 ... 94:204 93:210 93:219` -- the `start-block` at the
`pprint-logical-block` line, the whole `print-length-loop` body at the line
below it, and the `end-block` back at the first line, after the loop in the
bytecode and after it in the text. Opening the loop at 94 fixes the four rows
from 38 to 204 and leaves 210 and 219 at 94 where the reference has 93, so the
class differs either way. 4 classes, no rule; they want an emitter that can
break the line after the loop's closing paren and return to the enclosing form's
line, which is the one thing `emit` is built not to do.

## `git archive master` is the wrong baseline once master has moved past your branch (2026-09-06)

CLAUDE.md says to take a baseline decompiler from `git archive master` rather
than from `build/modules`, and the reason it gives is right -- an in-flight build
picks up the edits you are making and the "baseline" then runs the changed
decompiler. What it does not say is that **master moves while you work**. An
agent branched at `9ed16363`, built its baseline from `git archive master` two
hours later when master was `0128a65e`, and measured its own one-line rule
against a decompiler carrying **four** other agents' merges.

The symptom is a radius that is too wide and looks like a side effect. The rule
here can only change the text of one namespace; the whole-module `diff -rq`
reported **seven** files, six of them `#(...)` closures whose only difference was
where the line broke -- `cloiure/core.clj`, `core_deftype.clj`,
`core/reducers.clj`, `core/server.clj`, `repl.clj` and `pprint/cl_format.clj`.
That is exactly the shape of a placement side effect, and three rounds of
bisecting the new code went looking for one: forcing the alias to `null` while
still doing the lookup still perturbed, calling only `CloiureNames.callName` a
second time still perturbed, and finally calling only `isProxy` -- a pure string
test -- still perturbed. **A pure function cannot perturb anything, and that is
the signal that the baseline is wrong rather than the change.** Reverting the
call site entirely, so the new code was unreachable, still perturbed.

`diff -rq .tmp/basesrc/src/alliin.decompiler src/alliin.decompiler` is the
one line that settles it: it named `CloiureSugar.java`, which this change never
touched and which `git status` reported clean. Master had grown a
`ThreadLocal<Map<String, String>> SUBS` and a `resub(places)` since the branch
point, and that is the rule that moved those six line breaks.

**Use `git archive HEAD`, or the branch point you actually based on.** With the
baseline rebuilt from `HEAD`, the same isolated `cl_format.clj` decompile is
byte-identical between base and new, and the radius is the one file the rule can
reach. The cost was about forty minutes and two whole-module decompiles.

## Counting a temp's occurrences in the text is not counting its reads (2026-09-06)

**The `or`-sink rule's first gate was `count(out, name) == 2` and it declined
the one site the rule exists for.** The reasoning looked airtight: the temp is
read once by the guard's test and once as the next binding's initialiser, so two
free occurrences is the shape. It is, and `cloiure/core$refer`'s `out` contains
`or__1__auto__` **five** times, because the `.refer` call further down the same
body carries its own `(let [or__1__auto__ (rename sym)] (if or__1__auto__
or__1__auto__ sym))` -- a different binding of the same name, shadowing the
outer one, in a form the sink never touches.

`CloiureBody.readsFree(form, name)` already walks `let` and `loop` binding
vectors and stops at a rebinding, and it is the test the rule wanted all along:
build the continuation with the first initialiser replaced by `nil` and ask
whether the name is still read free. **The cost was one build and one
9-second namespace decompile that read `0 files differ`** -- exactly what a
genuinely inert change looks like -- and what found it was a `getenv`-gated
print at each of the guard's four `return null`s, which named the failing one in
the first run.

The general form: **an `__auto__` name is not unique within a body.** Clojure's
syntax-quote gensyms are baked into the macro body and re-used at every
expansion, so one method can bind `or__1__auto__` six times; the emitted text
disambiguates with a per-class suffix only where the `LocalVariableTable`
forced it. Any text rule keyed on such a name has to be scope-aware.

## Reading `META`'s residue off the emitted text rather than joining it (2026-09-06)

The `META` family's remaining `:arglists` were characterised as "of the 133 kept
tree-wide, 104 are neither map nor vector destructuring -- mostly macros whose
parameters are auto-gensyms and whose `:arglists` the source writes explicitly
anyway", which reads as *nearly closed*: correct emission, nothing to fix.

Both halves are wrong and one count says so. The reference sources write
**37** `:arglists` in the whole library, and we already match all 37; the macros
are the largest group and their `:arglists` is computed by `defn` through `sigs`,
not written. The join on `(file, name)` between the two trees gives ours 120,
reference 37, matched 37, **extra 83**, reference-only 0 -- and 68 of the 83 are
a single missing rule worth 1876 instructions, 31% of the whole front's mass.

The classification had been made by looking at what our own text contains, which
can say what shape a kept `:arglists` has and can never say whether the other
side has it. A `grep -c ':arglists'` over each tree is not the join either: it
counts three sites inside macro *bodies* -- `defn`'s own `(conj {:arglists (list
'quote (sigs fdecl))} m)`, and two in `core_deftype.clj` -- and the tokeniser
that skips them is thirty lines. Cost: the family stood as a write-off for a day
with the largest single block of mass on the front inside it.

## `hits()` and the `seconds` map: three ways to pair placements with occurrences, all measured (2026-09-06)

`CloiureBody.record` keeps one line per placement text in `PLACED` and, when a
second **distinct** line arrives for the same text, a `TreeSet` of the lines in
`SECOND`. `CloiureWriter.Fn.hits()` then either fires a single cut, when the text
occurs exactly once, or -- for a key opening with `(`, `[`, `{` or `#` -- pairs
the sorted `seconds` set with the sorted occurrence positions when the two counts
agree. Two symptom families of the line front, `NOHIT-SECONDS` (67 rows in 14
classes) and the 15 `FIRED-WRONG` classes whose wrong row wants the same key that
took the line, are the two sides of that count test. Three variants were built
against master `0c2220ad` and each measured with `cljhalf.sh` on its own
whole-module decompile, all against a base decompile taken in the same worktree
at `class=2718 differing=247`.

| variant | rule | differing | gained | lost |
| --- | --- | --- | --- | --- |
| A | occurrence scanning is a token match, not `String.indexOf`'s substring match | 249 | 0 | 2 |
| B | A, plus atom keys admitted to the `seconds` channel | 256 | 3 | 12 |
| C | B, plus `SECOND` a sorted multiset -- placement count rather than distinct-line count | 295 | 1 | 49 |

**A is not free, and the direction of its cost is the surprise.** A token match
returns a subset of the substring matches, so it can only *raise* the number of
keys that occur once -- 469 firings in 309 classes that master refuses -- and
those 469 changed no verdict at all. What it cost was the other end: narrowing
the occurrence list breaks `spots.size() == all.size()` where a spurious
substring hit was making the counts agree, and
`cloiure/core$keep_indexed$fn__1$fn__1` and `cloiure/pprint$readable_character`
each lost a `seconds` pairing that way. Both were byte-identical before.

**B fails because an atom key's occurrences include its binding sites, and a
binding site carries no placement.** `cloiure/core$dedupe$fn__1$fn__1` is the
clean case: `rf` has four recorded lines, occurs four times as a token, and the
first of the four is the parameter vector `(fn [rf] ...)`, so the pairing is
shifted by one and every cut lands one form early -- the emitted text breaks
before the bare symbol in `[\nrf]` and `(\nrf)`. Ten of the twelve losses are
that exact shape, the arity-2 transducer closures of `dedupe`, `distinct`,
`drop`, `filter`, `keep`, `keep-indexed`, `pmap`, `take`, `take-nth` and
`take-while`. The three gains -- `core$destmap*$fn__3`, `$push1__1` and
`core$for$emit_bind__1` -- are the same mechanism landing right, and they are
cuts **inside** a `let` binding vector, so the obvious gate (exclude occurrences
inside `[...]`) removes the gains and keeps the losses. The rule is right about
one occurrence in five and nothing in the class file separates them.

**C is the worst of the three and its population was already known to be
unpayable.** Making `SECOND` a multiset lets a text placed twice at one line
pair with two occurrences, which is what `NOHIT-SECONDS` looks like from the
refusal side. Counted off the instrumented decompile before it was built, the
bracketed keys it reaches are **51 in 30 classes and exactly 1 of the 30 is in
the differing list**, so it could only lose; measured on top of B it lost 49.

**The instrumented census is the reusable part.** One whole-module decompile with
a print at every `hits()` key -- token-occurrence count, substring count,
`seconds` size, placement tally, line, bound -- is 24310 evaluations, and the
partition is in `doc/tables/2026-09-06-hits-seconds.md`. The two readings that
end the family: every reachable bucket is dominated by classes that are already
byte-identical (B's 585 keys are in 329 classes of which 59 differ, the
multiset's atom population 285 keys in 189 classes of which 28 differ), and the
3005 keys marked `ambiguous` there have an occurrence count that matches neither
the distinct-line count nor the placement count, so no counting rule can reach
them at all.

## The `dotimes` classes are not blocked on the double definition of `dotimes` (2026-09-06)

The stated prerequisite for the five `dotimes` classes was that `core.clj`
defines `dotimes` twice, so the emitted first definition carries no `n#` and the
second mints `n__1__auto__` where the reference has `n__2__auto__`, and that
resugaring the first definition's syntax quote is what has to happen first. That
is not what blocks these five. **All five are `LINES` classes** -- `javap -p -c
-constants` is identical between the round and the reference, so the gensym
names already agree -- and what differs is two `LineNumberTable` rows per class,
at opposite ends of the method.

`core$map$fn__2` is the whole argument. Its 16 rows agree with the reference
except pc 68, the `(long size)` init of the `dotimes` expansion's `let`
(reference 2754, ours 2752), and pc 116, its `(unchecked-inc i)` (reference
2754, ours 2755). The compiler attributes the whole expansion to the `dotimes`
form's own line, and the body it wraps sits between those two pcs and carries
2755 in both builds. A monotone cursor cannot return to 2754 after writing 2755,
so no cut, no floor and no clamp reaches this: only emitting `(dotimes [i size]
…)` where the source wrote it does. Same shape in
`core$map_indexed$mapi__1$fn__1`, `core$keep$fn__2`,
`core$keep_indexed$keepi__1$fn__1` and `core$make_array`, 11 rows in all.

## Refusing a branching statement in `flatten` turns wrong output into a placeholder (2026-09-06)

`CloiureBody.flatten` concatenates a statement's children's exprents and returns
`true` for an `IfStatement`, which is how `cloiure/core$min_key` and
`core$max_key` lose their `(if (<= kw kv) ...)` test and emit a single `recur`
built from the else arm -- wrong output, not a byte difference
(`doc/NOTES.md`, "`min-key` and `max-key` are wrong output").

The one-line fix that looks right is to enforce the contract `recurForm`'s own
failure message states, "recur that is not a sequence of stores":

```java
if (st.getStats().isEmpty() || !(st instanceof SequenceStatement)) {
    return false;
}
```

It refuses the site correctly and `min_key` then emits `:reason "recur that is
not a sequence of stores"` -- a placeholder, and the placeholder census is a gate
at 1. **A defect that is currently silent becomes a defect that is loud, and
neither is landable.** What the three classes it reaches want is for `value`'s
`recurBreak` path and `recurForm` to *render* a branching continue destination
as an `if` with a recur in each arm; the refusal is the first half of that and
is worth nothing alone. Cost: one standalone `javac` and one 3-class decompile.

**It is worth building anyway, as a census.** A whole-module decompile with the
refusal in place names every site the defect reaches, because each becomes a
placeholder carrying its class and method: exactly three, in `core$min_key`,
`core$max_key` and `core/VecSeq`. That is the cheapest way to get the radius of
a rule whose failure mode is silence.

## Peeling the leading statement out of a binding's initialiser so `hoisted` can lift (2026-09-07)

`cloiure/pprint/dispatch.clj`'s `pprint-ns` and `pprint-defn` emit `cf__2__auto__`'s
initialiser as `(do (#'cloiure.pprint/start-block …) (let [format_in__2__auto__ …]
(if …)))`, so `CloiureBody.hoisted` -- which only walks a `(let [` -- lifts
nothing, `above` stays empty and `sunkOperator` sinks `cf#` alone. The rewrite
`(let [B (do S V)] REST)` to `(do S (let [B V] REST))` is unconditionally
order-preserving, and a `sunkStatements` helper that peels `S`, re-runs `hoisted`
on `V` and re-runs `sunkOperator` is eleven lines and `shape ok`.

**It fires nowhere.** `hoisted` refuses the lift for a second reason:
`count(out, pairs.get(i)) > 0`, and `format_in__2__auto__` is minted again for
three more `formatter-out` calls further down the same body, so the name does
occur in the continuation. The guard cannot tell a later rebinding from a
capture and there is no cheap evidence that would. Over the 1337 classes of the
`cloiure.core` group and the 428 of `cloiure.pprint`, the emitted tree with and
without the helper is `diff -rq` identical. Deleted.

Anything aimed at those two classes -- `pprint$pprint_ns$fn__1` at 34 and
`pprint$pprint_defn$fn__1` at 18 -- has to answer why `cf#`'s initialiser
swallowed the preceding statement in the first place, which `pprint-ns-reference`
at `dispatch.clj:185` does not do from the same source shape.

## `destructured(body)` as the guard on a binding sink: 82 instructions worse than no rule (2026-09-07)

`CloiureBody.aliasSunk` must not walk into a destructuring chain --
`core_proxy.clj`'s `[mm considered]` is emitted as `vec__1`, `mm (nth vec__1 0
nil)`, `considered (nth vec__1 1 nil)`, and sinking `considered` splits the chain
`CloiureSugar` rebuilds the vector from, costing 4 classes of
`core$generate_proxy`. `sunk`'s own `destructured(body)` is the obvious guard and
it is too blunt: it scans the whole initialiser text for a `vec__`/`map__`/
`seq__`/`first__`/`p__` followed by a digit, which matches
`(fn [[_ ^Method meth]] …)` through the `p__N` of its own emitted parameter
destructuring. With it, `core$generate_proxy` reads **mass 534** against master's
452 and the unguarded 22 -- a correct-looking guard that makes the class worse
than leaving the rule out. `readsSpread`, which asks only whether a top-level
bare symbol of the initialiser is a destructuring temp, gives 316.

## The `with-lock` resugar at a fn-wrapped `try` loses 2 and gains 0 (2026-09-07)

`with-lock`'s expansion in expression position reaches the decompiler as
`(let [lockee__1__auto__ X] (do (.lock lockee) ((^{:once true} fn* [] (try B...
(finally (.unlock lockee)))))))` -- Clojure's compiler wraps a `try` in value
position in a once-fn and invokes it -- and the natural completion of
`CloiureSugar.withLock` is to unwrap that before matching the `try`. A helper
`invoked(Form)` that strips `((fn* [] X))` down to `X` does it in one line, and
the first version of it did not fire at all, because the `^{:once true}` metadata
is on the symbol `fn*` and not on the `(fn* ...)` form, so `isAtom` refused it
where `named` accepts it.

With that fixed it fires at the two sites the module has --
`core/server.clj:104` inside `start-server` and `:122` inside its `finally` --
and **`cljhalf.sh` goes `241 -> 243`, 0 gained and 2 lost**:
`cloiure/core/server$start_server$fn__2$fn__2` and
`cloiure/core/server$accept_connection$fn__2`, both byte-identical before.

The cause is the placement key, not the sugar. `out.shut` names the
`(.unlock lockee)` form so `rekey` asks `places` for its line, and inside
`start_server`'s own arity that text has no row -- the unlock lives in the nested
`$fn__2` classes -- so `lineOf` misses and `rekey` falls back to the earliest
line any kid carries, which is 120. The old text put the `((fn* [] ...))` on 122
because the wrapper had a key of its own; the new `(with-lock ...)` form has one
key for the whole thing and it resolves two lines early, so `$fn__2$fn__2`'s five
rows go 122 -> 120 with it. **A fold that replaces two placement keys with one
inherits whichever line the survivor resolves to**, and a nested class's rows are
not in the enclosing arity's `places`.

Reverted to the direct-`try` shape, which is `241`. The fn-wrapped population is
2 sites and both are inside classes that would have to be placed from the outer
arity's map; it wants a key that reaches the nested class's own rows, not a wider
gate.

## `withOpenValue` -- sinking a binding into a `with-open` in value position -- never fires (2026-09-07)

`cloiure/core.clj:7248` is the version-properties form and the one `with-open`
in the module the existing rule cannot see:

```
(let [version_stream INIT] (let [properties ((^{:once true} fn* [] (try B (finally (.close version_stream)))))] REST))
```

`withOpenValue` was written to fold that to `(let [properties (with-open
[version_stream INIT] B)] REST)` under the guard that `version_stream` occurs
nowhere in `REST`, delegating to `withOpen` for the match. It was built, it
compiles, `shape.sh` passes it, and a whole-module decompile produces **zero**
sites: `differing=241` before and after, the emitted text at 7248 byte-identical.

The reason is that `writeBootstrap` never runs `rewrite` on a top-level form that
is not a `def`. `bootstrapped` calls `CloiureSugar.defs`, and `defs` applies
`onceOrMulti` and nothing else -- no `rewrite`, no `quotes`, no `merged`. Every
macro resugar in `CloiureSugar` is therefore unreachable from that path, and
`core.clj`'s bare top-level forms are the population. `CloiureSugar.top` is the
pipeline that would reach them and it passes `null` for `avail`, which is wrong
inside the bootstrap unit where availability is the whole point; threading `avail`
through `top` is the shape of the fix and its radius is every non-`def` top of
`core.clj`. Removed rather than left as dead code.

## The `dotimes` resugar is blocked, and it is the emitted macro's gensym rather than the call sites (2026-09-07)

`doc/tables/2026-09-06-noblock-26.md` refuted the standing write-off by showing
all five `dotimes` classes are `LINES` -- `javap -p -c -constants` identical, and
`javap -l` says the `LocalVariableTable` agrees too, `n__1__auto__1` on both
sides of `core$map$fn__2`. That is right about the call sites and it does not
unblock the resugar, because writing `(dotimes [i size] ...)` back makes the
emitted file's own `dotimes` macro decide the name, and **the emitted file swaps
the two**.

`core.clj` defines `dotimes` twice, at 2714 and at 3315, and both compile to the
one class `cloiure/core$dotimes` with the second overwriting the first. In the
reference the reader gives the first definition's `n#` the name `n__1__auto__`
and the second's `n__2__auto__`; `map` at 2754 and `to-array-2d` at 2817 expand
under the first, `make-array`, `map-indexed`, `keep` and `keep-indexed` under the
second, and the emitted expansions carry those literal names and are right today.
The emitted *definitions* are not. The one at 2713 comes back as
`(def ^{...} dotimes (fn [&form &env bindings & body] ... (list 'n__2__auto__)
...))` -- an unresugared `seq`/`concat` chain with the gensym baked in as a
quoted symbol -- because `writeBootstrap` finds `cl == null` for it (`byName` has
one `core$dotimes` and `latest` gives it to the later top) and falls to
`def.value`, the plain expression rendering. The one at 3315 comes back as a
`defmacro` with a real `` `(cloiure.core/let [n# ...]) ``. So the emitted file
contains exactly one `n#`, at 3327, and it mints `n__1__auto__` where the
reference's second definition has `n__2__auto__`.

That single fact is the whole of `cloiure/core$dotimes`'s diff:
`40: ldc #199 // String n__2__auto__` against `n__1__auto__`, nothing else in
`javap -p -c -l -constants`. A `dotimes` resugar at the call sites would inherit
the swap and turn five `LINES` classes into five `LINES` + `LocalVariableTable`
classes -- no gain, and the `core$dotimes` class stays. The order is: make the
2713 rendering carry its own `n#` first, which closes `core$dotimes` on its own,
and only then resugar. Not built.

## The strict `flatten` (2026-09-06), resolved 2026-09-07

The refusal above was the right census and the wrong fix, and the entry stands
because the shape recurs: a guard that names a defect is not a guard that
closes it. `CloiureBody.recurBranch`/`recurPrefix` landed on 2026-09-07 and
render the branch instead -- `243 -> 241`, 2 gained and 0 lost, with the
placeholder census unmoved at 1. `flatten` itself is untouched: the branching
case is intercepted in `recurForm` before `flatten` is called, so nothing that
used to reach `flatten` reads differently.

**And the first shape of the intercept was inert, which cost a build.**
`recurBranch` written to refuse when the `IfStatement`'s head basic block has
live exprents fires at **none** of the three sites, because the head is where
`w = first(more)` and `kw = k(w)` live and the condition reads them. The head's
exprents are the `let` the old path was already emitting, and a rule that
refuses them refuses every site there is. A second `getenv`-gated print at each
of the four refusals is what said so, in one 6-second decompile.

## The two `dotimes` entries above, both resolved (2026-09-07)

"The `dotimes` classes are not blocked on the double definition of `dotimes`"
(2026-09-06) and "The `dotimes` resugar is blocked" (2026-09-07) are the same
question answered twice, and the second is right: the five classes are `LINES`
and their literal gensym names are already the reference's, *and* writing
`(dotimes [i n] ...)` back hands the naming to the emitted file's own macro,
which had no `n#` at its 2713 definition. Both are closed by
`CloiureWriter.backquoted` and `CloiureSugar.dotimes`, `238 -> 232`, 6 gained
and 0 lost; `doc/RULES.md` has the two rules and `doc/NOTES.md` the round.

The first entry's claim that "no cut, no floor and no clamp reaches this" stands
unchanged -- the fix is not a cut.

## `out.shut` is dead for any rewrite of a form that had a source span (2026-09-07)

`withOpen`, `withLock`, `doseq` and the first `dotimes` all end with
`out.shut = <the form whose line the new text should take>`, and `rekey`'s only
reader of `shut` is the `else if (f.folded && f.kids != null)` branch -- reached
only when the preceding `f.src != null && f.end > f.start` is false. Every
rewrite goes back through `rewrite`'s `folded(f, g)`, which calls `carry()`,
which fills the *original* form's span into the new one whenever it has none,
and `built()` sets none. So the branch does not run and the placement key comes
from renaming the original span's key instead.

The cost was one measured round: `dotimes` with `out.shut = test` and nothing
else reached `class=2718 differing=235` rather than `232`, because
`lineOf(test)` is -1 in any case -- the `let`, the `loop`, the `if`, the
`(long n)` and the body have no key at all, and only the
`(recur (unchecked-inc i))` carries the wanted line. Setting `out.src` to the
step's span is what places the new form. Anything that wants a rewrite's
placement to come from a specific sub-form has to say so with the span, not with
`shut`.

## Narrowing `peeled`'s `strandsRecur` to the loop variable's own binding (2026-09-07)

**`strandsRecur` in `peeled` is a resugarer guard, not a correctness one, and
narrowing it to the bindings the resugarer actually matches still costs a
class.** Peeling `(let [n I] (do A REST))` into `(do (let [n I] A) REST)` moves
no evaluation whatever `REST` contains, so the `recur` refusal exists only
because `CloiureSugar.doseq` requires `(let [x (.nth c i)] BODY)`,
`(let [g (chunk-first w)] ...)` and `(let [x (first w)] BODY)` to be
single-binding `let`s wrapping the whole body -- `doc/RULES.md`, "Close a `let`
at its recorded scope end, unless that strands a `recur`".

The candidate was `!(strandsRecur(rest) && loopVarInit(init))` with
`loopVarInit` testing those three initialiser heads. It is exactly what
`cloiure/pprint$write_initial_lines$fn__1` wants: three sequential
`(write-to-base ...)` calls in a `doseq` body, which the reference gives three
scopes at slot 10 and we nest at 10, 11, 12. With it the first of the three
peels and the `doseq` survives.

**It closes nothing and loses `cloiure/core$generate_class$fn__9`.**
`cljhalf.sh` `class=2718 differing=236 -> 237`, 0 gained and 1 lost, and the
instruction mass over the differing list goes **3601 -> 3735** -- so the classes
it touched moved *away*. Radius 5 files: `cloiure/core.clj`,
`cloiure/core_proxy.clj`, `cloiure/genclass.clj`,
`cloiure/pprint/pretty_writer.clj`, `cloiure/string.clj`. Reverted.

**And it would not have closed its own target anyway.** Two of the three
`w__1__auto__` scopes stay nested with the gate relaxed, because their step
record reads `contAt=null outside=false`: the tail is the `(if prefix ...)` the
loop's `recur` has been merged into, so it is not a recorded statement
continuation and `outside` has nothing to compare `lv.getEnd()` against. The
peel gate that blocks this class is `contAt`, not `strandsRecur`.

## `sunk` refusing a binding whose scope spans the method (2026-09-07)

**`cloiure/pprint$pprint` puts `with-pretty-writer`'s `base-writer#` inside a
`hash-map` argument where the reference spans the whole method --
`(4,208,2,base_writer__1__auto__1)` against `(16,46,2,...)` -- and `sunk` is not
what put it there.** The obvious gate is available and correct-looking: a local
whose `LocalVariableTable` end is the maximum in the table cannot have been
written inside any sub-form, since at least the enclosing call and the `areturn`
follow. `spansMethod(v)` is that test and it reports `true` for this very
binding.

**It is completely inert.** `above.length() == 0 && !this.spansMethod(v)` on
the `sunk` call produced a decompile `diff -rq`-identical to master's over all
45 emitted `.clj` -- `sunk` returns null at that site for its own reasons, and
at no other site in the module does a spanning local reach it.

The binding is inside the argument because that is where its *value* is used:
instrumented, `out` for `base_writer__1__auto__` is
`(let [new_writer__1__auto__ (not (pretty-writer? base_writer__1__auto__))] (if
new_writer__1__auto__ ...))`, the continuation of the sub-expression rather than
of the statement, and the `if` is the `hash-map` call's second argument.
`hoistedOut` is the machinery that lifts a `let` out of an argument and it only
looks at `parts.get(1)`, the **first** one; lifting from a later argument
reorders evaluation in general and needs the preceding arguments' bytecode
ranges to license it. **Attempted and landed on 2026-09-07**: the license is
that every earlier argument is an atom, and the class is at a two-line `javap`
delta. The entry above still stands as written -- `spansMethod` on the `sunk`
call is inert, and `sunk` is not what put the binding there.

## The one-occurrence `seconds` fallback taken as a solid hit (2026-09-07)

`hits()` drops a bracketed key whose occurrence count and recorded-line count
disagree. Letting the one-occurrence case fall through to the single-occurrence
path is the obvious repair and it is one character too generous: that path adds
the hit with `Boolean.TRUE`, so `cuts()` may put the position into `firm` and
`nail`, a firm cut lowers the monotone floor, and every soft cut below the floor
is removed. `cljhalf.sh` **229 -> 231, 1 gained and 3 lost** --
`cloiure/core$generate_proxy$gen_bridge__1` closed and
`core$generate_proxy$fn__2$fn__1`, `cloiure/main$main` and
`cloiure/pprint$realize_parameter` broke, all three byte-identical before it
fired. The radius was 7 files against the soft form's 2, and the extra five are
where the new firm cuts moved the floor.

The reading generalises: **a hit built from evidence weaker than the one the
solid path was written for must not be able to become `firm`.** The soft form,
`Boolean.FALSE`, is `229 -> 228`, 1 gained and 0 lost, and is the rule in
`doc/RULES.md`.

## `settled` as the longest non-decreasing subsequence rather than the best suffix (2026-09-07)

`settled` walks the distinct lines of a cut list in ascending order and returns
the first suffix -- every cut at or above that floor -- that rises. **One
trailing cut can therefore cost the whole list.** `core.clj`'s version `let` at
7248 is the visible case: 36 cuts, the last of them at position 1356 wanting
7264 after position 1317 wanted 7265, so every floor up to 7264 keeps that
inversion and only the floor 7265 rises, leaving exactly one cut. The form comes
out entirely on line 7248 and `core$fn__82` and `core$fn__82$fn__1` carry 15
wrong rows between them, the whole of the reachable `NOEMIT` stage.

Replacing the suffix search with a longest non-decreasing subsequence -- an
O(n^2) chain over the cuts in position order, which subsumes every rising suffix
-- is the obvious generalisation and it is not one. `cljhalf.sh` **223 -> 235,
0 gained and 12 lost**: `cloiure/core$reify__1` through `$reify__8`,
`cloiure/java/io$fn__20` and three more, every one byte-identical before it
fired. `settled` has two callers, the plain-`def` value path and
`writeBootstrap`'s second pass, and the eight `core$reify__N` are the first; a
longer chain there picks up cuts the suffix rule was right to throw away.
Reverted, and the `core$fn__82` pair stays open.

## A `kind != 0` guard on a map destructuring's bound form (2026-09-07)

**Requiring the bound form of a `(get gmap :k)` entry to be an atom refuses the
whole site when the source nested a vector inside the map.** `clojure.zip`'s
`{l :l [r & rnext :as rs] :r :as path}` binds a `[` form to `:r`, and the guard
-- written so that `local.atom` could be read for the `:keys` test and the `:or`
lookup -- left a `map__1` residue in `cloiure/zip.clj` where master had none.
The atom requirement belongs to the two things that need a symbol: `keyed`,
which asks whether the key names the local, and the `:or` arm, whose key has to
be a symbol. Everything else takes the bound form as it stands and writes it as
an explicit entry. Cost: one build and one decompile.

## Reading `mass.py` while the gate is running (2026-09-07)

`verify.sh` runs `make.sh`, whose first act is `rm -rf build/modules`, and
`mass.py` reads that directory as its reference build. The same comparison read
`classes=225 total-delta=10794` during the gate and `classes=225
total-delta=3411` after it with nothing changed in between, and the 3x looked
exactly like a rule that had made the tail much worse. Take mass before the gate
or after it, never beside it.

## Dropping an unreachable anchor from the monotone floor altogether (2026-09-07)

`Fn.cuts`'s floor is the least line of any anchor after the current cut, and an
anchor whose line an earlier anchor has already passed can never fire, so the
obvious rule is to compute the floor over the anchors that are *reachable* --
walk the cut list forward, keep an anchor only when its line is above every
anchor kept so far, and take the least of those that follow. That is strictly
more permissive than taking the nearest anchor's line and it is worse:
`cljhalf.sh` **219 -> 223, 6 gained and 10 lost**. Both are the same shape.
`cloiure/core$agent` has anchors at 215, 278 and 318, all line 2089, and a soft
cut at 256 wanting 2090; the nearest-anchor floor is 2089 and drops it, the
reachable-anchor floor is the *rising* 2090 at 350 and keeps it, so
`(or (:error-mode opts) ...)` opened on 2090 where the source has it on 2089 and
the two anchors at 2089 were skipped. A soft cut is only safe to keep when the
very next anchor is not going to want a lower line; anything further away is a
line the soft cut can still steal. The nearest-anchor form landed and is in
`doc/RULES.md`.

## A nested-descent filter on top of the nearest-anchor floor (2026-09-07)

The one class the nearest-anchor floor loses, `cloiure/core$filter_methods
$fn__1`, is `(concat ...)` at offset 130 recorded at line 29 with its own first
argument `(seq (.getDeclaredMethods c))` at offset 138 recorded at 28 -- a form
cannot begin after its own content, so 130's line is provably wrong and the
existing reach filter, which only removes a cut when a *`nailed`* cut inside its
reach has a lower line, does not see it. Widening that test to any inner cut,
as a second pass after the floor so it only sees what the floor left, costs
**219 -> 252, 9 gained and 42 lost** -- `cloiure/core$pr`, `core$sequence`,
`main$main`, `set$join`, `stacktrace$print_throwable` and 37 more, every one of
them byte-identical before it fired. This is the third measurement of the same
family: widening the reach filter from `nailed` to `hard` lost 33 for nothing,
and it loses more when the population it sees is larger. The recorded line of an
enclosing form being above its own content is real evidence and this is not the
place to spend it.

## Widening the nil-arm gate from the arm's own start to the gap before it (2026-09-07)

**`CloiureBody.nilArm` asks `nilAtArm`, which is
`rawNils().contains(arm.getStartEndRange().start)`, and the obvious widening
loses three classes and gains none.** `cloiure/instant$validated$fn__1` is the
site that motivates it: the reference writes the `verify` guard's discarded
`aconst_null; pop` at offset 487 and jumps to the join at 509, and the
decompiler's `then` statement is **509..568** -- the join, not the arm -- so the
narrow test refuses. `nilOpens`, "any raw nil-pop at an offset between the if
head's end and the arm's start", catches it.

Measured over the whole emitted tree, one decompile per namespace and one
`cljhalf.sh`: it changes `core_deftype.clj`, `instant.clj` and
`reflect/java.clj`, and `class=2718 differing=217 -> 220`.

| | |
| --- | --- |
| gained | **0** |
| lost | `reflect$field_descriptor__GT_class_symbol`, `reflect$internal_name__GT_class_symbol`, `reflect/java__init` |

**The loss is a resugarer it fires ahead of.** `java.clj`'s `internal-name` and
`field-descriptor->class-symbol` are written with a precondition map,
`{:pre [(string? d)]}`, which the emitter reproduces; the widened gate sees the
`assert`'s own nil-pop in the gap and rewrites the body to
`(do (assert (string? d)) …)` before the `:pre` resugarer runs. Same
instructions, longer text, three classes newly differing on the column tax.

The narrow `nilAtArm` is what landed. `instant$validated$fn__1` stays open and
its cause is now named: the arm the structuring hands `ifCore` is the join
rather than the arm the nil belongs to, so the fix is upstream of the gate.


## The `LocalVariableTable`'s end as a `sunk` gate (2026-09-07)

The entry's end offset says exactly where a `let` body stops, and for a `let` in
argument position -- `(f (let [x A] B))` against `(let [x A] (f B))`, which
compile to identical instructions -- it is the only evidence there is. Three
variants were built and measured on `genclass`, whose `the-array-class` and
`asm-type` are one of each shape:

- **Replacing `sunk`'s `stackAfter(as) <= 0` term with the table's verdict.**
  Byte-identical output against the control. `sunk` never reaches these
  candidates: instrumented, both report `start=0`, so the innermost sub-form
  covering every occurrence of the name is the whole of `out` and there is
  nowhere to sink to. The `or` expansion's own `let` is still outside the call
  when `sunk` runs; `CloiureSugar` folds it into `(or ..)` only afterwards.
- **Additionally refusing a sink the table contradicts.** Also byte-identical,
  for the same reason.
- **Applying the table's verdict *over* the existing vetoes.** Wrong output:
  it bypasses `destructured(body)`, and `(map #(let [[m p] (key %)] {m [p]}) ..)`
  in `generate-interface` came back as the raw `(let [vec__1 (key %)] (let [m
  (nth vec__1 0 nil)] ..))` chain -- the documented cost of sinking a link of a
  destructuring chain.

`stackAfter` is blind here in a way worth remembering: at the `astore` of
`(f (let [x A] B))` with `f` static and one argument, nothing is on the stack, so
the depth is 0 for the sunk shape as well as the unsunk one.

## Replacing `recordSplits`'s run keys rather than adding to them (2026-09-07)

The split key must name the binding that encloses the inner `let`, not the outer
run's last binding. Emitting the corrected key **instead of** the run key costs
five classes: `core$emit_defrecord`'s `(letfn [(irecord ..) (eqhash ..) ..])`
comes back a plain `let`, because `CloiureBody.letfnAt` requires the binding
vector to begin at the first `letfn` name and a binding the run key had split off
merges in ahead of it. `219 -> 222`, five `core$emit_defrecord$*__1` lost against
two gained. The union of both key sets is `219 -> 217` with nothing lost.

## Attributing a Cloiure emitter change with a single-namespace decompile (2026-09-07)

**A one-namespace decompile can reproduce the module's own file byte for byte at
master and take a different path under the change.** `test/.../ns.sh` -- copy
`cloiure/<ns>__init.class` and `cloiure/<ns>$*.class` into a directory and
decompile it with the module as `-e=` context -- gives `cloiure/instant.clj`
identical to the module round's at master. With only the `trailing` rule of
"A `binding`'s empty `let` hides the merge behind it" applied, the isolated
decompile merges `dim-norm`/`dim-leap` in `instant$fn__2` and the **module**
decompile does not: the merge in the module comes from the `Def` plumbing rule
instead. Two hours went into reconciling an instrumented print that fired **0
times** in `CloiureSugar.mark` with an output that had visibly changed; the
answer was that the isolated run reaches the form through a different writer path
than the module run does.

`cloiure/pprint` does not reproduce in isolation at all -- `render-clauses` comes
back `render_clauses`, the qualification changes with it and the sub-files land
at `cloiure/` instead of `cloiure/pprint/` -- while the `let`/`do` shape of each
body is identical, which is what makes it usable for reading an instrumented
decision and useless for a verdict.

**Use the isolated decompile to read a decision, the module decompile to
attribute a close.** `./test/cljhalf.sh` over a module decompile is four minutes
of AOT on top of the decompile and it is the only thing that says which rule did
what.

## `andOr` is not the site of `core$derive`'s over-merged `let` (2026-09-07)

The round writes `(let [tp .. td .. ta .. tf .. or__1__auto__ ..] (if
or__1__auto__ or__1__auto__ h))` where `core.clj:5776-5793` writes a four-binding
`let` with the `or` expansion nested inside it, and `SPLITS` carries the right
key, `tf or__1__auto__`. A `getenv`-gated print at `CloiureSugar.andOr`'s
decision records **332 decisions over `cloiure.core` and none** with that body,
because the print sits after `andOr`'s own `isLet(f)` guard and `isLet` wants a
two-element binding vector -- the vector already has five by the time
`CloiureSugar` reads the text. `CloiureBody.hoisted`'s `above` accumulator is the
obvious builder of a multi-pair vector and is not it either: a print at the one
site that consumes `above` fires **0 times** over the same decompile. So the
merge is neither `mark`, `merged`, `andOr` nor `hoisted`, and `SPLITS` cannot
reach it. The class also carries a wrong `LineNumberTable` row at pc 755,
`line 5784` against `line 5792`.

## The rest of `FILTERED` after the live-anchor floor: 14 rows that are not a filter question (2026-09-07)

`why.py` attributes every reachable `FILTERED` row with a candidate cut to one
of `Fn.cuts`'s three post-sort passes, and at `differing=212` **all 32 are the
monotone floor** -- none the reach filter, none the column back-propagation.
Eighteen of them are the live-anchor rule that landed. The other **14, in 6
classes, cannot be reached by any change to the filters**, and the reason is
worth stating before someone widens the floor again.

`core$ctor_sigs$iter__1__1$fn__1`, its nested `$fn__1`,
`core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1`, its nested `$fn__1`,
`core$for$emit_bind__1` and `pprint$format_logical_block$fn__1`. In each the
blocking anchor's line ties with or rises above every anchor before it, so it is
reachable and the floor it sets is real. `ctor_sigs` is the clearest: the whole
`for` is one emitted line 60 and the expansion writes line-60 anchors at offsets
662, 687 and 952, *after* the offsets 395 and 500 that want 61 and 62. The
anchor is where the emitter put it and the line it carries is correct; the cut
that wants the higher line is unreachable in the emitted **text**. `mono.py`
calls these rows reachable because the reference `LineNumberTable` is forward at
their pcs, and that is the one place the table measure and the text disagree:
**reachability in the reference table does not imply reachability in the text a
`for` expansion produces.** Any rule here changes what the expansion emits.

Removing or lowering the blocking anchor is the clamp, measured twice at
`+10/-243` and `+4/-19`, and the nested-descent filter, measured three times,
most recently at `+9/-42`.

## `nilJoined` ahead of the `{:pre [...]}` resugarer, a third time (2026-09-07)

**Widening the `ifCore` nil-arm gate to the elided arm's `goto` costs three
classes and gains none unless it declines an `AssertionError` throw**, and the
reason is not that the widening is wrong. `cloiure/reflect$field_descriptor
__GT_class_symbol` and `$internal_name__GT_class_symbol` are byte identical with
the gate refused, because `CloiureSugar.assertion` reads
`(if (string? d) TAIL (throw (java.lang.AssertionError. …)))` out of the form
tree and writes `(do (assert (string? d)) TAIL)` as a **`made`** `do`, which is
exactly what `conditions` needs to lift into `{:pre [(string? d)]}`. Producing
the `do` in `ifCore` gives `conditions` a `do` it parsed rather than one it
built, `f.made` is false, and the `{:pre}` map is lost. `cljhalf.sh` went
`212 -> 214`, mass `3213 -> 3263`: the two target classes fell 4 -> 0 and 2 -> 0
in instruction delta, `cloiure/reflect/java__init` rose **0 -> 120** on the
column tax of the longer text, and the two `reflect` classes plus that `__init`
were the three lost. This is the same collision the brief recorded for widening
`nilAtArm` to the gap before the arm, reached from a different direction; the
`AssertionError` guard is what makes the rule cost nothing.

**Narrowing it to the sites the later `nilArm` fallback cannot reach is
completely inert.** `this.nilJoined(armed) && (ct.merge != null || ce.merge !=
null || ct.reached || ce.reached)` changes not one byte of
`cloiure/reflect/java.clj`, `cloiure/instant.clj` or `cloiure/core_deftype.clj`:
every site the widening reaches has both merges null and neither arm reached, so
the condition is false at all of them. The two gaining sites are ones `nilArm`
*declines* rather than ones it never sees -- it asks `nilAtArm` of the other arm
and gets the same false the gate got.

## Gating the `for` matcher on the `^{:once true}` of the lazy-seq thunk (2026-09-07)

The emitted text of a `for` expansion carries `(cloiure.lang.LazySeq.
(^{:once true} fn* [] ...))`, so the first shape of `CloiureSugar.lazyLoop`
required `thunk.pre` to contain `:once true`. It folded **0 of 10 sites**. The
metadata is attached after `rewrite` -- `pushTags` runs later in `arity` -- so at
rewrite time the thunk's `pre` is empty. A `getenv`-gated print of
`kind/pre/mark/kids.size()/head` at that one guard, over a seven-class isolated
decompile of `cloiure/pprint$unzip_map` with the module as `-e=`, said so in five
seconds; the enclosing `(cloiure.lang.LazySeq. X)` already pins the thunk, so the
check was dropped rather than moved.

**Anything a matcher reads that the writer adds after `rewrite` is invisible to
it.** `^{:once true}`, the `^cloiure.lang.Indexed` hint on `.nth`'s receiver
(which *is* present at rewrite time, and is why `named` rather than `isAtom` is
the right test there) and the `__auto__` occurrence counters are all on that
boundary. Print the node; do not reason from the emitted text.

## Widening the `for` matcher to the auto-gensym stem: +0 / -4 (2026-09-07)

**`deauto` runs after `rewrite`, so a second `for` in one arity binds
`iter__1__auto__2` and `autoNamed` -- which demands the bare `__auto__` ending --
refuses it.** With the literal check the rule folds **7 of 10** sites and leaves
`cloiure/pprint/utilities.clj`'s two `unzip-map` iterators and
`core_proxy.clj`'s `generate-proxy` expanded. `autoLocal`, asking the same
question of `autoStem(name)` at the four `__auto__` gates (`iter`, `size`,
`iterys`, `fs`) and replacing the `print()` equality of the two bound patterns
with `twin`, folds all 10.

It is worse. `class=2718 differing=203 -> 207`, **0 gained and 4 lost**:
`cloiure/pprint$unzip_map` and the three classes of its **second** iterator,
`$iter__2__1`, `$iter__2__1$fn__1` and `$iter__2__1$fn__1$fn__1`, all of which
were byte-identical while the expansion stood. `generate-proxy`'s two, the pair
this widening was built to reach, did **not** gain. Two `for` forms in one
top-level form are two `(gensym "iter__")` sites that the written-out expansion
did not have, and the second one is where the emitted file and the reference stop
agreeing.

The narrow rule is the one that landed. Anything that folds a *second* `for` in
the same top-level form has to be priced against the first one's classes, not
only against the ones it means to fix.

## Nesting `core_proxy.clj`'s `for` before the scope above it closes: 316 -> 366 (2026-09-07)

`cloiure/core$generate_proxy` emits `core_proxy.clj:229`'s `for` flat --
`(let [iter__1__auto__ F ifaces_meths (into1 {} (iter__1__auto__ interfaces))]
..)` against the source's `ifaces-meths (into1 {} (for ..))` -- and the obvious
hand patch is to write the source's shape and price it. It is **worse than the
unpatched emission**: `cljone.sh` `316 -> 366`.

The reason is that the class's first divergence is 868 bytes earlier. Ours is
twelve slots high from pc 1589 onward because the `(let [[mm considered] ..)` is
nested inside the last of `core_proxy.clj:171-199`'s statement `let` blocks, and
moving a store across a divergence like that adds to it. With the peel in place
the very same patch is `cljone.sh` **delta 0**.

**Price a shape patch against the class's first divergence, not against the
construct the source reads differently.** `javap -p -c -constants` over both
builds, diffed, names it in one line.

## The containment gate on `aliasSunk` without the pair keying: 296 -> 304 (2026-09-07)

Refusing a sink whose `LocalVariableTable` scope outlives the binding it would
nest inside is correct and, alone, a regression on the class it was derived from.
With `ifaces_meths` correctly refused, `iter__1__auto__`'s own sink is then
refused too -- `letSlots.get("ifaces_meths")` is the innermost of the method's
three `ifaces_meths` rows, slot 33 against the sinking binding's 31, so
`where > slot` fires -- and it opens a `let` of its own at a slot the reference
does not have. `cljone.sh` `296 -> 304`. The two changes are one commit.

## The bare-`nil` skip needs both recur guards, and each alone is a regression (2026-09-07)

`CloiureBody.bareNil`'s `skip = 1` (`doc/RULES.md`, "The `if`'s own `nil` arm is
a sibling statement") was measured in four states, each a whole-module decompile
of `alliin.cloiure` plus `cljhalf.sh`. The two guards that survived are not
alternatives.

| state | gate | radius | placeholders | AOT | `differing=` |
| --- | --- | ---: | ---: | --- | ---: |
| A | bare `nil` only | 10 files | 0 | **fails** `core.clj:2819` | -- |
| B | plus `!reaches(then, nil)` and `els` reaches it | 10 files | 1 | **fails** `core.clj:2819` | -- |
| C | plus `!armsRecur(then, els)` | 8 files | 1 | **fails** `core.clj:2819` | -- |
| D | `loopsBack` instead of `armsRecur` | 8 files | **9** | fails `core_print.clj:407` | -- |
| E | both | 8 files | 0 | clean | **203** from 205 |

**A, B and C die in `cloiure/core$filter$fn__2` and they die the same way.** The
`dotimes` inside `filter`'s chunked branch is `(when (pred v) (chunk-append b
v))` with the loop's `recur` after it; skipping the `nil` makes `fallTo` null,
the arm's break edge then folds the `recur` into the arm, and the emission is
`(do (if (pred v) (do (chunk-append b v) (recur …)) nil) (recur …))` -- a `recur`
in non-tail position, which is a hard AOT error rather than a silent wrong
answer. `armsRecur` does not see it: the back edge is at 142 and the arms span
119..135, so `at >= low && at <= high` is false. `loopsBack(nil.end, is.start)`
does -- the `goto 71` at 142 is at or after the `nil`'s end of 136 and lands at
or before the `if` at 79.

**C also leaves `cloiure/core$add_annotations` a placeholder**, from the same
cause reached through `strandsRecur`'s `fail` rather than through the AOT.

**D, which drops `armsRecur`, costs eight placeholders in
`cloiure/pprint/dispatch.clj`** -- `pprint_binding_form`, `pprint_cond`,
`pprint_condp`, `pprint_map`, `pprint_set`, `pprint_simple_code_list`,
`pprint_simple_list` and `pprint_vector` -- and a `core_print.clj:407` AOT
failure. So `loopsBack` is not a strictly wider `armsRecur`: the two refuse
different sites and the rule wants the conjunction.

**`main$repl_opt` is not in this family at all.** An instrumented decompile of
the `cloiure/main` group finds **no site** in `repl_opt` where
`bareNil(stats.get(i + 1))` holds, so the brief's "it passes the gate already"
names the guard cut's `nilGuard`, not this one. Its `aconst_null; goto <end>`
against the reference's `aconst_null; pop; goto <rest>` is the arm-continuation
question and stays open.

## `mass.py` reads `build/modules` live, so a rebuild under it invents a front (2026-09-07)

Run while `make.sh` was between its two stages, `test/classify/mass.py` reported
`classes=203 total-delta=30131` with `cloiure/pprint/cl_format__init` at 13896,
`pretty_writer__init` at 4897 and `repl__init` at 2964 -- three `META` classes
that had been at 80 and below a minute earlier, in files the change had not
touched. Stage two had not yet written those AOT classes back, so `javap` on the
reference side returned nothing and every instruction counted as missing. Re-run
on the settled build the same inputs give **2428**. The reference side of
`mass.py`, `cljone.sh` and `cljhalf.sh` is `build/modules/alliin.cloiure` on
disk; never read one while a build is in flight, and a `META` family appearing
where the radius says nothing changed is the signature.

**Lifting every atom-keyed placement onto its innermost enclosing `(` costs 71
classes and gains none.** The mechanism is right -- a `ConstantExpr`,
`VectorExpr`, `VarExpr` or `RecurExpr` emits no `LineNumberTable` row, so the
line read at its offsets belongs to an enclosing form -- and the unrestricted
form of it reads `class=2718 differing=205 -> 276`, 0 gained and **71 lost**,
including `core$lift_ns` itself: `[ns kvs]` at 257 lifts onto the same block's
`(when-let` and destroys the ordering the `[]` lift was meant to fix. Restricted
to a `let`/`loop` binding vector but taking the **max** of the atoms it still
loses, `205 -> 206`, 1 gained and 2 lost, the two being
`core$emit_protocol$fn__2` and its nested `resolve_class_symbol__1`, whose
binding vector carries four atom-keyed placements running to
`core_deftype.clj:673`. Only the host's own line being **inherited** -- equal to
the recorded line of the form that encloses it -- separates the case that lifts
from the case that must not, and with that gate and the least atom line the rule
is `205 -> 204`, 1 gained and 0 lost.

## `nilSplit` refusing when the arm is the whole of `fallTo` (2026-09-07)

**The natural bound makes the rule inert and the reason is `armTail`, not the
statement tree.** Splitting a `when`'s continuation at the `nil` arm's own
`goto` destination reads as "count the live exprents of `fallTo` that start
before it and require one left over", so `n >= es.size()` looks like a
correctness guard. It refuses at the only site the rule has:
`cloiure/main$repl_opt`'s `fallTo` is a `BasicBlockStatement` with **one**
exprent -- the `println` -- while `cut` is
`(do (println ...) (do (repl ...) (do (prn) (System/exit 0))))`, because
`armTail` takes its second path when the non-falling arm merges and appends
`this.fallRest`, the *enclosing* frame's continuation, to what `seq` renders over
`stats`. So the arm is the whole of `fallTo` and the tail is entirely outside it.
The boundary check that works is `fall.end == dest` when `n == es.size()` and
`firstOffset(es.get(n)) == dest` otherwise. Instrumented, the refusal printed
`dest=87 fall=BasicBlockStatement ex=1 live=1 sub=0` and the emitted `main.clj`
was byte-identical to master's.

## `doPeel`'s loop guard, written the way it reads (2026-09-07)

`for (...) { if (bad) return null; List<String> parts = ...; if (worse) return
null; head = ...; rest = ...; }` comes back from `shape.sh` as
`if (bad) { return null; } else { ... c++; continue; }` inside a `for (int c = 0;
c < n;)`. Folding the two guards into one condition over a `parts` that is
`null` when the text is not a `(do A B)` is the shape the decompiler emits, and
it costs nothing. This is the same tax `doc/NOTES.md` records for a helper
written with an early `return` followed by statements, paid a fifth time.

## `CloiureSugar.locals` is a per-file gate, not a per-namespace one (2026-09-07)

`macroNames(CloiureNs.tops(unit))` looks like it collects the macros a
namespace defines, and it collects the macros the **file** defines:
`CloiureUnit.of` keys on `CloiureNames.unitPath(cl)`, which is the class's
`SourceFile`, so `cloiure.pprint` is seven units and `cloiure.core` is six.
A rule gated on `LOCAL.get().contains("pprint-logical-block")` is therefore
inert at every one of the macro's 18 call sites, because they are in
`dispatch.clj` and `cl_format.clj` and the `defmacro` is in `pprint_base.clj`.
It cost a full build, a whole-module decompile and a `diff -rq` that reported 0
files -- which reads exactly like a matcher that does not match.

`with-lock` reads as the precedent and is not one: it is defined and used in the
same `core/server.clj`. The general gate is
`CloiureSugar.where(unit.namespace)` -- `CloiureUnit.namespace` is the demunged
namespace and is one string across all the files of a namespace.

**`ThreadLocal.withInitial(() -> "")` as a field initialiser is not a shape the
decompiler emits.** It comes back as a `static {}` block, where the
`ThreadLocal.withInitial(HashSet::new)` beside it -- a method reference, not a
lambda -- stays inline. `shape.sh` says so in three seconds; the same fact costs
a build and a round if it reaches `iterate.sh`.

## Placing every expression-level conditional at its own first offset (2026-09-07)

The rule above -- an `if` opens on the row at its first bytecode offset, because
`IfExpr.doEmit` writes `visitLineNumber` before the test -- is only sound when
the test writes no row of its own. Applied to **every** ternary it costs
`200 -> 219`, **2 gained and 21 lost**, measured on a whole-module decompile of
this worktree's own build with `cljhalf.sh`.

The losses name the reason. `cloiure/core$ns_publics$fn__1` is `(and (instance?
cloiure.lang.Var v) (= ns (.ns v)) (.isPublic v))` over `core.clj:4202-4204`;
the inner `(and (= ns (.ns v)) (.isPublic v))` is syntax-quoted and carries the
outer form's line 4202, while its test `(= ns (.ns v))` is an
`InstanceMethodExpr` that writes **4203 at the same mark**. `lineAt` then
answers 4203 for the composite's first offset, the `and` was cut to 4203, and
`(.isPublic v)` lost the 4204 it had. The same shape took `core$_EQ_`,
`core$_LT_`, `core$_LE_`, `core$_GT_`, `core$_GE_` and `core$_EQ__EQ_` -- all
six variadic comparison arities, whose `(if (next more) (recur ...) (Util/equiv
y (first more)))` has an `InvokeExpr` test -- plus `core$await_for`,
`core$bytes_QMARK_`, `core$isa_QMARK_`, `core$is_annotation_QMARK_`,
`core$is_runtime_annotation_QMARK_`, `core$generate_proxy$fn__2$fn__1`,
`core$non_private_methods$not_overridable_QMARK___1`, `java/io$make_parents`,
`main$stack_element_str`, `repl$stack_element_str`, `pprint$integral_QMARK_`,
`pprint$write_out`, `reflect/AsmReflector$fn__1` and `test$are`.

**Restricting it to `connective`'s `held instanceof VarExprent` branch alone is
inert**: `200 -> 200`, 0 gained and 0 lost, radius one file. It fixes
`cloiure/core/VecSeq`'s two wrong rows -- `equiv` and `equals` come back with
the reference's exact `LineNumberTable` -- and the class still differs, because
`more` and `chunkedMore` each lack a row the reference has at pc 32, which is a
`ROWCOUNT` cause and not a placement one. The `INSTANCEOF` and `ConstExprent`
arms of `rowless` are what make the rule worth landing.

### `nilAtArm` is not available as the second gate on the bare-`recur` split (2026-09-07)

**The obvious second condition on the `splitRecur` widening is that the arm
rendering as a bare `(recur ...)` really was a `nil` in the source, and the
class file does carry that fact -- at an offset `nilAtArm` does not read.**
`cloiure/core$filter$fn__2`'s reference has `130: goto 136; 133: pop; 134:
aconst_null; 135: pop; 136: <increment>`, so `rawNils` holds 134; the arm's
`Statement` starts at **133**, the `pop` of the `ifnull` path, and
`nilAtArm(els)` tests `start` alone. Instrumented at the call site over all 78
groups, `nilAtArm` is **0 at all 7 candidate sites** and `nilJoined` too -- there
is no `goto` after the pair, because 135 falls into 136. The gate that works is
`!armsRecur(then, els)`, which is a fact about the arms' bytecode range rather
than about one offset in it.

**And the rule the gate was for is itself a dead end: `class=2718
differing=190` to 195, 0 gained and 5 lost.** `armsRecur` was the gate that
shipped and it is not enough. Of the five sites it keeps, two improve
(`core$filter$fn__2` 9 units of mass to 0, `pprint$pprint_ns_reference$fn__1`
42 to 26) and **three are `doseq` and regress** --
`pprint$write_initial_lines$fn__1` 18 to 30 and `test$test_vars$fn__1` and
`$fn__2` from 0 to 16 each, dragging `test$test_vars` and its four nested `fn`
classes from identical into differing. The cause is not the bytecode:
`CloiureSugar` matches the `doseq` expansion as a **whole form**, and a `do`
that `ifCore` *made* rather than *parsed* is not that form, so the resugaring is
refused and the raw chunked `loop` is written out. This is the third time that
sentence has been paid for -- the unguarded `nilJoined` lost 3 for the same
reason. Neither of the two right sites closes a class, so a `doseq`-aware gate
would buy 0 on `differing=`.

**The general form of the mistake is worth keeping.** Three of the four `nil`
finders in `CloiureBody` (`nilAtArm`, `nilJoined`, `bareNil`) key on a
`Statement`'s **`start`**, and Clojure's truthy idiom puts a one-byte `pop`
block in front of the arm whenever the test went through `ifnull` rather than
`if_acmpeq`. Before reaching for one of them, check whether the `aconst_null`
you are looking for is at `start` or at `start + 1`.

## The `2026-09-07-lines-owned-12` table read at face value at a later base (2026-09-07)

**Four of its twelve rows had closed between `differing=200` and `differing=190`
and the table still names them as the largest sub-family.** `core$fn`,
`core$fn$psig__1`, `core$assert_valid_fdecl$fn__1` and `pprint$justify_clauses`
are listed as "the `if`'s placement key was recorded before `^java.lang.String`
was added to both arms". At 190 the first two are a constant-pool difference with
their `LineNumberTable` already right, and `pprint$justify_clauses` is not the
tag family at all -- `cl_format.clj` contains no such composite and is outside
the radius of the fix. Only `core$fn`'s and `psig__1`'s and
`assert_valid_fdecl`'s *rows* were still wrong, and closing all three moved
`differing=` by 0.

The table is not wrong; it is dated. **Re-derive a per-class verdict against your
own base before pricing a rule off a table**, and read the row's own probe rather
than the table's summary sentence -- the summary is one agent's grouping and the
probe is the measurement.

## `javap -l` as the line-table half of a partition (2026-09-07)

`javap -l` without `-c` prints `bad combination of options: -l without -c, line
number and local variable tables will not be printed` and then the member
signatures. Comparing two of those outputs compares two stubs. A partition of
the 190 built on it reported the constant pool as two thirds of the clj front and
the line front as 28 classes; with `-c -l -constants` the same 190 are 63 CODE,
104 LINESONLY, 12 POOLIDX and 10 POOLONLY. The warning is on stdout, so it does
not even change the exit status.

## Sinking a `let` to its `LocalVariableTable` range inside `CloiureBody.sunk` (2026-09-07)

`doc/OPEN-THREADS.md` specified the rule as stopping `sunk`'s `covering` descent
at the smallest sub-form whose bytecode range covers the row, instead of at the
innermost sub-form holding every textual occurrence of the name. **It is inert,
and the flagship case never reaches the descent at all.**

Instrumented over an isolated decompile of `cloiure/core`'s 1334 classes, with
the bytecode end of each descent level compared against the row's end: `sunk` is
called with `start > 0` at **482** sites, the row's end matches a level at
**4**, and at all 4 the match is the innermost level -- so the depth the rule
would choose is the depth `sunk` already chooses, at every site. `sunk` itself
fires at **5** distinct sites in the whole namespace, three of them
`iter__1__auto__`, which is the same picture `doc/DEAD-ENDS.md` already records
for `cloiure/pprint`.

`cloiure/core$the_array_class` reports `start=0`, and the reason is the shape of
`out` rather than the descent: the `or` expansion's own binding is a **sibling**
of `cn`'s, so `out` is

```
(let [or__1__auto__ (cloiure.lang.Compiler/primClass ^cloiure.lang.Symbol (symbol cn))]
  (cloiure.lang.RT/classForName (… buildArrayClassDescriptor
    (if (if or__1__auto__ or__1__auto__ (some #{\.} cn)) sym (symbol (str "java.lang." cn) (name sym))))))
```

and an occurrence of `cn` sits outside every candidate sub-form. Wrapping the
`let` around `buildArrayClassDescriptor` there leaves `cn` unbound in the
`or__1__auto__` init and stops `CloiureSugar` matching the `or` pattern at all.
**The sink is only available after the sugar folds the `or` back in**, which is
why the rule that landed is `CloiureSugar.sunkScope` and not a change to `sunk`.

## An exact bytecode span for a sunk argument (2026-09-07)

`InvocationExprent.getBytecodeRange` does recurse into its parameters, so the
obvious form of the rule is to look for the sub-form whose span equals the row
exactly. It finds the target at **0** sites. The decompiler has already sunk the
call's argument into a stack temp, so the parameter the invocation holds is a
`VarExprent` covering the `aload`: `(cloiure.lang.RT/classForName …)` reports
`85..97` where its argument's own code is `5..90`, and
`(cloiure.lang.Compiler$HostExpr/buildArrayClassDescriptor …)` reports the
`{-1, -1}` ambiguity sentinel. The union over the `Form` subtree is what
recovers the range -- `5..88` against a row of `[5, 91)` -- and the rule has to
be a containment test rather than an equality one.

## The outermost fitting form, with no test that it reaches the row's tail (2026-09-07)

`fitting` takes the outermost sub-form whose union starts at the row's start and
ends inside it, which is right only when nothing else of the row's code is left
outside. `cloiure/main$eval_opt` is the counter-case: `value`'s row is
`[122, 228)`, `main.clj:490` writes `(let [value (eval input)] (when-not (nil?
value) (prn value)) (recur …))`, and the outermost form whose union fits is the
`(if (nil? value) nil (prn value))` alone -- the `recur` block's own union is not
inside the row, so it does not compete. The emission became `(do (let [value
(eval input)] (if (nil? value) nil (prn value))) …)` and cost exactly that
class: **190 -> 190, one gained and one lost.**

`reach`, the maximum end over sub-forms lying wholly inside the row, does **not**
see it, for the same reason -- it was built, measured and produced the identical
wrong file. `union(target)[1] + 5 >= row[1]` does see it, and 5 is the bound the
sentinel forces: when the target's own span is ambiguous the union stops at its
last operand and misses its own opcode, which is at most five bytes.

## A debug print inside `CloiureSugar.arity` is a behaviour change (2026-09-07)

`arity` and `lets` both wrap their whole rewrite in `catch (RuntimeException |
StackOverflowError t) { return null; }`, and a null return means the body is
emitted **unsugared**. A `getenv`-gated funnel print that dereferenced
`union(body)` therefore NPE'd on every body with no recorded span and silently
took the sugaring off it. The cost was a full module decompile read wrong:
**eight** emitted files differed from the base where the rule's real radius is
one, and `cloiure/test.clj`'s `assert-predicate` came back as the raw `(seq
(concat (list 'cloiure.core/let) …))` syntax-quote expansion. Instrument outside
the `try`, or with a print that cannot throw.

## `StaticInvokeExpr` does not emit a `LineNumberTable` row, whatever the brief said (2026-09-07)

A brief circulating on 2026-09-07 listed the ten `Expr` types Clojure writes a
row from and added "direct linking adds `StaticInvokeExpr`". It does not.
`grep -n visitLineNumber cloiure/lang/Compiler.java`, joined to the enclosing
class declaration, is `InstanceFieldExpr`, `StaticFieldExpr`,
`InstanceMethodExpr`, `StaticMethodExpr`, `IfExpr`, `KeywordInvokeExpr`,
`InvokeExpr`, `ObjExpr`, `CaseExpr` and the three `*Method` loop labels --
`StaticInvokeExpr` appears nowhere in it. Reading it the other way inverts the
whole rowless-call family: a direct-linked call is the *reason* a row is
inherited, not a source of one, and `lineOf` on such an exprent reads the line at
its `invokestatic`, which is its **last argument's**.

## The `head` case at offset 0 widened for a non-`exact` key, priced without building it (2026-09-07)

`Fn.cuts` admits a cut at offset 0 only through `head && e.getKey() == 0 &&
hard.contains(0)`, and `core$load_lib`'s twelve wrong rows are the standing
example of a key that wants offset 0 and is `hard=0`. Dropping the `hard`
requirement does not close the class. The reference has **13** rows at
`core.clj:6047` and **4** at 6044; our text is `(let [lib (do (throw-if ...) (if
prefix ...))] ...)` opened at 6044, so cutting at offset 0 to 6047 moves the
`throw-if` with it and trades 12 wrong rows for 4. The class is the binding sink
(`sunk`/`hoisted`/`peeled`), not a cut question, and the same arithmetic holds for
any other body whose first form was sunk into a `let` binding.

## `core$deref_as_map`: suppressing the map cut, and suppressing the `firm` climb (2026-09-07)

`{:status (cond (or ex (and ...)) ...)}` wants `core_print.clj:445` for the
`cond` and gets 446. Two obvious repairs both make it worse, and the dump says so
before either is built. `raw` holds `{`=445, `(cond`=446 and the `(cond ...)`
key's own recorded line is **447**; the 446 is the `(or ...)`'s exact placement
lifted onto the `(cond` position by the `firm` climb. Suppress the `{` cut and
the `cond` still fires at 446. Suppress the climb and the `cond` fires at
**447**, one line worse and two rows further out. The 447 is `lineSpanning` of
the `if` statement's head exprent, which after `CloiureSugar` folds the `or` out
of its preceding `let` begins at the `or`'s **second** operand -- the same defect
`doc/DEAD-ENDS.md`'s "Clamping a cut to the sub-form that opens within five
characters of it" names in `core$partition_by$fn__1$fn__1`, and the same reason
that clamp gained 4 and lost 19.

## Appending the trailing read at the `let`-opening site is inert, radius 0 (2026-09-07)

**The right finding with the wrong hook.** A local whose reads carry no clearing
store had a later reference that emitted nothing, and for a statement-position
`doto` that reference is the expansion's trailing `G__N`. The first attempt
added `CloiureBody.trailingRead`, which appended the bound name to the `let`
body at the assignment site when the body was a flat `(do A B)` ending in a
`(.m … name)` host call and the slot carried no clearing store. Built,
`shape ok`, whole-module decompile plus `cljhalf.sh`: **radius 0 files,
`differing=179` either way.** It never fired, for two independent reasons, and
an instrumented decompile of the `cloiure/core/server` group named both.

**The body is not a flat `(do A B)`; the continuation is nested inside it.**
`start_server`'s `out` at that site is `(do (.setDaemon G__1 sd) (do (.start
G__1) socket))` -- the rest of the function is the innermost form. Appending to
that would have changed the `let`'s value. The transformation the class file
wants is a *peel*: close the `let` after the last read, put the bare name at its
end, and leave the continuation outside. `dotoPeel` is that, and it is in
`doc/RULES.md`.

**And a clearing store keyed on the raw slot is confounded by slot reuse.** The
instrumented run reads `LET name=G__1 slot=16 cleared=true` for `start_server`,
while the reference clears slot 16 nowhere inside that binding's
`LocalVariableTable` range: a *later* local at the same slot carries the clear.
A per-slot `clearedSlots` set is therefore not the evidence; the evidence is a
clearing store inside the binding's own scope, which needs the LVT range and not
the slot number.

**The census that made the narrow gate necessary.** Over the 2734 AOT classes of
the reference build, `javap -p -c` says **1277 slots in 830 classes** have a last
`aload` with no clearing store after it, and **433 in 211** if the slot is stored
exactly once. Neither is a reachable population -- loop bindings have
`canBeCleared = false` and a local captured by a closure has its outer clear
revoked from inside the closure -- so a rule keyed on that alone would have
fired eight hundred times to fix two classes.

## `sunkScope` for the three sequential `write-to-base` scopes (2026-09-07)

**`cloiure/pprint$write_initial_lines$fn__1` looks like `sunkScope`'s own
problem and `fitting` cannot see any of its five candidates, because a
`LocalVariableTable` row starts at the store and the body starts after it.**
`write-to-base` expands to `(let [w# (:base @@this)] (.write ^Writer w# …))`,
three of them sequentially in the `doseq` body, which the reference gives three
scopes at slot 10 and we nest at 10, 11, 12.

Instrumented at `sunkScope`'s three refusal points over the whole
`cloiure.pprint` group -- 338 decisions -- **every `w__1__auto__` reads
`target=null`**:

| local | row | body span |
| --- | ---: | ---: |
| `w__1__auto__6` | 912..931 | 925..1089 |
| `w__1__auto__7` | 983..1011 | 988..1089 |
| `w__1__auto__8` | 1074..1089 | 1079..1089 |
| `w__1__auto__2` | 437..452 | 440..452 |
| `w__1__auto__3` | 378..397 | 391..397 |

`fitting` demands `span[0] == row[0]`, and the row opens at the `astore` while
the body's first exprent opens at the `aload`/`getstatic` after it -- 912 against
925, 437 against 440. No sub-form ever starts at the row's own start, so the
walk returns null before any of `sunkScope`'s other four conditions is reached.
Relaxing that equality is not a narrowing of this class's problem: `sunkScope`
fires module-wide and `fitting`'s "outermost form starting exactly at the row"
is what makes it a function of the table rather than of the text.

The peel side of the same class is `contAt`, already recorded under "Narrowing
`peeled`'s `strandsRecur`": `w__1__auto__7` and `w__1__auto__4` read
`contAt=null` because their tail is the `(if prefix …)` the loop's `recur` has
been merged into, and `noted` is only called where a continuation crosses to the
next `Statement`. Neither the sugar side nor the peel side of this class is one
edit.

## Relaxing `sunkScope`'s `fitting` without a leading-form guard (2026-09-07)

**`span[0] >= row[0]` on its own reorders two files and no measure in this
project reports it.** `cljhalf.sh` reads `177` either way. What it does is swap
`cloiure/java/shell.clj`'s `out (future-call #(stream-to-enc stdout out-enc))`
and `err (future-call #(stream-to-string stderr))`, whose source order is
`out` then `err`, and split `cloiure/repl.clj`'s
`(let [st (.getStackTrace e) cause (.getCause e)] …)` so that `(.getCause e)`
is evaluated after the `doseq` over `st`. Both are `sunkScope` finding a target
that sits behind another binding's initialiser and moving the `let` past it.

`leads(body, target)` -- every form textually before the descent step is an atom
or an empty collection -- is what separates them from the two sites the
relaxation gets right. Score a widened sink against the files it *changes*, not
only against the class it was written for: the verdict line was identical in
all three variants.

## `lineAt` preferring the first row at a shared bytecode offset (2026-09-07)

**0 gained and 28 lost, in two independently measured halves.** Built against
master `40517064`, whose clj half re-derived in the worktree is
`class=2718 differing=179`, and measured with `cljhalf.sh` over a whole-module
decompile of the worktree's own build.

The fact behind it is real and is worth keeping. `IfExpr.doEmit` writes
`gen.visitLineNumber(this.line, gen.mark())` **before** it emits the test, and an
intrinsic test -- `StaticMethodExpr.emitIntrinsicPredicate` -- writes its own row
at the same mark, so the two rows land on one pc with the `if`'s line first.
`cl_format.clj`'s `format-logical-block` is `line 1278: 48  line 1279: 48` and
`line 1278: 147  line 1280: 147`, 1278 being the `(cond`'s line and 1279/1280 the
arm tests'. `CloiureBody.lineAt` takes the entry with the greatest `pc <= offset`
and, among equals, the last one, so every such `if` is placed at its test's line.
Thirteen wrong rows in six of the twenty reachable `pprint` line classes have
this signature and one class, `format_logical_block`, has nothing else.

Two call sites ask "which form starts here" and each was measured alone:

| variant | `differing` | gained | lost |
| --- | ---: | ---: | ---: |
| base (master `40517064`) | 179 | -- | -- |
| `lineSpanning` takes the first row at a tie | 186 | 0 | 7 |
| `expr`'s ternary placed at the span's first row | 200 | 0 | 21 |
| both | 207 | 0 | 28 |

The two are exactly additive. The seven the first loses are
`core$dotimes`, `core$if_let`, `core$if_some`, `core$when_first`,
`core$when_let`, `core$when_some` and `java/io$fn__34` -- macro bodies, where the
first row at the shared pc belongs to the syntax-quoted template around the `if`
rather than to the `if`. The twenty-one the second loses are spread over
`core_proxy`, `genclass`, `gvec`, `main`, `reflect/java`, `repl` and `test`.

**And the class the rule was built for did not close under it.** With
`lineSpanning` corrected, `format_logical_block`'s outer `(if` moves to 1278 and
its arm to 1279, both right; the *nested* `if` still wants 1278, which the cursor
has passed, and only a `cond` resugaring would remove it from the text. The
resugar refuses because the nested conditional's placement does not equal the
outer's, and correcting both halves at once (the fourth row of the table) leaves
the nested `if` exactly where it was. So even a variant that lost nothing would
have needed a third change to collect the one class.

`.tmp/pctie.py <reference module dir> <cljhalf mod dir> <list>` is the
classifier that counts the signature per class, and it is what says the tie is 13
rows of the 20-class population rather than most of it.

## Clamping a rowless call's placement to the lines of the forms inside it (2026-09-07)

`CloiureBody.expr` places every exprent at `lineOf(e)`, the row in force at the
exprent's own first bytecode offset. For a direct-linked call that offset is the
`invokestatic`, `StaticInvokeExpr` writes no row, and the line read there is the
**last argument's** -- which is the whole of the over-cut half of
`2026-09-07-lines-core-51.md`. The obvious repair is to clamp such a placement
down to the earliest line recorded for anything nested inside it, since a
sub-form never opens before its parent. Measured over a whole-module decompile
and `cljhalf.sh`: **178 -> 185, 6 gained and 13 lost.**

Three readings of "anything nested inside it" were built, all `shape.sh` clean.

- **The text's global `PLACED` minimum**, reported by every exprent while a
  rowless parent's frame is on the stack. This is the +6/-13. Its thirteen
  losses are one shape: eleven are inside a syntax-quote construction or a `for`
  comprehension, and an instrumented dump names the culprit -- the clamp is
  driven by bare atoms and by rowless sub-calls whose own line is noise for
  exactly the same reason the parent's is. `(concat (list 'cloiure.core/defn)
  (list fn_name) ...)` clamped 303 -> 294 from `(list 'cloiure.core/defn)`;
  `(apply vector (seq (concat field_args ...)))` 298 -> 292 from the bare local
  `field_args`; `(range 0 (count over))` 303 -> 290 from the constant `0`.
- **The line computed at this occurrence** rather than the text's global
  minimum. Inert on the worked case: `cloiure/data$diff_sequential`'s evidence is
  that `(vec a)` was placed at 65 at its *own* site, and the occurrence reached
  under the `(map ...)` is the sunk temp's load at 67.
- **Rowful descendants only** -- a ternary, or an invocation that is neither
  direct-linked nor on `cloiure/lang/Var` nor static on `cloiure/lang/*`. Also
  inert on the worked case, and the reason is worth keeping: the `(if (vector? a)
  a (vec a))` that carries the evidence reaches the frame as a **`VarExprent`**
  holding the sunk text, which no exprent-type test can tell from a bare local.

**The narrow reading that does land** is in `doc/RULES.md`: root the chain in
texts that begin `(if `, propagate it only through rowless calls that were
themselves clamped, and it is +2/-0. Everything wider is below.

The fact under all three is a census rather than a judgement. The module's 2734
AOT classes carry **24744** `LineNumberTable` rows against **13334**
direct-linked `invokeStatic` sites and **2041** `IFn.invoke` sites: **87% of the
var-call sites write no row**, so a rowless form's sub-forms are overwhelmingly
rowless too and carry the same defect one level down. There is no line inside
such a form to clamp to.

## The zero-argument `#()` emission, sized before it was built (2026-09-07)

`LispReader.FnReader` returns `RT.list(FN, args, form)` with no metadata, so a
`#()` never rebinds `LINE` and its class records the enclosing analysed form's
line; `syntaxQuote` strips `:line` and `:column`, so every macro-generated
`(fn* [] ...)` is in the same position. We emit a zero-argument `#()` as `(fn []
...)` -- `CloiureSugar.literal` refuses at `n != 0` -- and that literal list does
carry a reader line, so the class comes out one line off wherever the emitter
broke the line.

A class-entry-line census over all 178 differing classes, the `<init>`'s first
`LineNumberTable` row on both sides, says **21 differ and 19 of the 21 are the
`pprint` `DEFDIRECTIVES` write-off** -- `pprint$fn__26$fn__1` through
`pprint$fn__51$fn__2`, ours at 1327 against 1367 to 1591. Of the two left,
`core$load_all$fn__1$fn__1` is a two-argument `#()` we already resugar whose host
is misplaced by an unresugared `binding`. The zero-argument emission is therefore
worth **one class**, `cloiure/main$repl$fn__2`, against a radius of 74 `(fn [] `
occurrences in the emitted tree whose recorded line it would move. Not built.

## Reading the constant-pool tier with `javap -l` (2026-09-07)

The partition of `doc/tables/2026-09-07-pool-tier-12.md` is
`javap -p -c -constants` compared three ways, and the ATTR tier is by
construction "the raw disassembly is identical and the difference is in an
attribute `javap -c` does not print". **Adding `-l` puts those very attributes
into the compared text and collapses the whole thing.** Over the 174 differing
classes of `f961f667` the four tiers read `CODE 169, CONSTN 5, POOLIDX 0,
ATTR 0` with `-l` and `CODE 49, CONSTN 11, POOLIDX 12, ATTR 102` without it.
Nothing about the round changed between the two runs. It cost one re-run and it
is the same shape as the `javap -l` hazard already recorded for the line
partition: `-l` and `-c` are not independent options here, they decide what the
comparison is *about*.

## Lifting a `let` out of the first argument without the recursion (2026-09-07)

`hoistedOut` reads one `(let [` per call and returns; the two widenings it
wants -- scanning past inert earlier arguments, and accepting a row that
outlives the call rather than closing exactly at it -- were built first without
making the lift iterate. **Radius two emitted files, `cljhalf.sh` `174 -> 174`,
0 gained and 0 lost.** `cloiure/pprint$pprint` gets `base-writer#` out of the
`hash-map` argument and leaves `new-writer#` behind inside it, so its `javap`
delta falls only 128 -> 120 and the `LocalVariableTable` is still wrong;
`cloiure/core$fn` is not reached at all, because its `psig` is already the first
argument and what blocked it was the exact `closesAt`, not the argument index.
Iterating `lifted` until it returns null is what takes both, and it is four
lines. The measurement is worth keeping because it separates the two widenings:
the `at` scan alone reaches `genclass.clj` and `pprint_base.clj`, the `outlives`
relaxation alone reaches `core.clj` and `main.clj`, and only together do they
close a class.

## The greedy prefix at `writeBootstrap`'s cut list, the `def` path left alone (2026-09-07)

`settled` returns the first line-floor whose remaining cuts rise, so one
trailing inversion costs the whole list -- `cloiure/core.clj:7248`, the
`*cloiure-version*` `(let …)` form, produces **41 cuts and one survivor** and
comes out on one line. The entry above, "`settled` as the longest
non-decreasing subsequence", widened **both** callers and lost 12 byte-identical
classes, all of them in the plain-`def` path. Narrowing the change to
`writeBootstrap` alone and using the *greedy* prefix rather than a longest chain
-- `climbing(cuts, top.line)`, which is exactly the set `emit` fires, since
`emit` takes a cut only when `cut[1] > out.line` and the cursor never moves back
-- is neither of those mistakes, and it is still worth nothing:
**`cljhalf.sh` 166 -> 166, 0 gained and 0 lost**, radius one emitted file.

**The class it was aimed at is unreachable, and the reference's own line table
is the proof.** `core$fn__82.invokeStatic` reads `7248:0 7250:0 7249:11 7249:25
7249:28 7254:45 7248:63 …`: Clojure emitted the `"cloiure/version.properties"`
constant's line *before* the `(cloiure.lang.RT/baseLoader)` call's, so the
placement at text offset 68 correctly wants **7250** and the
`((^{:once true} fn* [] (try …)))` thirty characters later -- which is
`core$fn__82$fn__1` -- correctly wants **7249**. A monotone cursor cannot serve
both. The form went from two lines to eleven and `core$fn__82$fn__1` carried
**5 wrong rows before and 5 after**, only at different numbers; `core$fn__82` is
a `CODE`-tier class and fell from 27 `javap -l` diff lines to 23 without
closing.

Sixteen of the 41 cuts want `top.line` itself and can never fire, because the
private `Lines` is seeded there. Removing them before `settled` does not help
either: the floors still fail all the way up to 7265.

**The whole class-entry-line population is priced in
`doc/tables/2026-09-07-class-entry-27.md`** -- 27 classes at `differing=166`, of
which 21 are the `pprint` `DEFDIRECTIVES` write-off, 2 the zero-argument `#()`
emission and its unresugared-host twin, 2 the `doseq` expansion's `try` thunk,
1 our nested `let` chain against the source's single `let`, and this one.

## Two readings of `ARMPOP` beside the one that landed (2026-09-07)

The rule that did land is `doc/RULES.md`, "A row in force at an `if` arm's
discarding `pop` belongs to the test, not to the arm". Both of these were built
against the same instrumented decompile and measured with `cljhalf.sh` from a
base of `class=2718 differing=166`.

**Taking the next row without requiring it to lie inside the arm: +2 / −9.**
The first shape of the rule was "an offset separated from the row in force by an
arm start takes the next row instead", with no bound on where that next row is.
It gained `cloiure/core$get_proxy_class` and `cloiure/instant$validated$fn__1`
and lost `core$elide_top_frames`, `core$load_lib`, `core$map$fn__3`,
`core$map$fn__4`, `core$range`, `core$refer`, `core$the_array_class`,
`pprint$format_simple_number` and `set$join` -- **173 from 166**. The population
it fires on is 741 arm starts in 282 classes; requiring the row to lie before
the arm's own end takes that to 255 in 173 and every one of those losses with
it. Five of the nine lost classes have **no** in-arm site at all, so they were
losing on a row belonging to a form after the `if` entirely -- which is the
+2/−18 "search the range for a better row" reading of 2026-09-06 arriving by
another door.

**Extending the same reading to the *then* arm: +0 / −1.** The then arm starts
at the instruction after `if_acmpeq` and ends at the `goto` before the `pop`,
and its leading rowless code inherits the test's row for exactly the same
reason; the census says **392 in-arm sites in 256 classes**, half again as many
as the else arm's 255. Built with the same `nextAt < end` gate it gains nothing
and loses `cloiure/core$the_class` -- `119` where the reference has `120` -- for
`166`, net zero against the else-arm rule's 165. Not kept.

**And two of the three classes `ARMPOP` was sized on are a different cause.**
`pprint$pprint_cond$fn__1` and `pprint$write_initial_lines$fn__1` were recorded
in `doc/OPEN-THREADS.md` as the same fact without a sunk binding. They are not.
`(.write ^java.io.Writer *out* " ")` occurs **three** times in
`dispatch.clj`'s `pprint-cond` and `(write-to-base prefix)` **four** times in
`pretty_writer.clj`, and `CloiureBody.record` keeps the *minimum* line for a
text placed more than once, so both are pinned to the earliest occurrence
whatever `lineAt` returns. Both are unmoved by the arm rule in either shape,
and both belong to the "one text placed at three or more lines" cause, 77 rows
of the line partition.
## The duplicate-text channel in `hits()`, two more variants and two more losses (2026-09-07)

`hits()` already pairs the i-th occurrence of a repeated key with the i-th line
of its `seconds` `TreeSet`, and it does so only when the two counts are equal;
when they are not it emits **nothing at all** for that key. Over a
`cloiure/pprint` decompile, 303 keys reach that code: 230 have equal counts, 41
occur once with two or more lines (which the branch above handles at the minimum
line), and **29 are the silent total loss**, distributed 3-vs-2, 5-vs-3, 4-vs-3,
12-vs-4, 17-vs-3 and so on.

Two ways of not losing them were built and both are worse.

**Pairing the first `min(spots, lines)` in order** puts a newline inside a vector
literal wherever the extra occurrences are not the leading ones:
`cloiure/pprint/dispatch.clj` came back
`(if (string? (first stuff)) [` / `(first stuff) (next stuff)]` where master has
the whole `if` on one line, and `cl_format.clj` and `pprint_base.clj` each moved
a cut the same way — 50 changed lines on the namespace, no plausible gain among
them.

**Anchoring only the ends** — first occurrence to the minimum line, last to the
maximum, which is the only assignment that cannot violate monotonicity —
changes two places on `cloiure/pprint`: `pprint_cond` moves its `(.write ...)`
onto its own line, which is what `dispatch.clj:333` wants, and
`cl_format.clj:1650` breaks `(cloiure.pprint/consume (fn [` / `[s offset flags]]`
inside the parameter vector, which is a plain regression. One for one, so the
channel is not worth a rule at this shape.

This is the third measurement on the same channel;
`doc/tables/2026-09-06-hits-seconds.md` has the first, losing 2, 12 and 49.

## Where a merged `let` opens does not reach the class file (2026-09-07)

**`CloiureSugar.merged` orphans 2 placements, not 58, and closing the other 185
is worth exactly nothing in bytes.** Three measurements, in that order.

**The orphan count.** Instrumented at the merge site and again after `rekey` --
a print of `known(f)`/`known(body)` before, `places.get(out.print())` after, and
the surviving merges separated from the intermediates by an identity walk of the
final tree -- decompiles of `cloiure/pprint` and `cloiure/core` record **668
merges, 401 of them intermediate** and **267 surviving**. A chained `let` merges
bottom-up and only the outermost survives in the tree; counting the intermediates
is what makes the orphan number look like 58. Of the 267 surviving, **75 are
placed, 2 orphan a placement that existed, and 185 had no placement on either
component to carry**. `merged`'s span choice already prefers whichever component
is known, so `rekey`'s ordinary `line != null` path carries it -- the failure
mode the `rekey`/`beforeTags` precedent exists for is not present here.

**The rule for the 185.** `rekey`'s `f.folded` branch already synthesises a line
for a rewritten form from `earliest()` over its kids, and a merged form is not
`folded`, so the branch never ran for one. A `Form.fused` flag set when neither
component is known, with `rekey` placing the form at `lineOf(binds.get(1))` --
the first initializer's own line, which is where the source's `let` physically
sits -- moves the emitted text at every site it reaches and moves it the right
way: `pretty_writer.clj:340` goes from `(let [oldpos` at the end of 339 to
`(let [oldpos (:pos (deref (deref this)))` opening 340, and `core.clj`,
`core_deftype.clj`, `core/server.clj`, `pprint_base.clj` and `cl_format.clj`
each match the shipped `.clj` at every changed site.

**And it is inert.** `cljhalf.sh` over the whole clj half: **7 emitted `.clj`
files differ from the base decompile and 0 of 3530 class files do**, so
`class=2718 differing=164` either way, 0 gained and 0 lost. Clojure's compiler
emits no `LineNumberTable` row for a `let` special form's own open paren; the
rows inside it come from the sub-forms, which were already placed correctly. So
the whole "give the merged form a key" thread cannot pay in bytes however it is
written, and the code was reverted rather than landed.

**The wider reading of the same branch costs a class.** Marking the merged form
`folded` and letting `earliest()` scan every descendant gives the minimum line
over the whole `let`, which is one line too early wherever the enclosing form
opens above it: `genclass.clj` came back `(if main (let` / `[m ...` where master
has `(if main` / `(let [m ...`, because `cuts()` merges by `Math::min` at a
position and the lowered line then sits at or below the cursor, so the good cut
at the `(let` never fires and the binding vector takes the newline instead.
Measured on the full clj half: **0 gained, 1 lost** -- `cloiure/pprint$execute_format`
-- 164 -> 165.

**`pprint$single_defn` is not in this population.** Its merged `let` has a known
component and is placed; the newline it wants is between the call's `(` and the
`let`'s `(` in `((let [format_in__2__auto__ " ~@_" ...))`, and `cuts` does not
cut immediately after an open paren. That is a different question from keying.


## Reconstructing a `doseq`'s `:when` from the text alone (2026-09-07)

**`doseq` with `:when` is the one `doseq` clause the class file records, and the
record cannot be read off the emitted text.** `core.clj:3243` expands `:when v`
to `(if v (do subform recform) recform)` and sets `needrec` false, so the walk
body is an `if` whose else arm is the bare walk `recur`;
`CloiureSugar.derecur` rewrites a removed `recur` to `nil`, so
`(doseq [m ms :when T] B)` comes back as `(doseq [m ms] (if T B nil))` and
recompiles to one `recur` where the reference has two. That is the whole of
`cloiure/repl$find_doc`'s `RECURSHARE` delta, and writing the `:when` back by
hand takes the class from `delta 31` to **`delta 0` and byte-identical**.

**The rule that does it is three lines and it is wrong at two of its three
sites.** Peeling `(if T KEPT WALKRECUR)` off the walk body before `derecur` and
appending `:when T` to the binding vector gained `repl$find_doc` --
`class=2718 differing=164 -> 163`, 1 gained and 0 lost -- and put **93 units of
`RECURDUP` mass into three classes that were at instruction mass 0**:
`cloiure/core$add_annotations` 0 -> 31 and both `cloiure/test$test_vars$fn__`
0 -> 31. Those three are a source `when` inside a `doseq` whose continuation
`ifCore` folded into the arms; `derecur` undoes the fold, so their emitted text
is already right. `mass.py` over the whole list went **2042 -> 2104 while
`differing=` fell**, which is the already-differing blind spot in its purest
form -- every other measure in the project called the change clean.

**The two shapes are textually identical after the fold**, so no discriminator
exists in `CloiureSugar`. The bytecode fact that separates them is
`armsRecur`, and the only way to carry it across is to stop folding -- which is
the `splitRecur` bare-arm hoist. Composed, that measured **164 -> 168**: the
hoist does not reach `add_annotations` (its kept arm is an `if` chain, not a
`(do … recur)`, so `splitRecur` returns null) while it does reach the `doseq`
walk body of `cloiure/test$test_vars` and breaks `CloiureSugar.doseq`'s `alike`,
dragging that class and its four nested `fn` classes from byte-identical into
differing. The hoist ships with a `walkStep` clause that declines the `doseq`
step shapes for exactly that reason, and the `:when` rule does not ship.

**It is reachable from the sugar side and not from here.** Making
`CloiureSugar.doseq` tolerate a hoisted `recur` in one branch and not the other
would let both land; that is the sugar seam.


## Repairing a list's line from any *descendant*, rather than from a direct child, is +6 / -9 (2026-09-07)

**`LispReader.ListReader` attaches `:line` at the opening paren, so a list's
recorded line is never greater than any list nested inside it, and a cut whose
line exceeds a nested cut's line therefore has a wrong line.** `main$ex_str` is
the shape that suggests the repair: `(format "Syntax error macroexpanding ..."
(if symbol ...) loc (if spec ...))` is placed at **289** because `format` is
direct-linked and writes no row of its own, so `lineAt` at the invoke pc returns
the line of its *last* argument. The reference has 281, 287, 289 at pcs 466, 572
and 621 and we produce 281, 289, 289; lowering the `(format ...)` cut to the
minimum of its nested lists' lines gives 287 and the row comes back.

**Built and measured build-wide it is 159 -> 162.** Lowering a non-`hard`,
non-`fixed` cut whose text opens with `(` to the minimum line of any `(`-headed
cut inside its `reach`, excluding the cuts inside its own binding vector, gains
`core$filter_methods$fn__1`, `core$generate_class$emit_unsupported__1`,
`core$load_data_reader_file$fn__1`, `core$partition_by$fn__1$fn__1`,
`pprint$check_flags` and `zip$up`, and loses `core$fn__88$fn__1$fn__1`,
`core$load_lib`, `java/basis/impl$read_edn`,
`java/process$start$to_redirect__1`, `pprint$pll_mod_body$inner__1`,
`pprint$pprint_set$fn__1`, `pprint$pprint_simple_code_list$fn__1`,
`pprint$pprint_simple_list$fn__1` and `pprint$pprint_vector$fn__1`. Seven of the
nine were byte-identical before it.

**The reachability said so before the build-wide run did, and it is the number
to read first.** Over 6321 cuts of a 962-class slice -- everything but
`cloiure/core`, `cloiure/pprint`, `cloiure/lang` and `cloiure/asm`, decompiled
single-threaded so the dump's positions index its own text -- **5** cuts violate
the direct-child form of the invariant and **13** the any-descendant form, and
of the slice's 1687 lost cuts exactly **8** are freed by lowering their blocker.
A rule that reaches eight of 1687 cannot pay for what it perturbs.

**The invariant is true of the source and both sides of the comparison are cut
lines, either of which can be the wrong one.** `java/basis/impl$read_edn` has
`(with-open [rdr (PushbackReader. reader)] (let [val (edn/read ...)] ...))` at
line 25 and the rule lowers it to 23, because `reach` spans the whole subtree and
a grandchild inside the inner `let`'s binding vector carries a mis-attributed
line. `java/process$start$to_redirect__1` is the same through a
`^java.io.File`-tagged argument, whose read line `MetaReader` overwrites with the
tag's. Restricting the scan to *direct* children -- one pass over the text with a
bracket stack, so it costs nothing -- removes both and is the rule that landed,
`doc/RULES.md`, "A list's placement cannot exceed a nested list's"; it is not a
subset of the looser form in its output, because lowering a cut changes which
cuts the monotone floor keeps, and it perturbs `cloiure/repl.clj`, which the
looser form leaves alone.

**Two stages of `cuts()` were characterised on the way and both are closed.**
`settled` cannot return empty for a non-empty input -- the highest floor keeps
the cuts whose line is the maximum, which is a constant sequence and therefore
rising -- so a `settled` that "returns nothing" is always a `cuts()` that
produced nothing, and the cause is upstream. Over the slice it returns a kept
suffix in 29 blocks, nothing in 9, and every one of the 9 had 0 cuts in.
And **348 of the 370 positions `cuttable` refuses are offset 0**, the
whole-body head that `head`-context disjunct already covers; of the other 22,
14 are preceded by `^` and refusing them is right, because a cut between a tag
and its form places the form on the previous line.

## The landed `def` head rule transplanted onto the `closed` top-level path (2026-09-07)

`CloiureWriter.write`'s plain-`def` arm opens the form at its first `settled`
cut when that line is below `topLine`, above `previous` and above the cursor,
and pads the close back to `topLine`; it was worth `426 -> 414`. The arm beside
it -- every top-level form that is not a `def`, written through `closed(...)` --
has no such rule, and the lost-cut census charges 328 lost cuts to it. Computing
the cuts before the `gap`, taking `settled(raw).get(0)[1]` as the head under the
same three guards, passing `Math.max(end, at)` as the close and handing `emit`
the settled list **changes not one file**: `diff -rq` over two whole-module
decompiled trees names 0 differences.

A dump at the decision, 321 `closed` placements: 146 `open <= previous`, 91
`open >= at`, 72 with no cuts at all, 12 `open <= out.line`, **0 would fire**.
Using the raw minimum rather than `settled`'s first cut is also 0 -- 44 of the
91 have a raw cut below `at` and all 44 fail `> previous` or `> out.line`.

**The 146 are not a head defect either.** 128 of them read `previous == open`
exactly: the cut wants the line the *previous* top-level form was opened on, so
serving it would need the cursor to move backwards. 63 read `out.line == open`,
where the cut would have been a same-line no-op.

The cost was one decompile to build the rule, one to measure the radius and one
to dump the decision. What it buys is the certainty that the `closed` head is
not the seam: the same three guards that make the `def` rule safe are exactly
what makes this one unreachable.

## `escapes` is a textual test and it declines `boundJoin` at every site in `destmap*` (2026-09-07)

**`CloiureBody.nested`'s `only` probe is discarded by `escapes(held, rest[0])`,
and `held`'s one name is `and__1__auto__`.** `escapes` asks whether any `let`
opened inside the statement occurs in the text of the rest, by counting
occurrences of the name; every `and` and `or` in the body of `cloiure/core.clj`
mints a local spelled `and__1__auto__`, so the answer is `true` at **all 32
candidate sites in `cloiure/core$destmap_STAR_`** and the base rendering is
declined for the same reason the new one is. Instrumented, `boundJoin` itself
refuses nothing there: `name=_ scope=false lets=false free=false`.

The cost of finding this was one instrumented decompile and one build; the value
is that the second `_` of `destmap*` -- `core.clj:4591`'s `_ (and new-or-code
(not= …) (throw …))`, the row `(1357,702,27,_)` -- is **not** an unread-binding
question and no widening of `poppedBinds` reaches it. It wants `escapes` to be a
scope test rather than a substring one, which is a change to a gate that
currently protects every `nested` rendering in the module.

## A per-namespace decompile that copies only `<ns>__init` and `<ns>$*` demunges wrongly (2026-09-07)

**`CloiureUnit.names` is `unmungeTable(initClass)` over the `__init`'s own
constant pool, so a class whose `__init` is absent from the source set gets no
names table and comes back munged.** `cloiure.core` is eight files loaded
`in-ns`, and each of them has its own `cloiure/<file>__init.class` while its
function classes are named `cloiure/core$…`. A decompile of `core__init` plus
`cloiure/core$*` therefore emits `(defn print_sequential …)` and, at
`core.clj:7941`, a call to `print_sequential` that the original
`core_print.clj` never defines -- `Unable to resolve symbol` out of
`cljone.sh`, which reads exactly like an emitter defect and is a missing input.
The `deftype` classes under `cloiure/core/` are the second half: without
`Eduction.class` the file carries `(import* "cloiure.core.Eduction")` with no
`deftype` before it.

With all eight `__init`s and the `deftype` classes copied, the group decompile's
`cloiure/core.clj` is `cmp`-identical to the whole-module decompile's, which is
what makes it usable as the fast loop -- fifteen seconds against three minutes,
and outside the shared `flock`.

## The plain-`def` fallback taking `raw` instead of `rising(raw) ? raw : none` (2026-09-07)

**It is the first thing anyone has done to `DEFDIRECTIVES` that moves it, and
the trade is 16 gained against 19 lost.** `cl_format.clj`'s
`(def ^{:private true} directive-table …)` is `!opened` -- `declared` is false --
so its 264-cut list, which descends, is thrown away entirely and the whole table
comes out on line 1327. Passing `raw` instead lets `emit` take the greedy prefix
from the cursor and fires 69 of them, putting the directive functions at 1367,
1368, 1369, 1370 and 1371, which is exactly `pprint$fn__26`'s reference table
`[1327, 1367..1371]`.

Measured by substituting that one emitted file into an otherwise original tree
and `cmp`-ing all 429 `cloiure/pprint` classes: **45 differing to 48**. The 16
gained are the inner closures `pprint$fn__26$fn__1` … `$fn__51$fn__2`, whose
lines are the macro's arguments. The 19 lost are the outer functions
`pprint$fn__27`, `$fn__29`…`$fn__37`, `$fn__42`…`$fn__53`, whose line is the
`(defdirectives` call itself, and **all 19 were byte-identical before it** --
`$fn__52` and `$fn__53` for the fifth time.

The expansion interleaves the two: a 1327 form, then a 1367 form, then another
1327 form. A forward-only cursor can honour one set or the other, and today's
side of the trade is better by three. The narrow form of the change (the
`!opened` fallback alone) and the wide form (`valueCuts = raw` for the whole
else branch) emit a **byte-identical** `cl_format.clj`, so the price is the same
either way. `doc/tables/2026-09-07-lines-monotone-floor.md` has both lists.

## `settled(raw)` against `raw` in the branch `settled` was written for (2026-09-07)

**Inert by construction, and the proof is two lines.** `settled` returns the
cuts at or above the lowest line floor whose remainder is non-decreasing; that
kept list is non-decreasing and the floor is one of its own cut lines, so the
first kept cut's line *is* the floor. The plain-`def` path takes
`head = valueCuts.get(0)[1]` and `gap(out, head, …)` puts the cursor there. Every
cut the floor discarded therefore lies strictly below the cursor, and `emit`
fires a cut only when `cut[1] > out.line`. Passing `raw` cannot change a single
character.

The same argument covers the `opened` arm, where `head` is reset to `at` and
`opened` requires `floor >= at`: a discarded cut can fire only if its line lies
strictly between `at` and the floor, which build-wide is **4 blocks of 82**
(`at`/floor 77/81, 85/102, 421/423 and 1327/1584) and on the 782-class
non-`core`/non-`pprint` slice is **radius 0 files**.

## The maximum-cardinality cut selection in `emit`, re-derived at 157 (2026-09-07)

`emit` takes the greedy increasing subsequence of the cut lines in text order.
Re-scoring the maximum-cardinality one offline over every `emit` call of a
whole-module decompile -- 2064 blocks, 17440 cuts, 2156 lost -- it beats greedy
in **6 blocks and by 115 cuts**, of which **one block carries 107**:
`gvec.clj`'s `(deftype Vec …)` at line 169, 335 cuts, greedy 39 against 146.
The other five are +1, +1, +1, +2 and +3, and
`cloiure/core$generate_class`'s 328-cut body is +1. That is the same
write-off as "The longest non-decreasing chain of cuts instead of the greedy
prefix (2026-09-04)" -- **12 gained, 31 lost** at `differing=1117` -- at a base
960 classes lower, with the reachability unchanged.

Weighting a `hard` cut at three or ten instead of one changes the chosen set in
**190 blocks** for the same net +115 cuts, dropping **270** greedy cuts to do
it; `doc/FRONT.md`'s eleven-discriminator table already scores the pairwise form
of that preference at 9 fires, 3 gains and 6 losses.

## Protecting the free no-ops from the cut that strands them (2026-09-07)

**489 of the 2156 lost cuts want exactly the `emit` entry line and 478 want
less, and a cut wanting the line the cursor is already on is free -- so a cut
that fires before one of them turns a free no-op into a loss.** Refusing every
cut that occurs before the last cut wanting `<= entry` looks like a strict
improvement and is the opposite: honoured cuts go **15284 -> 14314**, a loss of
970. The reason is positional. The last cut wanting `<= entry` is usually near
the *end* of a long block -- a body's outermost sub-forms share the arity's own
line and they are spread through the whole text -- so the guard silences almost
every cut in the block to save the one at the end.

Narrowing it does not rescue it: protecting only `== entry` cuts is 14385, and
protecting only `hard` ones is 15188, both still below greedy. Choosing the best
suppression point per block with an oracle is 15398, **+114**, which is the
ceiling of the whole family and the same order as the maximum-cardinality
selection's +115.

**The ceiling of `emit` arbitration itself is +496 of 2156**, computed with a DP
over the cuts whose state is the cursor line, and **247 of the 496 are one
block**: `gvec.clj`'s `(deftype Vec …)` at entry 169 with 335 cuts. Outside it
the ceiling is +249 over 101 blocks, 2.5 cuts each. Nothing inside `emit` can
reach more than 23% of the lost cuts, an oracle included, so the same-block
arbitration question is bounded and small, and the two families that can be
written as a predicate reach a quarter of that bound while measuring negative.
Cost: one instrumented whole-module decompile, scored offline; no build.

## `splitRecur` descending a nested trailing `do` costs `core$load_libs` and gains nothing (2026-09-07)

`splitRecur`'s `(do ...)` arm requires the *last* form to be a `recur`, so
`(do A (do B (recur ...)))` -- which is what `cloiure/main$repl`'s
`(if (need-prompt) (do (prompt) (do (flush) (recur))) (recur))` emits -- returns
null and the `recur` is written in both arms. Descending one level, so that the
inner split's head replaces the last part, is four lines and looks free.

Measured at `04fafdde` it is not. The whole emitted radius is **one file**,
`cloiure/core.clj`, and the change there is a loss: `(doseq [arg args] ...)` in
`load-libs` stops being resugared and the raw chunked loop -- `(loop [seq_1 (seq
args) chunk_1 nil count_1 0 i_1 0] ...)` with `chunk-first`, `chunk-rest` and two
`recur` shapes -- is written out instead. **`main$repl` does not change at all**,
so the gain the descent was written for never arrives and only the cost does.
That is the same shape as the `walkStep` clause recorded above: `splitRecur`
succeeding somewhere new changes the arm text, and `doseq`'s `alike` stops
matching. Reverted.

## `CloiureSugar.mark` cannot set `split` on a `let` the writer already flattened (2026-09-07)

`recordSplits` already reads the `LocalVariableTable` nesting and records
`outer inner` for every pair where one scope strictly contains the other, and
`mark` turns that into `body.split`, which `merged` honours. It looked like the
answer to `cloiure/main$ex_triage`'s last two constant-pool entries -- the
reference emits `G__6` before `map__5` because the source's `cond->` `let` is
nested inside the destructuring `let`, and our flattened `let` closes both at
once. It is out of reach: `mark` runs on the text `CloiureBody` produced, which
already carries `(let [{...} data G__6 ... G__6 ... G__6 ...] ...)` as one
binding vector, so there is no inner `let` Form to flag and no boundary left to
recover. Extending `mark` to take the *last* bound name of a flat vector as the
outer name does not help for the same reason -- there is no inner form either.

## `argHoist`'s two tight gates are both unreachable, and the window is what refuses the population (2026-09-08)

**Widening `bareThrow` admits 0 sites and widening `count(cut, value) == 1`
admits 1 with nothing to splice at.** Both gates were instrumented to record
what they would have admitted over one whole-module decompile, deduped by class,
method and the `if`'s start offset. 157 sites in the whole clj half reach
`argHoist`'s depth gate; 1 fires. Dropping `bareThrow` alone: **0**. Dropping
`count == 1` alone: **1**, whose window holds no `SPANS` entry at all.

The 155 behind both are refused by the **window**, not by either gate: 145 have
no rendered sub-form whose span lies between the condition's last byte and the
exiting arm's first, and the other 10 have one whose text occurs **0** times in
the continuation. 54 of the 80 classes in that population already match byte for
byte, and the kept arms -- `(str …)` 17, `(let …)` 10, `or__1__auto__` 9,
`(apply …)` 9 -- are an enclosing binding, a hoisted argument and a map key,
which is the same indistinguishability the sink gate hit at 21.

**And `ifarg.py`'s census is 48% keyword-lookup inline cache.** 605 of its 1254
reference sites are the `ILookupThunk`/`KeywordLookupSite` `if_acmpeq`, whose
target carries the `dup_x2`'d stack and which is not an `if`. Counting
`ILookupSite.fault` per class is the correction; the real argument-position
population in the reference is 649. A per-method `ref=`/`round=` line read
without it says nothing -- `pprint$compile_directive`'s `ref=6 round=3` has the
same three thunks on both sides.

`doc/tables/2026-09-08-ifarg-two-gates.md` has both tables.

## Merging `formatter-out`'s two bindings into one enclosing `let` (2026-09-08)

`cloiure/pprint$pprint_defn$fn__1` comes back with `format-in#` nested inside
`cf#`'s initialiser, which puts `cf#` in slot 1 where the reference has slot 2.
The obvious reading is that the source wrote them as siblings and the fix is to
flatten -- `(do (start-block …) (let [format-in# I cf# V] BODY))`. Hand-patched
into the emitted `dispatch.clj` and AOT-compiled, that takes the class from 78
differing `javap -p -c -constants` lines to **318**: the merged `let` stays open
over the whole body, so the *second* `formatter-out` of the same function, which
the reference gives slots 1 and 2 again, moves to 3 and 4.

The shape the reference actually has is the `let` on the **operator** --
`((let [format-in# I cf# V] (fn [& args#] …)) defn-sym defn-name)` -- because
`(formatter-out "…")` is itself the operator of the call the source wrote. That
patch reaches `javap` identity and is `leadSunk`, `doc/RULES.md`.

**A hand patch that collapses whitespace is not a hand patch.** The first
attempt at the operator shape re-emitted the leading statement with a single
space where the decompile had written a newline run, so every line below it in
the file moved: `class=2734 differing=61 -> 104`, 43 classes lost and 0 gained,
with the two target classes reaching `javap` identity inside the wreckage.
Preserving each whitespace run verbatim gives 61 -> 61 and the same two classes
at `javap` identity. Any hand patch to an emitted `.clj` must keep the newline
count and, where the rule is not itself about placement, the newline positions.

## Backing a cut up over `(if ` at the hit position rather than at the cut offset (2026-09-08)

**4 gained and 2 lost, against 5 and 0 for the same fact applied one stage
later.** The rule that landed is `doc/RULES.md`, "A cut lands before the `(if `
it would otherwise orphan". Its first shape adjusted `at` inside the `hits` loop
of `Fn.cuts`, before `raw` is built.

`at` is the key for `raw`, `ends`, `atoms`, `firm` and `nail`, and `raw` feeds
`lift`, `found`, `hosts` and every filter after it, so moving it four characters
moves cuts that have nothing to do with the `if`. `cloiure/java/io.clj` came
back with a line ending in a bare `(` and `cloiure.java.io/make-input-stream`
opening the line below it; `cloiure/core$loop` and `cloiure/java/io$fn__34`,
both byte-identical before, were lost, and `core$assert_valid_fdecl$fn__1`
stopped gaining. Applied to the cut offset in the `found` -> `cuts` loop
instead, with `hard`, `fixed`, `reach` and `cols` still keyed on the original
position, the same fact is 5 gained and 0 lost.

**And without the `places` guard it is 5 gained and 1 lost.** The class it loses
is `cloiure/java/process$start`: `process.clj:86` is literally `(if` alone on its
line with the test on 87, so the reference records the `if` at 86 and our
unpatched emission is already right. A hand patch over all ten `(if ` line-ends
loses exactly that class too, which is what said the guard was needed before any
rule was built.

## The `cond` family of the line tail is monotone-unreachable, measured (2026-09-08)

`cond` expands to nested `if`s inside a syntax quote and `syntaxQuote` strips
`:line` and `:column`, so **every generated `IfExpr` writes the `cond` form's own
line** while each arm test writes its own. The reference table alternates:
`cloiure/pprint$rtrim` is `72@49 73@49 72@62 74@68 74@72 74@106 72@119`, with
`utilities.clj:72` the `(cond` and 73, 74, 75 the arms. A forward-only cursor
cannot produce it.

The obvious repair -- put the whole `if` chain on the `cond`'s own line, so every
row reads 72 -- was built as a hand patch to the emitted `.clj` at four sites in
three files and measured with `cljhalf.sh`: **156 -> 156, 0 gained and 0 lost**,
the differing list identical both ways. The classes are `pprint$rtrim`,
`pprint$inc_s`, `pprint$compile_format$fn__1` and `core$deref_as_map`, and with
`pprint$pretty_character`, `core$asm_type`, `core$slurp`, `pprint$pprint`,
`reflect$typesym` and the two `core$generate_proxy$iter…` classes they are the
11-class `BACKROW` write-off of `doc/tables/2026-09-08-linesonly-tail-51.md`.

## A per-file Cloiure decompile is not a substitute for the module decompile (2026-09-08)

The per-namespace loop is `cmp`-identical to the module decompile for 35 of the
45 files and **fails silently for the rest**, in two different ways, and both
look like emitter defects.

Staged with only the classes whose `SourceFile` is that file, the generated
`proxy$` classes are missing -- they carry no `SourceFile` attribute at all --
and `core_print.clj` comes back without its `(proxy [Writer] ...)`; the AOT
stops at `core_print.clj:571` with `ClassNotFoundException:
cloiure.core.proxy$java.io.Writer$ff19274a`. Staged with every `__init` and
every proxy added, `genclass.clj` comes back with `(method_sig meth)`
undemunged and the AOT stops at `genclass.clj:32` with `Unable to resolve
symbol: method_sig`. Of the ten files that differ from the module decompile,
eight differ by a demunged name only and two -- `pprint.clj` and
`dispatch.clj` -- by 40 to 50 lines.

**And `-thread-count=1` placed after `-g` is ignored.** `ConsoleDecompiler`
sets `isOption = false` at the first argument it cannot parse and `-g` is two
characters, so every argument after it is treated as a path: the run prints
`warn: missing '-thread-count=1', ignored` on **stdout**, exits 0, and
decompiles with one thread per core. The instrumented dump of a whole-module run
taken that way has its 45 `UNIT` records interleaved across writers and cannot
be split per unit. The option is `--thread-count=1` and it must come **before**
`-g`.

## `zip$up`'s row is not reachable by any arrangement of our text (2026-09-08)

Its one wrong row is `132@229` against our `130@229`, and the source's own
layout is `129 (let [pnode (peek pnodes)]`, `130 (with-meta (if changed?`,
`132 [pnode ppath])`. Splitting our single line 132 into exactly that -- three
hand moves in the emitted `.clj`, measured with `cljhalf.sh` -- leaves the row
where it was: `130@229` still, 0 gained and 0 lost.

The reason is that the row at pc 229 is the `with-meta` invoke's, and Clojure
writes `InvokeExpr`'s row before it emits the arguments, so the line in force at
the invoke is the **last argument's**. That argument is `(meta loc)`, `meta` is
direct-linked, and `StaticInvokeExpr` writes no row -- so nothing our text can
do puts 132 there. Any class whose wrong row sits at a var call's invoke with a
rowless last argument is in the same position.

## The `thread` macro's own line is behind our cursor by construction (2026-09-08)

`core/server$start_server` wants `106` and we write `122`,
`$start_server$fn__2$fn__1` wants `116` and we write `118`, and
`core/server$remote_prepl` wants `321` and we write `335`. All three are the
`thread` macro: it expands to a `let` binding a `Thread` constructed over a
`(fn [] body)` and then calls `.setDaemon` and `.start`, and those generated
calls carry the `thread` form's own line because `syntaxQuote` strips `:line`.

Our emission writes the body *inside* the constructor's argument list and the
`.setDaemon`/`.start` text after it, so by the time that text is emitted the
cursor is past the whole body -- 122 against the wanted 106. `to()` is
forward-only, so no cut in `Fn.cuts` reaches it and no arbitration is involved.
The move that would reach it is a `thread` resugar in `CloiureSugar`, putting
the form back where the source wrote it; nothing was built here.
## The `#()` at `main.clj:294` and `:334` is not unresugared, it is discarded (2026-09-08)

The standing write-off on `cloiure/main$repl_opt$fn__1` was recorded as two
`#(dissoc % :in)` the resugarer declines, priced at "one class against a radius
of 74 `(fn [] ` occurrences". Re-examined, the radius is irrelevant, because the
resugarer never sees those two forms: `main.clj:290` is `nil #_(with-out-str ...`
and `:327` is `nil #_(format "Execution error - invalid arguments ...`, so both
`#()` are inside **reader discards**. `#_` reads its form -- which is why the
reference's `garg/p1` counter reaches 6 where ours reaches 4 -- and emits
nothing: no bytecode, no constant, no `LocalVariableTable` row, no metadata.
The class file records the discard's *effect on the counter* and nothing about
the discard.

So this is unreachable for a decompiler rule, and the only thing that closes it
is a dialect change -- `LispReader.garg` naming from the top-level form
(`Compiler.gensymID`) rather than from the compilation unit (`Compiler.unitID`).
Priced: of the 154 differing at `de7450da`, **99 are instruction-identical, 93
of them `LineNumberTable` only, 4 names-and-lines, 2 names alone**, and exactly
**one** of the two is a `garg` name. One class, against renaming the reference
build of all 3546 -- and form scope would re-create the disease `unitID` avoids,
since `CloiureNs` merges several source top-level forms into one `(do ...)`.
Declined with the count rather than with the argument.

## Widening a `def`'s cut region to its metadata is inert, and the reason is a phase (2026-09-08)

The entry below says the metadata is "outside the region cuts apply to", which
is true and is not the blocker. `CloiureWriter.Fn.metaCuts` was built to compute
cuts over the metadata with the same `Fn.cuts` the body uses, and all three
places `Fn.write` appends metadata -- `^meta[0]`, `meta[1]`'s held arglists and
`meta[2]`'s attrs blob -- became a `CloiureWriter.emit`. Note which one carries
`:arglists`: `splitMeta(def, true, keep)` keeps it in `meta[1]` only when the
arity order did not already encode it, and otherwise the whole
`{:added ... :arglists ...}` map is `meta[2]`.

With the region widened it is **still inert, radius 0 files** over the
`cloiure.core` group. Instrumented at both ends of one decompile:
`CloiureNs.render`'s `withMeta` arm records a position **91** times, and at the
moment `Fn.write` reads them only **2** marks are live -- `clearColumns()` is
the first line of `writeClassHeader` and 89 of the 91 precede it. The key is
missing from `def.places` too, which is captured at `bindRoot`. So the metadata
head now has a cut region and no placement to put in it, and the next attempt
wants the mark **carried on the `Def`** rather than a third recording site or a
wider region. Two builds and four per-namespace decompiles; reverted.

## Recording a quoted list's column at `CloiureNs.render` is inert (2026-09-08)

`:arglists '([name [& fields] & opts+specs])` at `core_deftype.clj:398` is
column 15 in the reference and column 3145 in ours, and the `withMeta` branch of
`CloiureNs.render` is where its `{:line :column}` is available with the rendered
text beside it. Recording there changes **nothing**: `CloiureWriter` computes a
def's cuts over `def.value` (`held`) alone, and the metadata map is written in
the def *head*, outside that region. Measured, not argued -- a per-namespace
decompile of the whole `cloiure.core` group with the hook in was `diff -rq`
identical on all eight files. It also failed `shape.sh`, the added `if` inside
the `withMeta` arm making the decompiler re-emit the trailing `if`/`else if`
chain nested in an `else`. `core_deftype__init`, `gvec__init` and
`core/server__init` stay open and want the cut region widened, not a recording.

## `CloiureSugar.quoted` never fires on a lifted constant (2026-09-08)

It matches the text `(.withMeta ^cloiure.lang.IObj cloiure.core/list ...)`, and
`CloiureBody.quotedList` has already rewritten that into `'(...)` textually
before `CloiureSugar` parses anything. An `ALLIIN_QTRACE`-gated print at its
recording site fired **0 times** over a `cloiure.main` decompile, while the
`withMeta` arm of `CloiureBody.expr` fired 259, 48 of them carrying a
`{:line :column}`. Two builds were spent writing a rule into the wrong site.
Instrument first.

## Three ways of detecting a `let` that captures a name, two of which cannot see it (2026-09-08)

The defect is `cloiure/pprint$compile_directive` writing a chain of bindings
above a vector whose first element reads the name the chain rebinds; the fix is
in `doc/RULES.md`, "A binding sinks to the sub-form its own
`LocalVariableTable` row covers". These are the three detectors tried on the way,
and what each cost.

**`envHits` on the enclosing key: 0 of 136 sites, and it is structural.**
Snapshot `envHits` for every `env` entry whose value equals the name being bound,
render the continuation, and ask whether any rose. It reports `read=false`
everywhere, including at the site where the capture demonstrably happens. The
reason is that `CloiureBody` holds rendered text on synthetic vars -- a read of
slot 10 appears in the continuation as `idx=70 orig=10001 env=offset`, whose env
entry was created by an earlier render -- so the hit is not charged to the
continuation that emits the text. **Any "was this read while rendering X"
question asked through `envHits` has the same hole.**

**A slot-keyed hit map plus a "bound so far" set: right hits, wrong scope.**
`slotHits` bumped on `originalSlot(v)` in `exprText` does see all 44 reads of
slot 10. Deciding which same-named slots are *enclosing* by remembering which
have been bound does not work, because the body is rendered more than once
speculatively and the set accumulates across renders: it reports slot 16 as
enclosing slot 10, which is backwards. The `LocalVariableTable` rows answer it
directly and render-order independently.

**`free(out, name) < reads(key)`: a correct capture test at a site that cannot
repair it.** Walk the rendered continuation structurally, count the occurrences
of the name that are free in it, and compare with the number of reads of this
binding. Fewer free than reads means some of my reads are inside a sub-form that
rebinds my name, which is exactly a capture, and it fires correctly at
`compile_directive`'s slot 10 with `free=4 reads=6`. It is not actionable there:
the occurrences that would have to be renamed are spelled identically to the
ones that must not be, and no textual property separates them. It also
over-reports -- 5 of the 12 sites it flagged over `cloiure/pprint` read `all=0`,
a binding whose value the continuation renders by some other route, so `reads`
is not a count of occurrences in `out`. The test that acts is the perpetrator
side and it is a bytecode question: which child of the form I am about to wrap
lies inside my own `LocalVariableTable` row.

**And restricting `sunk`'s `lo..hi` to free occurrences alone is inert.** It is
necessary and it changed nothing on its own: at `compile_directive`'s innermost
binding the continuation is the bare vector, all three occurrences of `offset`
are free in it, and `covering` fails exactly as before. The span check is what
separates them, and the two have to land together.

## `sunk`'s three guards are bypassed by an earlier exprent, and hoisting them out is 0 gained and 5 lost (2026-09-08)

`sunk`'s last gate is

```java
if (start == 0 || earlier >= mine && (quoted || !this.callOfName(…) && (destructured(body) || aliasInit(body) || this.stackAfter(as) <= 0)))
```

so `destructured`, `aliasInit` and the operand-stack depth are all *inside* the
`earlier >= mine` arm and an earlier sibling exprent skips every one of them.
That reads like a structural bypass -- three guards that are correct and
unreached -- and it was named as the shape behind `cloiure/core$subseq`,
`cloiure/core$rsubseq` and `cloiure/pprint$write`.

**Hoisting the three to unconditional refusals costs 5 classes and closes
none.** Measured over the whole clj half with `cljhalf.sh` against a decompile
made in the same worktree: `class=2718 differing=153 -> 158`, gained **0**, lost
**`cloiure/core$iteration`, `$iteration$reify__1`, `$iteration$reify__1$next__1`,
`cloiure/pprint$map_params` and `cloiure/pprint$unzip_map`**. The bypass is load
bearing: those five are the sink's real wins, and they sit at `earlier < mine`
where the hoisted guards now refuse. `core.clj:7983` un-sinks under it, the
`(let [temp__4__auto__ (kf ret)] …)` of `iteration` moving back out of the
`(cons (vf ret) …)` it belongs in.

**And it does not reach `pprint$write` at all.** The radius of the hoist over
the whole clj half is five emitted files -- `core.clj`, `core_print.clj`,
`cl_format.clj`, `print_table.clj`, `utilities.clj` -- and
`pprint/pprint_base.clj` is not among them, so whatever refuses
`with-pretty-writer`'s `let` from being sunk into `push-thread-bindings`'
argument, it is not one of these three guards being unreached. `core$subseq` and
`core$rsubseq` stay differing under the hoist too.


## `doseq`'s `:when` is one site in the whole module, and the matcher that reconstructs it reaches six (2026-09-08)

**The reachable population is exactly one, and that is what settles it.**
`grep -rn ':when'` over all 45 `.clj` sources of `alliin.cloiure` returns seven
lines: four inside `core.clj` are the `for`/`doseq` macros' own definitions,
`genclass.clj:61` and `core_proxy.clj:231` are `:when` inside a `for`
comprehension, which `forComp` handles, and **`repl.clj:126` is the only
`:when` inside a `doseq` anywhere in the module**. So the whole of what a
`doseq` `:when` reconstruction can gain is `cloiure/repl$find_doc`, which is what
the earlier probe measured -- 1 gained, 0 lost.

**What it costs is not visible in that number.** The same probe put 93 units of
`RECURDUP` instruction mass into three classes that were at mass 0, taking
`mass.py` over the whole differing list from 2042 to 2104 while `differing=`
*fell*; those three classes were already differing, so the per-class one-bit
verdict absorbed the regression. `cljsubst.sh` and `behave.sh` cannot see it
either, because `(doseq [m ms :when T] B)` and `(doseq [m ms] (if T B nil))` are
the same program. There are 50 `doseq` sites in the module and seven of them
open with a `when` or an `if`, so the matcher's denominator is 1 right against
up to 6 wrong.

**No discriminator exists in `CloiureSugar` as it stands, and the one that
exists is a layer down.** A source `when` inside a `doseq` whose continuation
`ifCore` folded into the arms is textually identical to a real `:when` once
`derecur` has run: both are `(if T B nil)` with the `recur` removed from each
arm. The bytecode does distinguish them -- a real `:when` writes `(recur …)`
twice, once per arm, so both arms carry a backward jump to the loop head, where
a source `if` merges and jumps once after the merge -- but that fact lives in
`ifCore`'s decision to render the continuation inside the arms, three layers
above the text `CloiureSugar` parses. Carrying it across means either not
folding, which the `doseq` matcher then refuses (composed at `164 -> 168`), or a
side channel from `CloiureBody` keyed on character offsets. Neither is worth one
class.

**Written off at one class.** If it is ever reopened, the regression to watch
for is not `differing=` but `mass.py` over the whole list and `cdelta.py`'s two
columns, and the probe that would catch a wrong `:when` is the `RECURDUP` mass
of the three classes the earlier attempt moved -- every other count in this
project calls the wrong answer clean.


## Tail-aligning every occurrence-count mismatch in `hits()` (2026-09-08)

`hits()` drops a key whose `seconds` line count differs from its occurrence
count. The obvious repair is to pair the lines with the **last** `lines.size()`
occurrences, on the reading that a surplus occurrence is our own duplication and
duplications come first. It is right on the key that motivated it -- seven of
seven for `genclass.clj`'s `(. gen (loadArgs))`, against two of seven for head
alignment -- and **wrong build-wide: `class=2718 differing=143 -> 149`, two
gained and eight lost**, the eight all in `core.clj` (`core$defmulti` and
`core$reify__1` through `$reify__7`).

The losses name the reason. The keys that fire in `core.clj` are short and
undistinctive -- `(first fd)`, `(next fd)`, `(first sigs)`, `(first fdecl)`,
`(first options)`, `{}`, `[]`, `(% x)` -- and a key occurring seven times for
five recorded lines there is seven *different* sites that happen to share text,
not one site emitted twice. Ordinal alignment of any kind is meaningless for
them, and the tail is no better a guess than the head.

**A count mismatch is not evidence of duplication; identical surrounding text
is.** `repeated` requires each dropped occurrence to sit in the same sixty
characters of context as the occurrence `skip` positions later, which is what a
`doseq`'s chunked and unchunked arms produce and what seven distinct `(first
fd)` sites never do. It fires on 1 of the 81 surplus keys and closes 2 classes
with none lost. The other 80 are the measured write-off: 3 of them are in
`gvec.clj` and `pretty_writer.clj` where the unguarded form also moved text and
closed nothing.

**And the guard needs its own bound.** `skip + skip <= spots.size()` was missing
from the first build of `repeated`; `cloiure/main.clj` has a key with five
occurrences and one line, the second index ran past the end, and the namespace
came out as an 18-line stub with the exception on stdout and exit code 0 -- a
whole file lost in a way that reads as an emitter defect rather than a crash.

## Sorting every quoted collection's entries by line (2026-09-08)

The rule that reorders a quoted map's entries into recorded-line order looks
like it should apply to every collection literal, and it applies to exactly two
kinds.

**A vector or a list must never be reordered**: the order is the value. Only the
unordered collections are candidates.

**A map of 16 array elements or fewer must never be reordered either**, and this
is the one that is not obvious. `RT.map` builds a `PersistentArrayMap` below
`HASHTABLE_THRESHOLD` and a `PersistentHashMap` above it; the array map's
iteration order is its insertion order, which for a reader literal *is* the
source's text order. So below the threshold our emission already equals the
source and a sort can only move it away; above it the array the compiler writes
is a function of the key hashes and the text order reaches the class file only
through the `{:line :column}` of the sub-lists, which is the thing being fixed.
The gate is `items.size() > 16` and it is not a heuristic.

**A set needs no threshold**, `PersistentHashSet` being hash-ordered at every
size.

**And the harness that prices this is easy to get wrong in a way that says
"order does not matter".** Splicing an emitted `def` out of a decompiled file
and back into the original, the map text ends `..."}})` -- one brace closing the
last entry's value, one closing the map, one paren closing the form. Cutting
three characters rather than two leaves the last entry unclosed; reordering then
moves that entry out of last place and it swallows everything after it, and the
constant comes out a two-entry map. The first run of this experiment reported
the hash-order and source-order variants byte-identical, which reads as a clean
write-off of the whole idea, and it was a missing brace. Count the entries of
the constant in `javap` before believing either verdict: the outer
`anewarray`'s length is right there.

## Three of `ifCore`'s four arm-pair sites are the wrong place for an arm fold (2026-09-08)

**A rule that rebuilds an `(if a b)` out of two arm texts has four candidate
homes in `ifCore` and only one of them renders any given shape.** For
`cloiure/core/server$remote_prepl$fn__1` -- `(out-fn (if …))` written as
`(if … (out-fn …) (out-fn m))` -- the fold was placed in the
`thenFalls && elseFalls` block first, on the reading that both arms fall through
to the join. An `ALLIIN_ARMDBG`-gated print said the helper was **never called**.
Moved to the `thenFalls != elseFalls` "`hed`" block: never called either. Two
builds and two per-namespace decompiles for nothing.

The state at the site, from one gated print of `thenFalls`, `elseFalls`, both
merges, `cut`, `own`, `a` and `b`, is `tf=false ef=true ctm=null cem=null`,
`cut=(do (out-fn m) (recur))`, `own=nil`, and `a` already carrying its own copy
of the call because the then arm went through `armRest`/`fallInto`. `cut.equals(b)`
is therefore **true**, which is exactly what the `hed` block refuses
(`!cut.equals(...)`), and the render lands in the `splitRecur` block that factors
the shared `(recur)` tail out. **Print the state once rather than moving the
rule twice**: the same print that found the third block would have ruled out the
first two before either build.

## `cljone.sh` cannot price a per-namespace decompile of a sub-namespace (2026-09-08)

`./test/cljone.sh` on a `cloiure/core/server.clj` emitted by the fast
per-namespace loop stops at `Syntax error compiling at
(cloiure/core/server.clj:190:52)`, which reads like an emitter defect and is the
loop's own documented limitation: `CloiureUnit.names` reads the `__init`'s
constant pool, `cloiure.core`'s is not in the group, and `Throwable->map`
demunges to `Throwable_>map`. The whole-module decompile emits it correctly.
Take the module decompile for anything `cljone.sh` is going to compile.

## `core$subseq`'s destructure is not `sunk`'s, and the mirror rule priced for it would have been inert (2026-09-08)

`doc/OPEN-THREADS.md` said `core$subseq` and `core$rsubseq` were the mirror of
the `pprint$write` lift -- a `[e :as s]` destructure **sunk into** `take-while`'s
second argument -- and priced the fix as `opensEmpty` on `sunk`'s side with the
child's index among its enclosing form's parts. That was written by the same
agent that had just corrected the coordinator's `sunk` diagnosis for
`pprint$write`, and it is wrong in the same way.

**Instrumented, every binding of `cloiure/core$subseq` returns through
`letHead`.** `sunk` never fires in the class; the destructuring `let` is where
the *statement tree* put it, inside the argument, and what leaves it there is
`lifted`'s `inert` scan refusing to hoist past `(mk-bound-fn sc end-test
end-key)`.

**And the mirror rule would have refused nothing.** A `getenv`-gated dump at
`sunk`'s firing site over one whole-module decompile gives the entire population
of sinks that fire on the clj half: **18 sites in 12 classes**, and the
operand-stack depth at the sunk binding's row start is **1 or more at every one
of the 18** -- 1 at nine sites, 3 at three, 4 at two, and 2, 5, 6 and 21 at one
each. The
proposed gate refuses at depth 0, so it is inert by construction on this
population, and it would have been built, gated and measured to arrive at that.

The lesson is the one the two earlier corrections already carry, in a third
direction: **name the rule that produced the text before pricing a change to
it**, and `letHead` against `sunk` is one instrumented run apart.

## `loopValue`'s `hold` is not the seam for a loop whose exit block is inside its own range (2026-09-08)

`pprint$exponential_float` wants `(do (loop …) navigator)` where we write
`(do (if w … …) navigator)` inside the loop body's arm. `loopValue` already
builds the first shape under `hold=true`, so the rule looks like one predicate:
set `hold` when the `aload N; aconst_null; astore N` clearing idiom sits at the
continuation's first offset. **It fires at zero sites**, and a gated print says
why in one line -- `LOOP 101,1685 next=- nstats=2 i=1`. The loop's own
`StartEndPair` **includes** the exit block at `[1680,1685]` and the loop is the
last statement of its list, so `stats.get(i + 1)` does not exist and
`curExitRest` never produces the text. The continuation is a statement inside
the loop's subtree, and the seam is a peel rather than a hold.

**And the un-narrowed idiom costs a `doseq`.** `aload N; aconst_null; astore N`
without a following `areturn` is also the head of a `when-let` chain, so the
first form of the test fired on `cloiure/pprint/print_table.clj` and its `doseq`
came back as the raw `loop`/`chunk`/`when-let` expansion -- the `held` rendering
is not the shape `CloiureSugar.doseq` matches. Two builds; reverted.

## `soleRow` past `NewExprent`, for `core/reducers$fn__6` (2026-09-08)

`core/reducers$fn__6` looked like the rowless-parent shape a second time: the
reference records `314, 318, 318` for `(extend-protocol CollFold nil (coll-fold
[…] (combinef)))` and we emitted `(combinef)` on 314. Clojure writes a
`LineNumberTable` row from exactly ten `Expr` types, so the reading that an
`InvokeExpr`'s first offset carries the enclosing line and the rows inside it
agree on 318 is the same argument that closed `core$seque`.

**It is wrong, and the radius says so in fifteen seconds.** Extending the
`instanceof NewExprent` gate to `|| e instanceof InvocationExprent` changes
**0 of 45 emitted files**. `lineOf` already returns 318 for that invocation and
the placement was recorded at 318 all along; the loss is downstream, in
`CloiureForms` merging two `Top`s' `places` with `agree`, which collapses a
disagreement to `-1` that `record`'s `had > 0` guard can never repair.

**A correct placement that never becomes a cut looks exactly like a wrong
placement.** The instrument that separates them is a `PLACE <line> <text>` dump
in `record` read together with the `HDROP`/`HORPH` dump in `hits()`: `PLACE 318
(combinef)` followed by `HDROP -1 (combinef)` names the map merge directly,
where the emitted text alone names only the symptom.

## Re-keying a hoist without `p < at` (2026-09-08)

`resite` rewrites every placement key that spans the loop-exit hoist's
substitution point. Written with `p <= at` it also catches the key that **is**
the continuation, re-keys it to `"nil"` and destroys it: `134 -> 133`, two
gained and **one lost** (`cloiure/core$make_array`, whose
`(java.lang.reflect.Array/newInstance …)` lost its `4008` cut). The
continuation's placement is still wanted -- the hoist moves the text, it does not
delete it -- so the key must start strictly before the substitution. `p < at` is
`134 -> 132`, two gained and none lost.

## `nilOffsets` cannot see a discarded `nil` that became an `IfStatement` head (2026-09-08)

**`nilAtJoin` is the settled anchor for a discarded `aconst_null; pop`, and it
reads the post-structuring blocks, so it is blind wherever structuring consumed
the pair.** A retry in `loopValue` on `nilAtJoin(stats.get(i + 1))` -- the loop
whose value is discarded at the join should render `(do (loop …) REST)` through
the existing `hold` path -- fires at **zero sites**. The print that settles it:

```
GATE cloiure/repl$source_fn next=IfStatement[232,356] nilAtJoin=false topoffs=[] nextoffs=[]
```

`topoffs` is `nilOffsets` over the **root statement** and it is empty. The input
class has `aconst_null; pop` at 232--233; the tree has no record of it anywhere,
because 232 became the head of an `IfStatement` whose `BasicBlockStatement`
block no longer carries the pair. `discards(d)` reads false at the same site for
the same reason.

So `nilAtJoin`, `nilBetween`, `nilGuard` and `discards` are all a family that
sees only pairs surviving in a block, and the settled "it merges into the first
basic block of the fall-to statement at exactly `fallTo.getStartEndRange()
.start`" holds for the `if` case and **not** for the loop case. A rule here has
to read the instruction sequence through `expandData`, the route `stackAt`,
`copyStores` and `letfnRuns` already use. Four builds; reverted.

## A `grep -v`-filtered javap diff is not a census (2026-09-08)

`core$proxy` was written up as `NILPOP` -- "two `aconst_null; pop` pairs at 120
and 125 the reference writes and we do not" -- from a
`diff | grep -E '^[<>]' | grep -vE 'ifnull|if_acmpeq|goto|ifeq'` reading. The
filter hid **our** matching pairs, which sit at different offsets. A per-class
count over both sides says the two are **equal** and `core$proxy` is not in the
family at all. Count both sides; never read one side of a filtered diff.

## The 19 deficit keys are not missing sites, and `(int 0)` is not a dropped cast (2026-09-08)

`hits()`'s occurrence-count mismatch splits 81 surplus against 19 deficit, and
the deficit half was written up on 2026-09-08 as "the source writes the text at
more places than our emission holds". **Measured, that is false: `src occ >
emitted occ` is 0 of 18 rows**, whitespace normalised, over a whole-module
decompile of master's own build. Eight rows are exactly equal, eight are a
surplus in the emission from an unresugared `binding` or `dotimes`, and two are
equal once the emitted text's own line breaks are normalised away --
`gvec.clj`'s third `(or (instance? cloiure.lang.Sequential o) (instance?
java.util.List o))` is split across two lines and a naive `grep -c` reads it as
absent.

**`(int 0)` was the correctness lead and it is clean.** `genclass.clj` records
it at seven lines with three in the file and one in the source, which is the
shape `(. gen push (int 0))` coming back as `(.push gen 0)` would have -- the
defect that made `gen-class` write unloadable classes. It has not returned:
`genclass.clj:346`, `:354` and `:361` all come back with their casts, twice
each, from the `doseq` arms. `core.clj`'s two `(int 0)` are inside
syntax-quoted macro templates and come back as `(cloiure.core/int 0)`, which is
what the reader must produce. Module-wide, source 14 against emitted 17.

**What `spots < lines` actually means is that the `places` map is broader than
the text.** 13 of 18 have at least as many occurrences in the whole emitted file
as there are recorded lines -- `gvec.clj`'s `(inc i)` is recorded at 56, 99,
179, 195, 246, 419 and 460, the whole file, against one `deftype`'s text --
because `CloiureNs` and `CloiureForms` merge several `Top`s' maps into one. The
other 5 are placements from renderings that did not survive.

**The rule it wants is a lower bound on `hits()`, and the bound is circular.**
The only line the record carries for a form is `topLine`, and Clojure's reader
binds `LINE` after it has read a form, so `topLine` is where the form *ends*;
using it as a lower bound drops every interior line. The form's opening line is
not known until the cuts are computed, which is what the bound would feed.

## `lifted`'s blind skipped part: recovering a span from its sub-forms is inert (2026-09-08)

`lifted` refuses when a non-inert part it would skip has no unambiguous `SPANS`
entry, because `opensBefore` has then no bound to compare the bound name's row
start against. 352 of the 511 calls with a non-inert prefix are refused that way,
which looks like the population the rule of `doc/RULES.md`, "An earlier argument
that is a call, not a token, is liftable past when the binding's stores run
first", cannot reach.

**`spanMin` recovers the bound and changes nothing.** A part with no entry is
assembled text rather than an exprent's rendering, so its own sub-forms carry the
spans; taking the minimum known start recursively gives a bound wherever any
sub-form was rendered by `expr`. Built, `shape ok`, and measured against a
decompile made in the same worktree at `27541414`: **radius 0 emitted files,
`class=2718 differing=131` before and after.** Either the recursion finds no
known span inside the part, or every candidate it unlocks fails `opensEmpty` or
`opensBefore` anyway. Reverted.

**And the exprent tree is not an alternative source for the bound.** Deriving it
from `InvocationExprent.getLstParameters()` instead of from the text requires
`parts.size() - 1 == lstParameters.size()`, which holds at **16 of 511** sites;
at the other 495 the emitted text's top-level parts and the invocation's
parameters do not correspond. `doc/tables/2026-09-08-lifted-census-511.md` has
the whole census.


## The loop peel is correct output and costs one class to a gensym shift (2026-09-08)

**Built, measured, reverted at net −1.** `CloiureBody.poppedAtExit` reads the
instruction sequence through `expandData` -- the route `nilOffsets` cannot take,
because it sees only pairs surviving in a post-structuring block -- and asks
whether `aconst_null; pop` sits at exactly `stats.get(i + 1)
.getStartEndRange().start` with that offset at or after the loop's own range
end. When it does, the loop's value is discarded at the join, and `loopValue`'s
existing `hold` path renders `(do (loop …) REST)` instead of inlining the
continuation into the non-recur arm.

**The output is right.** `repl.clj:160` comes back as

```clojure
(dotimes [_ (dec (:line (meta v)))] (.readLine ^java.io.LineNumberReader rdr))
(let [text (java.lang.StringBuilder.) pbr …] …)
```

against the previous `(loop [_ 0] (if (< _ n__2__auto__) (do (.readLine rdr)
(recur …)) (let [text …] …)))`, which is the source character for character, and
`CloiureSugar`'s `dotimes` matcher fires only because the loop's exit is now
`nil`.

**And the count moves the wrong way.** Base `class=2718 differing=128`, ruled
**129**: **0 gained, 1 lost**. The loss is `cloiure/core$generate_proxy$fn__2`,
whose `javap -p -c -constants` against the reference is **0 differing lines** --
its whole difference is one `LocalVariableTable` name, `vec__3` against our
`vec__2`. The radius is three emitted files: `repl.clj`, and `core_proxy.clj`
and `genclass.clj`, where the same peel reshapes a `let` and moves a `doseq`.
Both of those are in the `cloiure.core` unit, so the gensym they no longer
consume renumbers a later `vec__`.

**`repl$source_fn` does not close**: its mass falls **13 -> 11** -- the
`aconst_null; pop` pair is now written -- and its `javap` delta falls
**285 -> 187** lines, but the class carries more than the pair.

**`repl$source_fn` does not close.** Its `javap -p -c -constants` delta against
the reference falls **285 -> 187** lines, both sides measured in this run, so
the `aconst_null; pop` pair is now written and the class still carries more than
it. Its ruled mass is **11**; the base mass was **not** measured here -- the
`mass.py` run over the base tree failed after the work directory was removed --
so the `13` this family carried in `doc/tables/2026-09-08-clj-half-134-partition.md`
is from a different master and the two are not a before-and-after pair. The
`javap` line count is.

So the rule is a correct emission that is worth 2 opcodes of mass and −1 on
`differing=`, and it should land **with** whatever closes `repl$source_fn`'s
remaining 11, not before it. The `exponential_float` half is out of reach from
here in any case: `LOOP 101,1685 next=- nstats=2 i=1` says its exit block is
*inside* the `DoStatement`'s own range with no `stats.get(i + 1)` at all, so the
peel wanted there is from the loop **body's** statement list, which `loopValue`
does not own.

## `lifted`'s sole-argument case: correct, instruction-identical, and 0 gained / 2 lost (2026-09-08)

`pprint$write` is left writing `(push-thread-bindings (let [base_writer__1__auto__
…] (hash-map …)))` where `pprint_base.clj:155` has the `let` outside
`push-thread-bindings`. The two compile to **identical instructions**, so only
pool order separates them -- `lifted`'s `at == 1` case, where the `let` is the
call's only argument and there is no earlier argument for `opensEmpty` and
`opensBefore` to be read against. Pool order is evidence rather than noise, so
the lift is legitimate to want.

**Allowing it costs classes and closes none.** Measured against a decompile made
in the same worktree at `979e0241`, `class=2718 differing=128`:

| gate | differing | gained | lost |
| --- | --- | --- | --- |
| `at == 1 && parts.size() == 2` | **135** | 0 | 7 |
| the same, excluding `and__`/`or__` temps | **130** | 0 | 2 |

The seven are `core$ancestors`, `core$parents`, `core$every_pred$ep1__1`,
`$ep2__1`, `$ep3__1`, `core$is_runtime_annotation_QMARK_` and
`pprint$get_sub_section$fn__1`, and five of them are an `and`/`or` expansion:
lifting `(let [and__1__auto__ a] (if and__1__auto__ b and__1__auto__))` out of
`(not …)` is instruction-identical and stops `CloiureSugar` resugaring it to
`(and a b)`, which lengthens the text and moves everything below. Excluding the
two auto-temp prefixes keeps five and still loses `core$ancestors` and
`core$parents` -- `core.clj:5726` and `:5739`, where `(not-empty (let [tp (get
(:parents h) tag)] …))` becomes `(let [tp …] (not-empty …))`, byte-identical
before and differing after.

**And it does not buy `pprint$write` either.** Its `javap -p -c -constants` delta
against the reference goes **12 to 0** under the lift -- every pool index then
matches -- and the class stays byte-differing on its `LocalVariableTable` and
line rows. So the whole of the gate's effect is: one class made
pool-identical without closing, two to seven byte-identical classes lost.
Reverted; the residue stays open and is worth nothing on its own.

## Aligning the deficit direction of `hits()`, both ways (2026-09-08)

`hits()` drops a key whose recorded-line count exceeds its occurrence count, so
the key contributes nothing to `cuts()`. That costs 16 of the 165 reachable
`LINESONLY` rows at `differing=128`, twelve of them in
`core$generate_class$emit_forwarding_method__1` alone, so the repair looks worth
having. **Both orderings were built and measured and neither is.**

| candidate | result |
| --- | --- |
| head -- pair the occurrences with the first `spots` lines | `128 -> 128`, 0 gained 0 lost, and it **removes two correct cuts** in `gvec.clj` (184 `(nil? (seq o))`, 460 `(recur (inc i))`) |
| tail -- pair with the last `spots` lines | `128 -> 129`, 0 gained **1 lost** (`cloiure/repl/deps$add_libs`) |

**The head candidate is the more instructive of the two, because its verdict is
`0 / 0` and its output is worse.** `gvec.clj` was already differing, so the
one-bit per-class verdict cannot see two cuts leave it. Read the emitted text
against the shipped source before believing an inert alignment result.

**And the reason no ordering can work is countable.** Inside the
`generate-class` Def, `(.newLabel ^cloiure.asm.commons.GeneratorAdapter gen)` is
written at **11** source lines, occurs **15** times in the emitted text, and is
recorded by `record` at **23** distinct lines. The twelve extra -- 187, 205, 210,
268, 270, 277, 295, 313, 415, 436, 440, 459 -- carry no `newLabel` in the source
and are **interleaved** with the eleven right ones. The line list is not the
right answers plus a suffix, so neither taking a prefix nor taking a suffix
recovers the correspondence.

## Relaxing `top.declared > out.line` to `>=` for the whole def arm (2026-09-08)

The one thing standing between `cloiure/repl__init` and byte identity was the
`def` opening at line 21 rather than its own recorded 19, and the guard that
refuses it is `top.declared > out.line` with both equal. Changing that `>` to
`>=` is a one-character fix and it is the wrong one.

Instrumented over a whole-module decompile, the def arm makes **105** decisions.
80 already take the `declared` arm, 21 have no `declared`, and 4 have
`declared == out.line`, of which **3** would flip. Two of the three are
`cloiure.java.javadoc/*feeling-lucky-url*` and `cloiure.java.shell/*sh-dir*`,
whose namespaces are **byte-identical today** -- 14 and 16 AOT classes, 0
differing. Their `def` therefore already lands on its recorded line, which the
Var's own `{:line :column}` in the matching `__init` proves; what the arm would
change is `at`, from -1 to 17/18, and `end`, `bound` and the cut list follow it.
That is 30 classes of guaranteed loss for no possible gain, the same wall a sink
gate hit at 21 and a reordering gate at 54.

The rule that landed puts the substitution **inside** the open-at-first-cut
branch, where `at`, `end`, `bound`, `shut` and `valueCuts` are already settled
and only the opening line moves. That branch is taken at 1 of the 105 sites in
the module.

**Score the guard over the sites it flips and look up what those sites' classes
are worth before touching the guard, not after.** The 3 and the 1 cost one
instrumented decompile between them.

## Making a fold take its `shut` form's line in `rekey`'s other arm (2026-09-08)

`CloiureSugar.ifLet` records the `if` it folds away on `out.shut`, and `rekey`'s
`folded` arm already reads `lineOf(f.shut, places)` -- but only when the form's
own text has no placement. The nine reachable orphans of `differing=127` are
resugars whose pre-rewrite key is orphaned, so consulting `shut` in the other
arm too looks like the whole answer. It is **inert**.

Instrumented over `core.clj`: **23** folded forms reach `rekey` with both a line
and a `shut`, and in every one of them `held == line`, so the branch changes
nothing. Its whole-module radius is **one emitted file**,
`pprint/pprint_base.clj`, and none of the nine target classes is in it.

**The reason is that the fold that matters is not in the tree `rekey` walks.**
Only **318** forms reach `rekey` marked `folded` over the whole of `core.clj`,
and for `core$add_annotations` the sole folded form whose text contains
`resolve k` is the *enclosing* `doseq` -- `FOLD line=null shut=5625` -- not the
`(if-let [c (resolve k)] …)` whose key was orphaned at 5627. Widening the arm
cannot reach a node that is absent; the next step is finding why the inner fold
is not in the walked tree, not weakening the guard.

## A folded form taking the lowest line it consumed (2026-09-08)

`derecur` closed by carrying provenance through a rebuild, and the obvious
generalisation is that **any** fold should take the lowest line among the source
spans it consumed when that is lower than its own. Implemented in `folded`
(storing the consumed spans on the form) and `rekey` (reading them), it is
`126 -> 141`: **2 gained and 17 lost**, radius eleven emitted files. Reverted.

The gains are `core$deref_as_map` and `core$load_data_reader_file$fn__1`. The
losses are `core$case`, `core$destmap_STAR_$fn__4`, both `every_pred` arities,
two `some_fn` arities, three `generate_proxy` helpers, `core$when_first`,
`core$validate_generate_class_options`, `core/server$prepl$fn__3`,
`pprint$format_logical_block$fn__1`, `pprint$realize_parameter` and all three
`test$test_vars` classes.

**The census predicted the ratio and should have been read as a bound first.**
Instrumenting `folded` to print the spans present in `was` and absent from `now`,
attributed by `getStackTrace()[2].getLineNumber()`, counts **16317 dropped spans
module-wide** across nineteen matchers -- `destructure` 5561, `doseq` 2459,
`andOr` 2438, `ifLet` 1051 -- against **six** reachable lines. A rule that fires
on all of them is almost all blast radius, and it loses eight classes for every
one it gains.

**A dropped span is not a defect and `derecur` was different in kind.** A
resugar consumes the inner nodes of an expansion and they are *meant* to
disappear; `derecur` rebuilt a form as a new object rather than consuming it,
which is why carrying was unambiguously right there and is not here.

## Three of the four remaining orphans are consumptions, not rebuilds (2026-09-08)

The discriminator `derecur` established -- is the node **rebuilt** as a new
object, or **consumed** because the expansion it belonged to is gone -- settles
three of the four without a measurement, and the code says so directly.

- **`cond` for `pprint$pretty_character`.** The chain of nested `(if t a (if t2
  a2 …))` is flattened into one `(cond …)` and the inner `if`s do not exist
  afterwards. They are consumed.
- **`quoted` for the `.withMeta` literal.** It **already** merges its own
  placement into `places` with the recorded line and column
  (`places.merge(out.print(), out.line, agree)`), and the `(list …)` items and
  the `{:line :column}` map it reads are consumed.
- **`closure` for `core$fn__82$fn__1`.** Its `literal` path carries `src`,
  `start` and `end` explicitly; the lifted destructuring `let`s it removes are
  consumed. And the orphan there is not `closure`'s anyway -- attributed by the
  `folded` census it is **`withOpen`** (site 899), which removes the
  `((^{:once true} fn* [] …))` wrapper that is the whole point of the macro.

Only the syntax quote was a rebuild, and it is a rule now.

**The `folded` census cannot see `quotes` at all**, which is worth knowing
before trusting its attribution. `quotes` is called directly from `top` and
`arity` rather than through `folded`, so none of its drops appear in the 16317;
the syntax-quote orphans in `core$for$emit_bind__1` and `core$doseq$step__1`
were attributed by it to `destructure` (884) and `assertArgs` (919), which
merely ran later on trees that already contained the backquote forms. The
instrument names the last matcher to touch a span, not the one that dropped its
provenance.

## Suppressing `lineAt`'s arm promotion, two ways (2026-09-08)

`cloiure/core$asm_type` wants a row at 664 and gets 665 because `(str c)` is
placed at 665 where `genclass.clj:663` writes it. The cause is
`lineAt`'s `insideArm` branch promoting an offset to the *next* row's line --
`ARM off=120 at=113 line=662 nextAt=127 next=665` -- and both ways of
suppressing it are losses:

| candidate | rule | result |
| --- | --- | ---: |
| no promotion for a `rowlessCall` | the exprent has no row of its own | `124 -> 126`, 0 gained **2 lost** |
| no promotion when the exprent ends before the next row begins | `last < nextAt` | `124 -> 126`, 0 gained **2 lost** |

Both lose `cloiure/core$get_proxy_class` and `cloiure/core$sequence`, and
neither gains anything.

**And the fix moves the error rather than removing it, which is the part worth
keeping.** Both produce the layout the reference's `664:188` wants, and
`asm_type` then gets `pc 182` wrong instead -- ours 664 against 665. `pc 182` is
`(.replace …)`, which does write a row at 665; for the cut at 665 to land before
it, the placement would have to be keyed on the bare form, and ours is keyed on
`(let [strx (str c)] (.replace …))` -- a **continuation rendering that includes
the `let` head** and never occurs in the emitted text, so it is orphaned before
`cuts()` sees it. The blocker is the continuation-keyed placement, which is
`ifCore`'s seam, not `record`'s.

**The promotion itself is not wrong in kind.** 662 belongs to the then-arm and
`(str c)` is in the else-arm, so promoting off 662 is right; it overshoots only
because the arm's own first row is 665 and the written 663 is recorded nowhere
-- `cloiure.core/str` is direct-linked and `LetExpr` writes no row.

## The arbitration DP, implemented and gated (2026-09-08)

The ceiling on cut arbitration was priced by an oracle at **+496 honoured cuts
of 2156 lost**, 247 of them in one block, and twelve discriminators were scored
against it. It had never been *run*. Implemented as the actual arbitration --
`CloiureWriter.chosen`, an O(n^2) longest strictly-increasing subsequence over
each `emit` call's cuts with the earliest predecessor so ties prefer the earlier
cut, replacing the greedy loop and nothing else -- it is:

| | greedy | DP |
| --- | ---: | ---: |
| `differing=` | **123** | **126** |
| reachable `LINESONLY` classes | **52** | 55 |
| reachable rows | **316** | 384 |
| non-blank lines over the six radius files | 1003 | **1122** |

**One gained (`zip$up`), four lost** -- `core$build_positional_factory$iter__1__1`
with `$fn__1` and `$fn__1$fn__1`, and `core/Vec$reify__2`.

**The DP's emitted text is better and its class files are worse**, which is the
whole result. `gvec.clj:222-232` comes out line for line with the shipped
source under the DP and as one long line under greedy, and `gvec` is where 106
of the 119 extra honoured cuts are. **Cuts honoured and rows right are
different objectives and the oracle measured the wrong one**: a longer
increasing subsequence can be built of wrong lines that crowd out the right
ones, and a form placed on its own source line does not necessarily produce a
row there -- 87% of var-call sites write no row at all.

So the ceiling taken rather than priced is **−3 classes**, and the block that
owns 52 of the 92 distinct wanted lines is shut by measurement rather than by a
thirteenth discriminator. **Do not score another arbitration candidate against
cuts honoured.**

## The per-block LIS bounded by what later blocks want (2026-09-08)

**Proposed as the global cursor-allocation objective and it has no population.**
The reasoning was that `Lines` is a monotone resource shared by every block, so
a block should choose the subsequence of its cuts that leaves the cursor where
later blocks can still reach their lines -- computable in one pass over the
blocks' cut lists, since every placement is known before `emit` runs.

It is vacuous where it was needed. The case it was aimed at, `cloiure/core/Vec`,
is a `deftype`, and a `deftype` is rendered to a flat string and cut and emitted
**once**: `CloiureWriter` line 1510, against a `Lines` created for that form.
There is no later block, the bound is `MAX_VALUE`, and the rule is exactly the
LIS that had already been built twice and reverted twice -- 472 rows recovered
on `core/Vec` and `core/Vec$reify__2` taken from byte-identical to 20 wrong.

The five `emit` call sites are lines 255, 345, 349, 1510 and 2026. Only the last
-- the arity loop of `Fn.write` -- has sibling blocks sharing one `Lines`, and
the `deftype`/`reify` path does not go through it at all.

**The cut dump is what settles it and it cost one instrumented per-unit
decompile.** Printing the cut list at `emit`'s entry showed the `Vec` block's
lines rising with text position except for seven cuts 130 places too early, so
the question was never which cuts to take. `doc/RULES.md`, "A rowless spec
method takes the line of the class it constructs".

## Taking the first row at an offset rather than the last (2026-09-08)

`CloiureBody.lineAt(offset)` walks the `LineNumberTable` and keeps the row with
the largest offset not past the target, under `this.lines[i] >= at` -- so where
two rows share one offset it keeps the **last**. `cloiure/core/Vec.equals` has
`177:60` and `178:60`, the `cond`'s own line and its first test's, and we place
the `cond` at 178 where the reference has 177; ten of `Vec`'s 76 wrong row
positions are that shape.

Changing the tie-break to `> at` -- keep the first row at the winning offset --
measures **`class=2718 differing=123 -> 130`, 0 gained and 7 lost**, radius six
emitted files. The losses are `cloiure/core$dotimes`, `$if_let`, `$if_some`,
`$when_first`, `$when_let`, `$when_some` and `cloiure/java/io$fn__34` -- the
macro bodies whose expansion puts the binding row and the body row at one
offset, where the last row is the right one.

So the pair at one offset is not read wrongly in general, and the `+1` family in
`Vec` needs a discriminator rather than a different tie-break. Reverted.

## `lineOf` at the invoke offset, and the head exprent's own offset (2026-09-08)

**The compiler fact is right and the rule built on it has no population.**
Clojure's `StaticMethodExpr.emit` calls `gen.visitLineNumber` after
`MethodExpr.emitTypedArgs`, so a call's row sits on the `invoke` rather than on
the expression's first instruction -- `cloiure/core/Vec.equals` reads
`172:0 173:2 172:15 174:20`, and `(identical? this o)` owns the row at pc 2 while
its range starts at 0. The rule that follows is "`lineOf` should ask for the row
at the invoke offset, gated to `InvocationExprent`".

**Scored before building, over a whole-module decompile: 29 of 297651
invocation placement sites would change, 0.0%** -- and 28 of the 29 are in
classes that are already byte-identical against 1 in a differing class
(`cloiure/core__init`). The reason is that an `InvocationExprent`'s own
`bytecode` **already is** the invoke instruction; `getBytecodeRange` unions the
argument subtree, `e.bytecode` does not, and `lineOf` reads the latter. There
was nothing to fix at that site.

**The enclosing form's row reaches the placement through `lineSpanning`, and its
`InvocationExprent` gate is empty.** Its 47550 sites are 43616 `IfExprent`, 2641
`FunctionExprent`, 1235 `AssignmentExprent` and 58 `SwitchHeadExprent` -- **no
`InvocationExprent` at all**. The head exprent of an `if` is the `IfExprent`
wrapper, whose own offset is the branch instruction.

**Asking the head exprent's own offset instead of the union's start was the
nearby rule with a population, and it was scored and then measured.** It changes
128 sites in 32 classes: **113 sites in 28 already-matching classes against 15
sites in 4 differing ones** (`core/Vec` 6, `pprint$collect_clauses$fn__1` 6,
`pprint$inc_s` 2, `core/VecSeq` 1). Built:

```
private int lineSpanning(Exprent e) {
    ...
    int own = e.bytecode == null ? -1 : e.bytecode.nextSetBit(0);
    if (own >= 0) { return this.lineAt(own); }
    ...
}
```

**`class=2718 differing=123 -> 139`, 0 gained and 16 lost**, radius ten emitted
files. The losses are `core$destvec_STAR_`, `core$doseq$step__1`,
`core$every_QMARK_`, `core$fn__58`, `core$for$emit_bind__1$do_cmod__1` and
`$do_mod__1`, `core$spread`, `java/process$start`,
`java/shell$as_env_strings`, `main$skip_if_eol`, `main$skip_whitespace`,
`pprint$absolute_tabulation`, `pprint$ancestor_QMARK_`,
`pprint$pprint_simple_default`, `pprint$realize_parameter` and
`test$run_test`. The at-risk count predicted the loss and the gain side produced
nothing at all -- not one of the four differing classes closed.

**Why it is wrong where it fires**: the branch instruction's row is whatever the
*last expression evaluated before the branch* wrote, which is the test only when
the test is the whole condition. Where the condition is a chunk of macro
expansion -- `doseq`'s `step`, `for`'s `do-mod`, a destructuring `when` -- it is
some inner piece of it, and the union's start is closer.

So the third `lineAt` reading is refuted with the other two: the tie-break at a
shared offset stays (`>= at`), the offset asked about stays the range start, and
`lineOf` already reads the invoke. The off-by-one family wants a discriminator
none of the three offsets supplies.

## Resugaring `binding`, and the macro-expansion family as a route to 98% (2026-09-08)

**The inventory that made `binding` look like the next `defdirectives` counts
call sites, and call sites are not the differing population.** The sources write
`(binding [` fifty times and we emit it twice; `push-thread-bindings` is 5 in the
sources against 76 emitted; `^{:once true} fn* []`, the head of the expansion,
appears 98 times across 17 emitted files. Every one of those numbers is real and
none of them is the score.

**Scored at the seam where the expansion is built** -- a `BINDDBG` print in
`CloiureBody` at the statement site that produces `(push-thread-bindings …)`,
over a whole-module decompile whose tree is `diff -rq`-identical to the
uninstrumented one -- there are **181 sites in 62 classes**: 73 whose tail is a
bare `(try …)`, 88 an immediately-invoked `((^{:once true} fn* [] …))`, and 20
already folded by `bindSunk`. Split by whether the class already matches:

| | classes | sites |
| --- | --- | --- |
| already byte-identical, at risk | **56** | **151** |
| already differing, possible gain | **6** | 30 |

**9.3 to 1**, against a bound that has declined at 21-to-5, 113-to-15 and
1822-to-11 and accepted at 1.5-to-1. And the upside is capped: the six are
`tools/deps/interop$invoke_tool`, `pprint$write`, `main$repl`, `pprint$pprint`,
`main$main_opt` and `repl$pst` -- **six of the 43 classes that 98% needs**. Not
built.

**The rest of the queue is smaller, and this closes it.** Searching the
*reference bytecode* of all 97 differing classes for each macro's expansion
marker:

| macro | differing classes whose bytecode carries the marker |
| --- | --- |
| `lazy-seq` (`cloiure/lang/LazySeq`) | **0** |
| `delay` (`cloiure/lang/Delay`) | **0** |
| `future` (`future-call`) | 1, and it is `core__init` |
| `with-out-str` (`java/io/StringWriter`) | 2 |
| `binding` (`pushThreadBindings`) | 2 |
| `with-open` (`.close`, a weak marker) | 5 |

So the macros with the largest call-count deficits touch **none** of the
differing population. **The macro-expansion family is not the route to 98%**; it
was the route to the 21 classes of one form, because that form had 30 differing
classes in it and these have between zero and six.

`defdirectives` was worth 21 classes not because the inverse was available but
because the *population* was there. The inventory's deficits -- `binding` 48,
`lazy-seq` 11, `with-out-str` 9 -- measure how much of the library we emit
expanded, which is a real property of the output and not a count of classes that
would close.

## The opcode at a row's pc: a clean diagnostic, not a lever (2026-09-08)

The fourth reading of the `lineAt` question, and the only one that was not
another offset. Clojure writes a `LineNumberTable` row from ten `Expr` types at a
fixed point in each one's emission, so the instruction at a row's pc classifies
which kind of form wrote it. Censused over the 58 `LINESONLY` classes it does
separate: of the 142 rows within three lines, `getstatic` is **18 of 18
ours-too-high**, `checkcast` 14 of 14 low, `invokeinterface` 9 of 9 low, and the
call bucket as a whole 37 low against 10 high.

**Two of the three perfect buckets are one class**, though -- 5 of 14
`checkcast` and 5 of 9 `invokeinterface` are `main$ex_triage`, and 14 of 26
`invokevirtual` are `core$generate_class$emit_forwarding_method__1`. The one
bucket that is both perfect and spread is `getstatic`: 18 rows over 12 classes.
It is `InvokeExpr`'s own row, written **before** the callee is loaded, so it sits
on the `getstatic const__N` and not on the `invokeinterface` that `lineOf` reads.

The rule that follows is kind-gated rather than positional -- for an
`IFn.invoke` invocation take the row at the range start -- and scored
**5 reachable classes against 1 at risk**, the best ratio this front has
produced. Built as `CloiureBody.calleeLine` and measured:
**`class=2718 differing=97 -> 98`, 0 gained and 1 lost**, radius three files. The
loss is `cloiure/core$every_QMARK_`, the single at-risk class the score named.

**None of the five reachable classes closed, and that is the finding.** They
carry two to four wrong rows each from *different* causes -- `main$repl`,
`core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1` and its `$fn__1`,
`core$with_open`, `repl$doc` -- so moving the one row this predicate reaches
leaves every one of them differing, while the one class it could break was
byte-identical and broke. At 97 the residue is diffuse enough that a rule
reaching one row per class closes nothing: the class verdict is one bit and
almost every remaining class has more than one cause in it.

That is the fourth and last reading of `lineAt` refused. The tie-break stays
`>= at`, the offset stays the range start, `lineOf` already reads the invoke, and
the opcode classifies correctly without being actionable.

## Pinning a closure arity's whole form the way a spec method's is pinned (2026-09-08)

`CloiureForms.members` pins a `deftype`/`reify` method by `methodName params
body` and that gained a class with nothing lost. The identical one-line change in
`CloiureBody.closureForms` -- `pin(bodyLine(target, entry), params + " " + body)`
in place of `params + " " + pin(bodyLine(target, entry), body)` -- **gains 1 and
loses 10**: `class=2718 differing=95 -> 104`, gaining
`cloiure/core$some_fn$sp1__1` and losing `core$fn__15`, `core$fn__16`,
`pprint$fn__26$fn__{2,3,4,5}`, `pprint$fn__28`, `pprint$fn__35$fn__1`,
`pprint$fn__43` and `test/tap$print_diagnostics$fn__1`. Radius 26 emitted files.

**The two lines are not the same line and that is the whole of it.** A spec
method's name row and its body row are the same source line, so pinning the whole
form moves nothing. A `fn` arity's `bodyLine` is the **body's** line and its
parameter vector belongs on the `(fn` line above it, so the whole-form key drags
`[fdecl]` down to the body's line and pushes the body's own break one line
further:

```
-(let [asig (fn [fdecl]
-(let [arglist (first fdecl) …
+(let [asig (fn [fdecl] (let [arglist
+(first fdecl) …
```

`core$fn__15` goes from `line 132` to `line 133` at all four of its rows.
`some_fn$sp1__1` is still a duplicate key and still wants a fix; the key has to be
unique **without** including the parameter vector -- the arity's own line rather
than the form it opens.

## Bounding `insideArm`'s next-row substitution by the exprent's own range (2026-09-08)

**`lineAt` has a fifth reading in the tree and nobody had named it.** Beside the
last-row-at-or-before rule, `lineAt` ends with

```java
if (at >= 0 && next > 0 && this.insideArm(at, offset, nextAt)) {
    return next;
}
```

so when the preceding row lies *outside* an if-arm that contains the offset, the
line taken is the **next** row rather than the preceding one. That is what
produces the `let`-binding break. In `cloiure/core$asm_type`, `(str c)` occupies
pc 123-126 inside the else-arm [119,192); the preceding row is `662: 113`,
outside the arm, so `lineAt(123)` returns the arm's first row, `665: 127`. The
emitter then cuts `(let [strx ` from `(str c)`, and everything below moves one
line down.

Bounding the substitution to rows inside the expression's own bytecode --
`lineAt(offset, limit)` with `nextAt <= limit`, and `lineOf` passing
`e.bytecode.length() - 1` -- **gains 0 and loses 2**: `class=2718 differing=95 ->
97`, losing `cloiure/core$get_proxy_class` and `cloiure/core$sequence`, radius 10
emitted files. It does remove the break: `asm_type` comes back
`(let [strx (str c)] (cloiure.asm.Type/getObjectType ^java.lang.String (.replace `
on one line. It does not close the class -- the wrong row moves from
`665: 182 -> 664` to `664: 182`, because `(.replace …)` then wants a cut to 665
that does not fire -- and `core$slurp` and `cloiure/zip$up` do not move at all.

**So the arm substitution is load-bearing and this is not the bound it wants.**
Any successor has to say which row inside the arm an expression with no row of
its own should take, and the answer is not "one inside my own range".

## `insideArm` is worth two classes and no reading of it is worth more (2026-09-08)

The census is `doc/tables/2026-09-08-insidearm-census.md`. `lineAt`'s arm clause
decides **677 sites in 119 classes**, **594 of them in classes that are already
byte-identical**. Three alternatives were built and measured against master at
95:

| build | `differing` | gained | lost |
| --- | --- | --- | --- |
| bounded to the exprent's own bytecode range | 97 | 0 | 2 |
| `next - 1` when it stays above `prev` | 95 | 0 | 0 |
| disabled entirely | 97 | 0 | 2 |

The two lost are `cloiure/core$get_proxy_class` and `cloiure/core$sequence` in
every case, so the whole predicate is worth exactly two classes and the bounded
variant was a full disable at every site that decided anything.

**Do not try to correct the overshoot.** Joined to the shipped source, the 65
decidable decisions want `prev` **0** times, `next` 22 and a line strictly
between the two **43** times -- and that in-between line carries no row anywhere
in the class, which is why it lies between two rows. There is nothing in the
class file to recover it from. `prev + 1`, `next - 1` and the midpoint all score
below `next` (29.2%, 23.1%, 18.5% against 33.8%).

**And a wrong decision in a differing class is not that class's cause.**
`next - 1` puts `core$add_annotations`' and `core$filter$fn__2`'s rows exactly
where the reference wants them and closes neither; `add_annotations` differs in
its `LocalVariableTable` gensym names, `temp__1__auto__1` against
`temp__2__auto__1`.

## The `#_`-discarded form that mints a gensym (2026-09-08)

`cloiure/main$repl_opt$fn__1` differs from the reference in **nothing but one
`LocalVariableTable` name**, `p1__4_SHARP_` against `p1__6_SHARP_`, and it cannot
be closed. `p1__N_SHARP_` is the reader's `#()` argument gensym, numbered by
position within the compilation unit, and `main.clj` reaches `repl-opt` at line
523 having read six `%`-using `#()`: 202, 257, 258, **294**, **334**, 523. Lines
294 and 334 are both inside a `#_`-discarded form -- `nil #_(with-out-str …
(fn [probs] (map #(dissoc % :in) probs)) …)`. The reader reads them, mints
`p1__4_SHARP_` and `p1__5_SHARP_`, and discards the form, so no class file
anywhere records that they existed. Our emitted `main.clj` has four such `#()`
and gets `p1__4_SHARP_`.

The only thing that would close it is renumbering `#()` argument gensyms per
form rather than per unit, which renames them across the whole library and is the
scope decision `9d524ebf` already priced.

## Four anchors for the popped statement binding, all inert (2026-09-08)

The mechanism is confirmed on all seven classes and one is priced at a close by
hand patch, but **four attempts to reach it from `ifCore` are inert at radius 0**
and none of them is the site. Recorded so the next round does not repeat them:

| anchor | result |
| --- | --- |
| `poppedBinds().get(is.getStartEndRange().end + 1)` in `ifCore` | 94 -> 94, radius 0 |
| `poppedBinds().get(stats.get(i + 1 + skip).getStartEndRange().start - 1)` | 94 -> 94, radius 0 |
| `boundJoin(fallTo, …)` at the three `joinArm(out, after.get())` sites and `joinArm(iff, after.get())` | 91 -> 91, radius 0 |
| `boundJoin(fallTo, …)` at the remaining three `joinArm` sites in `ifCore` | 91 -> 91, radius 0 |

`boundJoin` degrades to `joinArm` when it finds no name, so the last two are
strict widenings that fired **nowhere** -- which says `pprint$base_str`'s
`(do (cond …) (apply str …))` is **not built by `ifCore`'s join at all**. The
traced facts are that `poppedBinds()` for that body is `{99=xlated_val}`, the
`if`s `ifCore` sees have ranges `[35,80]` and `[13,35]`, and the statement whose
range ends at 98 is the `:else` arm.

**So stop guessing among the `(do ` builders and instrument them.** There are
eleven `discarded(` call sites and fourteen `"(do " +` constructions in
`CloiureBody`; tag each with a marker, run one per-unit decompile of
`cl_format.clj`, and read which one emits `base_str`'s `do`. That is one build
and one two-minute run, against four full measurements spent so far.

## The popped binding's anchor is found; the arms are the blocker (2026-09-08)

**`Rest` was the wrong plumbing and the offset is available without it.** For
`pprint$base_str` the statement list at the binding site is
`stats=[13-35 35-80 80-98 98-99]` with `next=1` and `is=13-35` -- traced -- so
every anchor derived from `is` or from `next` misses, which is what the four
earlier inert anchors were saying. **The pop at 99 is `stats[2].end + 1`**, and
`stats[3]` is `98-99`, the pop as a statement of its own. Scanning `stats` for
the unique statement whose `end + 1` is a `poppedBinds()` key finds
`xlated_val` exactly.

Four more measurements were spent on it and all four are `90 -> 90`:

| change | result |
| --- | --- |
| `poppedTail` = `stats.get(next - 1).end + 1`, falling back to `is` | 0 gained, 0 lost, radius 0 |
| `poppedTail` = the unique statement in `stats` whose `end + 1` is a key | 0 gained, 0 lost, **radius 1 file** |
| the same, plus suppressing `discarded(at)`/`discarded(bt)` in `ifCore` | 0 gained, 0 lost, radius 1 |
| the same, plus a `(let […] …)` return at the statement-sequence join | 0 gained, 0 lost, radius 1 |

**The `let` comes out right and the value does not.** The scan produces
`(let [xlated_val (cond (float? val) (do (bigdec val) nil) … :else nil)] (apply
str …))` where the source has `:else val`, so the binding is in the right place
around a value that is already `nil` in every arm.

**And the emptying is not `discarded()`.** With the gates in place, a stack trace
from inside `discarded(String)` filtered to `(if (float? val)` prints **nothing
at all** -- the function is no longer called for that form -- and the arms still
read `(do (bigdec val) nil)`. So the arm's own rendering appends the `nil`,
which is a different mechanism from the one this round was chasing and wants its
own trace. The anchor above is correct and should be reused; what has to change
first is that the arms of a bound `if` keep their values.

## `destmap_STAR_`'s second `_`: two more guesses, both inert (2026-09-08)

The site **is** reached -- traced `DTAIL stats=[1221-1351 1351-1356] keys={171=_,
1356=_}` -- and the pop at 1356 is the `end` of the statement `[1351,1356]`
rather than `end + 1`, which is what `poppedTail` asks for. Two changes were
built on that reading and **both are inert, `87 -> 87` at radius 0**:

| change | result |
| --- | --- |
| `poppedTail` accepts `at.end` as well as `at.end + 1` | 0 gained, 0 lost, radius 0 |
| the same, plus letting `_` past the `scope`/`lets` checks so it can repeat | 0 gained, 0 lost, radius 0 |

So neither the offset nor the guard list is the blocker, and `readsFree` is not
it either -- `count` is token-aware, so the `_` inside `defaults_as` and
`and__1__auto__` does not match.

**That is the third time in this session that guessing followed a trace instead
of extending it.** The trace showed which *statement list* is visited; it did not
show which branch of `ifCore` runs for it or what that branch returns, and that
is one more print at the same place. The next round should put it there rather
than derive a third offset. `core.clj:4591` is
`_ (and new-or-code (not= …) (throw …))`, so the value is an `and` chain whose
result is popped and whose read is the clearing triple on **the same slot 27 the
row re-binds**.

## The `let`-merge for ATTR's three: the `join` mechanism excludes the shape (2026-09-09)

The evidence is all present and the mechanism still refuses. `MERGES` is built
from consecutive `LocalVariableTable` entries of one run whose scopes end at the
same offset, and simulating it over `core$destmap_STAR_`'s reference table gives
a 27-name run and **48 pairs including `defaults_as _`** -- exactly the join the
class needs, since our text is `(let [gmap … defaults_as (:defaults b)] (let [_
(if …) b … ] …))` where `core.clj:4482-4602` writes one `let`.

Two changes were built on that and **both are inert, `87 -> 87` at radius 0**:

| change | result |
| --- | --- |
| `mark`'s merges test keyed on the outer vector's **last** binding rather than `bound(f)`, and on `bindings(f)` rather than `isLet(f)` | 0 gained, 0 lost, radius 0 |
| the same, plus accepting the inner `let` when it **is** the body rather than only behind a `do` | 0 gained, 0 lost, radius 0 |

The first was necessary -- traced `MARK last=defaults_as inner=null
innerBindings=false has=true msize=48`, so the pair is in `merges` and
`trailing` returns **null**. The second addressed that and changed nothing,
because **the consumer refuses the same shape**:

```java
if (stats.isEmpty() || at == body || !at.join || !bindings(at) || at.split || …)
```

`joined` requires statements before the inner `let` **and** `at != body`. The
whole `join` mechanism is for a `let` that follows some statements; a direct
chain `(let [A] (let [B] …))` is outside it by construction, presumably because
`CloiureBody`'s own `above` accumulation normally produces one vector for that
case.

**So the fix is not in `mark` or `trailing`.** The popped-binding sites emit a
fresh `"(let [" + name + " " + value + "] " + rest + ")"` string; they should
instead accumulate into the enclosing binding vector the way `hoisted` does with
`above`, so the shape is right when it is built rather than merged afterwards.
Either that, or `joined` gains the empty-`stats` case -- and the print that
decides which goes at `joined`'s guard.

## `join` does not carry across a rebind, and `fixed_float` is not a new question (2026-09-09)

**The second axis has nothing more on it.** `carry` copies `join` on exactly the
same terms as `split`, and `join` predicates on identity the same way, so the
`rebound` guard was applied to it as well: **`84 -> 84`, 0 gained, 0 lost, radius
0**. `carry` never carries `join` onto a rebuilt form whose bound symbol changed,
so the flag/span distinction found for `split` is a single site rather than a
family. One measurement, and it closes the question.

**And `pprint$fixed_float` is the same mechanism, not scope extent as a separate
one.** Its two rows are the same start and five bytes shorter --
`fixed_repr` 659 against 664, `prepend_zero` 646 against 651 -- and printing the
bytes at the end shows what the five are:

```
1472: pop   1473: aload 7   1475: aconst_null   1476: astore 7   1478: areturn
```

the clearing read of `navigator` that `cl_format.clj:711` writes as the `let`'s
last body form. The reference's `fixed_repr` scope runs through it; ours stops
before it, because `fixed_repr` sits in an inner `let` whose body is only the
`(if …)` while `navigator` belongs to an enclosing one. **Merging them extends
the scope by exactly those five bytes**, and `MERGES` already carries
`expanded fixed_repr`, `fixed_repr fixed_repr` and `fixed_repr prepend_zero`
from the reference run.

So the class wants the same `let`-merge that closed the other three, refused for
a reason `rebound` does not cover. The next print goes at the same guard --
`bindings(body) || body.split || body.mark` -- for this class rather than for
`destmap_STAR_`.

## `fixed_float`'s middle `let`: the walk was not the only thing (2026-09-09)

The print at the loop shows the `do`'s two kids and settles what `stats` should
hold:

```
LOOP kid 1/2 bindings=true  join=false split=false |(let [fixed_repr (if (and w d …|
LOOP kid 2/2 bindings=false join=false split=false |navigator|
```

So the merge candidate is kid 1 and `navigator` must be appended to the merged
body, since `joined` builds `(let [f-binds… at-bind (do stats… at-init)]
at-body)` and would otherwise drop it. **But `join` is `false` on the candidate**
-- `mark` never set it, because `trailing` has the same last-kid walk and returns
`navigator` too.

Both were changed together and it is **inert, `84 -> 84`, radius 0**: `trailing`
gained a search for a `let` among the `do`'s middle kids, and `joined` gained the
same search plus an `after` list appended to the merged body as `(do at-body
after…)`. Shape-checked against the round's own rendering, so the build is what
the decompiler emits.

Something further up still refuses. `mark`'s merges branch is gated on
`isLet(f)`, a **single-binding** vector, and by the time this form is marked the
outer `let` may already carry several bindings -- the same requirement that
defeated the first attempt at `destmap_STAR_` two rounds ago and that `rebound`
sidestepped rather than removed.

**`fixed_float` has now had three rounds, each producing a correct refinement --
a different mechanism, then the same one, then the same one blocked in the walk,
now the walk and one more gate.** It is one class, and the LINES tail is nineteen
one-placement classes across seventeen heads. Handed to the tail.

## The `->` inverse, priced at last (2026-09-09)

Carried unpriced for several partitions and now scored. A `->` resugar fires
wherever a call's first argument is itself a call; the emitted tree has **2294
such sites across 42 files**, 620 of them in `cloiure/core.clj` alone, against
**60 `(-> …)` and 8 `(->> …)` forms in the shipped sources** -- **3.1%
precision**, and the 2200-odd wrong firings land overwhelmingly in classes that
are already byte-identical, since only 81 of 2718 differ at all.

**And there is nothing to discriminate on.** Every macro inverse that has landed
had a trace in the class file: `defdirectives` a unique expansion shape,
`when-let` a baked `temp__N__auto__` whose stem names the macro, `loop` its
discarded test-`destructure`, `cond->` a `(gensym)` at expansion time. `->` is a
pure syntactic rewrite -- no gensym, no distinct row, no shape the expansion does
not have -- so **the class file cannot tell a `->` from the nesting it expands
to**. `java/io$escaped_utf8_urlstring__GT_str` is the one class that wants it and
it goes to the write-off column.

**`cond->` is not in this write-off.** `core.clj:7782` binds `(gensym)`, so the
expansion mints a `G__N` and rebinds it through the chain -- a
`LocalVariableTable` discriminator. 18 `(let [G__N …]` sites in the emitted tree
against 5 source uses, and the full `(if test (…) G__N)` rebinding shape is
narrower still. Two differing classes want it: `reflect$typesym` and
`main$ex_triage`, the latter using `cond->` four times.

## The `quoted` sink refusal is not what hoists `hinted-target` (2026-09-09)

Scored before building, and the score refused it outright. `CloiureBody.sunk`
ends with

```java
if (start == 0 || earlier >= mine && (quoted || …)) {
    return null;
}
```

and `quoted` is set when the sink target lies inside a `seq`/`concat`/`list` --
a syntax quote. Loosening it looked right, because `core_deftype.clj:215` nests
`(let [hinted-target …] …)` inside a `~@` **unquote-splice**, which is evaluated
rather than quoted, and the flag does not distinguish the two.

**Instrumented over a whole-module decompile, that refusal fires at 4 sites in 2
classes and both classes are byte-identical**: `core$for$emit_bind__1` and
`core$condp`. **No differing class is behind it.** So the loosening would risk
two matching classes for nothing, and `emit_defrecord$ilookup__1`'s hoist does
not come from here at all -- `sunk` either is not consulted for it or a different
guard refuses first.

**The finding it was built on still stands**: `ObjExpr` records first-reference
order in the field order, the reference says `base_fields, tagname` against our
`tagname, base_fields`, and our emitted `let` wraps the whole `conj` where the
source nests it in the `getLookupThunk` quote. What is refuted is the
*attribution* of that hoist to `sunk`'s `quoted` guard, which I asserted without
tracing it. **The next step is a print at whatever builds that `(let [hinted_target …]`
wrapper**, which is the same "name the caller, do not infer it" the last several
rounds have turned on.

## Letting `fn` break `sunk`'s walk: 31 byte-identical classes against one (2026-09-09)

Scored before building and refused on the number. Instrumenting the walk's
`UNSUNK` refusal over a whole-module decompile gives **27438 refusals in 492
classes**, and by head:

| head | sites | classes | differing | **matching** |
| --- | --- | --- | --- | --- |
| `let` | 22877 | 378 | 44 | 334 |
| `do` | 2963 | 110 | 19 | 91 |
| `if` | 1401 | 121 | 17 | 104 |
| **`fn`** | **67** | **32** | **1** | **31** |
| `loop` | 66 | 30 | 3 | 27 |
| `recur` | 33 | 9 | 1 | 8 |
| `throw`, `try`, `proxy`, `reify` | 31 | 10 | 1 | 9 |

**The `fn` row is 31 byte-identical classes against one differing.** Letting it
break the walk the way `let` does would touch 32 classes to reach a single one --
`core$emit_defrecord$ilookup__1`, whose cascade is five -- so the trade is 31 at
risk for at most 5, on the wrong side of every bound this seam has: 5-to-1 was
accepted, 21-to-5, 56-to-6 and 1822-to-11 were declined.

**And no other head is better.** `loop` is 27-to-3, `if` 104-to-17, `do` 91-to-19,
`let` 334-to-44; every one is dominated by classes that already match, which is
what an `UNSUNK` list is for. The guard is doing its job.

**So the five classes are closed with a number**: `core$emit_defrecord`,
`core$emit_defrecord$ilookup__1`, `core$with_open`, `reflect/AsmReflector$fn__6`
and `test/junit$message_el`, all downstream of one `let` that `sunk` correctly
refuses to move into a closure. The diagnosis is complete -- `oneExprentAt`'s
assignment arm renders it, `sunk` refuses in the walk at `fn`,
`core_deftype.clj:215` puts the source's `let` just above the `mapcat` -- and the
population says the refusal should stay.

## The `cond->` inverse over a nested `let` chain: built, measured, reverted (2026-09-09)

**It works, it emits exactly what the source writes, and it costs 36 rows for
nothing.** `condThread` was extended to walk a chain of nested single-binding
`let`s -- twenty lines, `shape ok`, and all four of `main$ex_triage`'s `cond->`
forms invert, including `main.clj:232`, which comes out `(let [{…} data] (cond->
…))` because the bottom-up walk reaches the inner `let` first and needs no
`plainGensym` relaxation at all. Gated: **`class=2718 differing=80`, 0 gained
and 0 lost**, and `main$ex_triage`'s wrong rows go **38 -> 74**.

**The inverse destroys the gensym that was disambiguating the keys.** Before it,
`main.clj` renders five textually distinct clauses -- `(assoc G__2 …)`,
`(assoc G__3 …)`, `(assoc G__4 …)`, `(assoc G__6 …)`, `(assoc G__8 …)` -- and
each is a unique key that places. After it they are one text occurring five
times, and the print at `hits()` says:

```
HITX spots=5 all=[232, 239] place=232 bound=266 key=(assoc :cloiure.error/source (cloiure.main/file-name sou
```

Five occurrences against **two** recorded lines, so `skip = 3`, the guard
`skip + skip <= spots.size()` is `6 <= 5` and fails, and **the whole key places
nowhere**. Every clause then falls to the line the `cond->` head opens on.

Carrying the rewritten node's span in `threaded` -- `carry(a, built('(', kids))`
so `rekey` can move the placement -- was tried and is **byte-for-byte inert**:
the row set is identical with and without it. The line the reference wants for a
clause is on the `(if …)` node the rewrite consumes, not on the `(assoc G__N …)`
node it rebuilds.

**So this is buildable, and only after the duplicate-key channel is.** The
change is kept in this note rather than in the tree; it is twenty lines in
`condThread` -- collect the chain by walking `deep.kids.get(2)` while it is a
`let` with one binding named `g`, then run the existing loop over the collected
chain and take the body from the deepest `let`.

**Overturned on 2026-09-13, and the last sentence was the whole of it.** The
duplicate-key channel is not a channel to be fixed but a **duplication to be
removed**: the five colliding keys are four `case` copies of one source arm plus
one, and the copies exist only because the gensym made them textually distinct.
The inverse deletes the gensym, the arms become equal text, `CloiureSugar
.caseArms` merges them into one key list, and the key occurs once. Built as
three new functions -- `condChains` (post-`merged` walk), `caseArms`,
`condSplit` -- with `condThread` unchanged and `threadLow` supplying the
rebuilt form's line: `class=2718 differing=14 -> 13`, 1 gained and 0 lost,
`cloiure/main$ex_triage` byte-identical. The inverse **alone** reproduces this
note's result and is worse than it reads here -- 400 javap lines against the
base's 66 -- so the two halves are not separable and neither is worth building
without the other. `doc/RULES.md`, "The other four `cond->` chains".

## `settled()`'s longest non-decreasing subsequence: 1 gained, 12 lost (2026-09-09)

`CloiureWriter.settled` keeps the first suffix of a cut list, by line, that is
monotone non-decreasing. On `core.clj`'s `(let [… (with-open …)] (def
*cloiure-version* …))` that is **one cut of thirty-one**, because a hard cut at
position 8 -- the form's own `(let [` -- wants line 7259 where the form opens at
7248, so nothing below 7259 can be kept.

Replacing the suffix choice with the **longest non-decreasing subsequence** is
the maximal alternative: keep as many cuts as can be honoured in order. Twenty
lines, `shape ok`, and it gives that form exactly the reference's shape. Gated:
**`differing=89` from 78 -- 1 gained, 12 lost.** `core$fn__82$fn__1` closes;
`core$reify__1` through `__8` and `java/io$fn__20` through `__23` break.

**So the cuts `settled()` discards are wrong rather than merely unreachable**,
twelve classes' worth, and its conservatism is load bearing. Do not widen it.
The class it fails is failing on a placement -- a hard cut on the form's own
`(let [` claiming a line eleven below the form's opening -- and wants that fixed
instead.

## The atom lift on a firm host: a real defect, completely inert (2026-09-09)

`CloiureWriter.Fn.cuts`'s atom-lift loop raises a host cut's line to an atom's
when the host's line equals its *enclosing* form's, reading that equality as "the
host's line is inherited". For a top-level `let` the emitter writes a synthetic
`((fn [] …))` wrapper whose line is necessarily the same, so the test is
satisfied by construction and the host's own **exact** row is overwritten:
`LIFTX put host=8 was=7248 now=7259` on `core.clj:7248`'s `(let [properties …)`,
whose key is placed correctly at 7248 with `exact=true`.

Guarding it with `&& !firm.contains(host)` -- an exact placement is the form's
own row -- is one clause and `shape ok`, and gates at **78 with 0 gained, 0 lost
and the emitted tree byte-identical**. The lift's outcome changes nowhere in the
module. Not landed: an inert change is not worth a rule. Recorded here so the
next symptom costs a lookup.

## `doseq`'s `:when` recovered in the sugar: 1 gained, 3 lost (2026-09-09)

`repl.clj:126` writes `(doseq [m ms :when (and …)] (print-doc m))` and we emit
`(doseq [m ms] (if (and …) (print-doc m) nil))`, which is why `cdelta.py` calls
`repl$find_doc` **`RECURSHARE` at −3**: a `:when` modifier compiles to a `recur`
in *each* arm and a plain `if` body to one shared recur, and the three missing
clearing stores ride on the skip path.

Recovering it is nine lines in `CloiureSugar.doseq` -- peel `(if test X
(recur…))` off the walk copy into `:when test` before `derecur` runs -- and the
emitted `repl.clj` then matches the source exactly. Gated: **`differing=79` from
77, 1 gained and 3 lost.** `repl$find_doc` closes; `core$add_annotations`,
`test$test_vars$fn__1` and `test$test_vars$fn__2` break.

**The two source shapes are identical in the tree the sugar sees.**
`test.clj:711` writes `(doseq [v vars] (when (:test (meta v)) …))` -- a `when` in
the **body**, not a modifier -- and `ifCore` renders a continuation into each arm
by design, so both shapes arrive at the sugar as
`(if test (do B (recur …)) (recur …))`. `derecur` collapses both to
`(if test B nil)`, correctly, and no predicate over that tree can tell them
apart.

**The evidence exists and it is in the bytecode, not the tree.** The reference
for a real `:when` carries the clearing stores in the skip path and the
`when`-in-body shape does not, which is exactly what `cdelta.py`'s `RECURSHARE`
column reports. Deciding it therefore belongs in `CloiureBody`, where the
instruction sequence is still visible, and not in a sugar that reads rendered
text -- and a marker in the text is forbidden. Do not retry this in the sugar.

**Overturned 2026-09-13, by taking exactly that route: `42 -> 41`, 1 gained, 0
lost.** `CloiureBody.whenArms` is `armsRecur` with its null clause inverted and
the answer is carried to the sugar on a text-keyed thread-local under `note()`
semantics, read through `Form.src.substring(start, end)`. Scored first: 49
`doseq` bodies reach the matcher, 6 resolve the key, 1 answers true. The three
classes this entry lost all answer false. `doc/RULES.md` and
`doc/tables/2026-09-13-when-arm-continuation.md` have it.

## Firing a class-form's cut when the cursor is already on its line (2026-09-09)

The free-no-op carve-out says `emit`'s `cut[1] > out.line` is free only when the
sub-form's own line is not what the class file records, and for a `fn` it is.
The change that follows -- fire the cut anyway when the form becomes a class --
**reaches exactly one class and moves it the wrong way**.

`main$repl$fn__2` wants 416 and gets 417. Its cut carries 416 and the cursor is
already on 416, so firing emits a newline, lands on 417, and puts `(fn []`
there -- which is the line the class already records. What the class wants is
the whole `(fn [] (.atLineStart …))` **on** 416, that is, the *body's* cut at
417 suppressed. The rule would have to suppress a cut rather than fire one, and
it would be scored against the 10308 no-ops from the wrong side.

Refused without a build, in one probe run. The other three classes of the group
it was aimed at are the `lineAt` inheritance, the duplicate-key channel and the
2130 lost cuts -- none of them in `emit`.

## Two narrow guards for the last singles (2026-09-09)

**"Do not merge a binding pair that `SPLITS` also names"** -- the narrow form of
`rebound` for `pprint$capitalize_word_writer$fn__3`. Instrumented at the `MERGES`
loop: **`BOTHX 0` against `ONLYM 719`** in `cl_format.clj`, so the sets are
disjoint and the guard is inert. And `c mod_c` is not in `MERGES` at all: the two
source `let`s are flattened by the sugar's `let`-folding, not by that machinery.

**A `set!`-specific `lineAt` reading** for `core$_cache_protocol_fn`, whose
statement bytecode starts at 194 with the last row 598 while its own row is the
`dup_x1` at 216. The emitted tree carries **45 `set!` sites across 25 files**,
matching the library exactly, and one is in a differing class: **1 to gain, 44 at
risk**. The `insideArm` census had the same arithmetic -- 594 of 677 sites in
byte-identical classes, worth two -- and this is worse. Refused without a build.

## The `__auto__` counter tolerance for `for` (2026-09-09)

`autoCounted` at `forComp`'s guard alone -- narrower than the wide `autoNamed`
change, which measured 1 gained and 4 lost -- gates at **78 from 74: 0 gained, 4
lost.** `pprint$unzip_map` and its three nested classes break.

**The emitted source is the library's own text.** With the tolerance,
`utilities.clj:58` reads
`([m] [(into {} (for [[k [v1 v2]] m] [k v1])) (into {} (for [[k [v1 v2]] m] [k v2]))])`
against the source's identical two lines. `unzip_map`'s javap output is
identical **including pool indices**, and the whole difference is two rows:
`line 59: 40` and `line 59: 46` against our 58, because the source writes the two
`for`s on separate lines and we write them on one.

**Correct source, wrong lines** -- the `{}`-for-`EMPTY` shape, and closed on the
same terms. The `dotimes` counter result does not transfer to `for`, and the
distinct-stem-versus-nested question does not decide it either.

## A cut at a doubled pc (2026-09-09)

Nine classes would close if the second `LineNumberTable` row at a doubled pc were
reproduced -- `format_logical_block`, `reducers$cat`, `compile_format$fn__1`,
`pretty_character`, `array_map`, `with_open`, `inc_s`, `rtrim`,
`translate_param` -- and seven of the nine are `cond` forms whose first clause
the reference puts on the line after the head.

**Scored over the whole AOT half it is the family's own population.** 26
differing classes carry 67 doubled pcs and we get **33** wrong; **396 matching
classes carry 447 and we get every one right**. A cut conditioned on "this
position carries two rows whose lines differ" touches 514 decisions to fix 33 --
the `set!` reading's arithmetic at a larger scale. Refused on the same terms.

The only route to the nine is a property separating the 33 from the 447, and
"the doubled pc is a `cond` head" does not: matching classes carry `cond` forms
whose clauses we place correctly. A condition amounting to *already being wrong*
is not a rule.

## `dotimes`'s `after` wrapper is not the `doseq` wrapper's twin (2026-09-09)

`CloiureSugar.dotimes` ends with the same `(do <dotimes> <continuation>)` shape as
`doseq` and the same `seq.add(out)`, so after the `doseq` carry landed the
obvious next move was `seq.add(folded(f, out))` there too, aimed at
`core$generate_proxy$gen_method__1`, whose whole difference is 4 rows,
`core_proxy.clj:110 -> 108`. It is **inert**: `diff -rq` over a whole
`cloiure.core` per-namespace decompile is 0 files, before and after. `dotimes`
already assigns `out.src/start/end = tail.*` explicitly, so `carry` -- which only
fills a null `src` -- changes nothing but the `folded` flag, and `rekey` was
already reaching its span branch.

The cause is one layer up and is a text-key collision between two nested fns that
render into one text. `gen-bridge` (`core_proxy.clj:67`) writes
`(dotimes [i (count ptypes)] (. gen (loadArg i)))` at **77** and `gen-method`
(`:85`) writes the same head with a second body statement at **110**:

```
KEYX line=77 at=1691 sec=[77, 110] key=(dotimes [i (count ptypes)] (.loadArg … gen i))
KEYX line=77 at=3806 sec=null      key=(dotimes [i (count ptypes)] (.loadArg … gen i) (cloiure.lang.Compiler$HostExpr/emitBoxReturn …
```

The two-statement key is recorded at 77 and the one-statement key's `seconds`
carries both 77 and 110, so a line belonging to one body reached the other body's
key. Cost: one build and one per-namespace decompile.

## `core$generate_proxy` does not close on lines or names (2026-09-09)

With the `doseq` span carry and the multi-group merge its `LineNumberTable` and
`LocalVariableTable` are both byte-identical to the reference and the class still
differs, in 66 `javap -v` lines that are **constant-pool order alone**: Clojure
interns a `let`'s local names when that `let`'s body ends, and `(. cv
(visitEnd))` sits inside our `let` and outside the source's, because it is the
last `doseq`'s continuation and `ec50ff17`'s `(do <loop> <continuation>)` holds a
continuation inside the enclosing form. Anything aimed at this class from the
placement side is finished; what is left is the `peeled` extent.

## Tracing a wrong placement at `record()` when it never went through `record()` (2026-09-09)

`core$generate_proxy$gen_method__1`'s `dotimes` was placed at 77 where the class
wants 110, and the obvious instrument -- a stack trace inside
`CloiureBody.record(String, int)`, filtered to that form's text -- printed
**nothing**, on a per-namespace decompile that reproduced the emitted file
`cmp`-identically. The line had not been recorded at all: it arrived through
`CloiureSugar.rekey`'s own `places.putIfAbsent`, which is a fourth write path
beside `record`, `pin` and `move`. The trace had to be moved to the three write
sites in `rekey` before it named anything. Cost: one build and one per-namespace
decompile.

**And the first trace that did fire read like a cross-file leak and was not.**
The same key was written at 241 from one `writeClass` invocation and at 77 from
another, which looks exactly like one body's line reaching another's map;
`genclass.clj:241` writes a byte-identical `dotimes` and is a different `places`
map entirely. The stack's `writeClass` line number is what separates them.

**The third mistake was choosing the print's filter from the symptom's own
text.** The `earliest` dump was filtered on `loadArg`, the innermost call of the
form that was misplaced, and the key that actually decided the placement is
`(count ptypes)` -- `earliest` takes the sub-form at the **earliest position**,
which is the binding vector's init and not the body. Filter such a print on what
the walk visits, not on what the defect looks like.

## The `lifted` propagation without a bound, and `core$generate_proxy`'s byte-identical `LocalVariableTable` (2026-09-09)

Two corrections from the round that closed `core$generate_proxy`.

**The class did not have a byte-identical `LocalVariableTable`.** The entry
above, "`core$generate_proxy` does not close on lines or names", says its
`LineNumberTable` and `LocalVariableTable` are both byte-identical and 66
`javap -v` lines are constant-pool order alone. The `LineNumberTable` was; the
`LocalVariableTable` was not. `javap -p -v` at `1ecb03d9` is **82** lines, of
which **28 are `LocalVariableTable`**: all 14 entries have a matching start and a
length 24 bytes long. The pool order is a *consequence* of that -- Clojure
interns a `let`'s locals when the body ends -- rather than the whole of the
difference. Reading a diff for its largest block and naming the cause from that
block is what produced the wrong half of the sentence; `diff | grep -c` per
attribute is what corrects it.

**Propagating the lift at any position in the `do` walk costs more than it
gains.** `CloiureSugar.shrunk` lifts a `let`'s trailing statements out when
`rows()` says the scope closed before them, and where `rows()` reads `{-1,-1}`
it propagates from a deeper lift instead. Propagating wherever `at.lifted` is
true, at any depth of the walk, makes the enclosing
`(let [cv ... gen-method ...] ...)` of `generate-proxy` lift the same tail -- and
that `let` genuinely does contain `(. cv (visitEnd))` in the source. Built and
measured: `core$generate_proxy` goes from **82 `javap` lines to 96**, its 14
inner names now right and 17 outer names (`cv`, `pname`, `cname`, `ctype`, ...)
now wrong, `core$generate_class` from 5700 to 5753, and `cljhalf.sh` reads
`class=2718 differing=61 -> 61`, 0 gained and 0 lost. Requiring
`at == f.kids.get(2)` -- the lifted `do` must *be* the `let`'s own body -- is 1
gained and 0 lost. Cost: one build, one module decompile and one `cljhalf.sh`.

**And two offsets were guessed before the bytes were printed, in a function
written to read bytes.** `CloiureSugar.Form.start`/`end` are indices into the
rendered **text**, not bytecode offsets: the first gate compared `tail.start`
17613 against a scope end of 3132 and read true for the wrong reason. And
`CloiureBody.spans()` is filled from `expr(Exprent)`, so it holds **expression**
texts and no statement sequence at all -- `spans().get("(do (.visitEnd cv) [cname
...])")` is null, the walk therefore split one statement deeper at `[cname ...]`,
and `visitEnd` stayed inside the `let` with `differing=` unmoved. Descending the
`do` chain to the tail's first expression is the fix. Both were named by one
print each; neither is visible in the source.

## A per-namespace staging helper with a relative output path writes into the module (2026-09-09)

`.tmp/nsdec.sh` `cd`s into `build/modules/alliin.cloiure` before copying,
so a relative `$3` puts the staged classes **inside the module directory**. The
next whole-module decompile reads them, prints `ERROR: Skipping writing already
existing class`, emits `cloiure/core/reducers` twice, and `cljhalf.sh` reports
`class=2768 differing=160` where the truth is `class=2718 differing=61`. That is
a baseline wrong by 99 classes which reads exactly like a large regression.
`grep -c ERROR` on the decompile log is 0 on a clean run and was 24 on that one;
read it before believing any baseline.

## Hooking the loop's exit continuation in `CloiureBody`: five builds, no hook (2026-09-09)

`pprint$exponential_float` renders the loop's exit continuation inside the
exiting arm -- `(if (not incr_exp) (do (if w …) navigator) (recur …))` where the
source writes `navigator` after the loop -- and the hand patch that fixes it is
one form move. Finding the code that *builds* that string cost **five compile
cycles and six probe decompiles** and did not succeed.

Four anchors were guessed and all four were wrong. `loopValue`'s `curExitRest` is
not it: the loop reports `uses=0 exit=-1`, so the exit statement was absorbed
into the arm by the CFG structurer and the exit-rest path never runs.
`discards(d)`/`hoisted` is not it either: it looks for a discarded `aconst_null`
in the gap between the loop's range and the exit, and this loop has none -- its
arm value is popped *inside* the loop at 1654. `ifCore`'s `joinArm` in the
`thenFalls`/`elseFalls` blocks is not it: instrumented over `cloiure/pprint`, the
`b.startsWith("(recur ")` sibling test fires 26 times and never on this form. And
`ifCore`'s `thenFalls && elseFalls` `"(do " + discarded(stmt) + " " + seq(…) + ")"`
branch is not it: a print at that line fires 13 times in the whole namespace,
every one of them outside a loop.

A wrapper printing every `ifCore` return that ends in `" navigator)"` gives 21
distinct strings and **none of them is this one**, while the same predicate on
`loopValue`'s `form` matches -- so the builder is inside
`value(d.getFirst(), body)` and is not `ifCore`. It was not found.

Two things are worth carrying. The **census of loops with no exit statement** is
19 classes module-wide, of which only `pprint$exponential_float` and
`pprint$pprint_cond$fn__1` differ, so **17 byte-identical classes are at risk**
for any rule in this shape. And the discriminator such a rule needs is *not*
bytecode order: `(loop [] (if p (recur …) X))` lays `X` after the back edge
exactly as this continuation is laid out, and there `X` is the loop's value. The
only fact that separates them is that the loop is in **statement position** --
the exiting arm pops its value -- which is `stackBefore(exit) == 0`, and that is
unavailable when the exit statement has been absorbed.

**And the payoff was measured before the hunt and is zero**: the hand patch takes
the class to 0 instruction delta and 0 LVT delta and leaves three
`LineNumberTable` rows, `differing=60` either way. Price the hand patch first.

## Three extent classes priced by hand patch, two of them below zero (2026-09-09)

The `LocalVariableTable` extent census re-derived at 59 is **12 classes and 94
entries**, and seven of the twelve have identical instructions once `#N` and
`const__N` are normalised. Three of those seven were hand-patched to the source's
own shape and priced in one `cljhalf.sh` run --
`doc/tables/2026-09-09-extent-census-at-59.md` has the whole table.

**`core$generate_interface`: 3 classes lost, the class not closed.**
`genclass.clj:694`'s `dotimes` is followed by `(. mv visitEnd)` and we emit
`(let [n__2__auto__ (long (count pmetas))] (do (loop [i 0] ...) (.visitEnd mv)))`,
11 bytes long. That is `CloiureSugar.shrunk`'s shape and `shrunk` does not fire
on it. Lifting the tail out by hand does **not** close `generate_interface` and
makes `core$gen_interface`, `core$generate_interface$fn__1` and `$fn__2` newly
differ, because the lift changes what the `dotimes` resugar sees and with it the
generated class names. The target is the resugar recovering `dotimes`, not the
bare lift.

**`pprint$write`: 20 classes lost, the class not closed.**
`with-pretty-writer`'s `(let [base-writer# ... new-writer# ...])` belongs around
the whole `binding` -- the `push-thread-bindings` **and** the
`((^{:once true} fn* [] ...))` after it -- and we put it inside
`push-thread-bindings`'s argument, 23 bytes short. Hand patched to the outer
shape, `pprint/pprint_base__init` and nineteen `pprint` functions newly differ.
`liftedPush`/`bindSunk` already exist for this shape and the patch is not what
they want.

**`core$drop_while$fn__1$fn__1` does close, and the obvious guard is worth 0.**
`core.clj:2972` writes `(let [drop? @dv] (if (and drop? (pred input)) ...))` and
we sink the `let` into the `if`'s **test**; `drop?` runs 8/**85** in the
reference and 8/**39** in ours. Hand patched, 1 gained and 0 lost. But the rule
that sinks it is **not `CloiureBody.sunk`**: instrumented at its accept point over
the whole module `sunk` fires **74** times and sinks `remainder` 16, `offset` 16,
`iter__1__auto__` 14, `and__1__auto__` 8 and a tail of `temp__N__auto__` --
`drop?` in none. And the natural guard is unavailable there anyway: **48 of the
74 have no `SPANS` entry** for the text they sink into, and of the 26 that do,
**none** ends more than two bytes before the binding's `LocalVariableTable` end.
So "the sink target must not end before the scope does" is a guard that changes
nothing and would not have reached this class. Cost: one instrumented module
decompile.

## The three `formatter-out` sites in operator position that `sunkOperator` wins and loses (2026-09-09)

Of the five `formatter-out` expansions we place wrongly, two are `apply` in
argument position -- closed by `sunkArgument` -- and three are operator position,
`((formatter-out "~w~:i") keyw)`, `((formatter-out " "))` and
`((formatter-out "~w ~w ") ns kw)`. `sunkOperator` **succeeds** on the first of
those: instrumented, it prints `SOPOK` for `"~w~:i"` twice and the emitted text is
still `(let [...] ((fn ...) keyw))`, so a later or competing render wins. The
other two never reach its `operatorEnds` lookup at all. Neither is worth
following: `pprint_ns_reference$fn__1` carries 253 lines of instruction delta from
the `RECURDUP` arm-continuation family and cannot close whatever happens to its
two sites, and `$fn__3` would need its third site as well as the one
`sunkArgument` closed. The hand patch of all five priced the whole family at
**1 gained, 0 lost** before any of this was chased, which is the measurement that
should have been taken first and was.

## `nsdec.sh`'s second `mkdir` is after its `cd`, and it pollutes the module again (2026-09-09)

The entry above -- "A per-namespace staging helper with a relative output path
writes into the module" -- names the symptom and not the line. It is
`.tmp/nsdec.sh`'s **second** `mkdir`:

```sh
cd "$M" || exit 1
for f in ...; do cp "cloiure/$f" "$STAGE/cloiure/"; done   # fails loudly, relative
mkdir -p "$STAGE/cloiure/core"                              # succeeds, under $M
cp cloiure/core/*.class "$STAGE/cloiure/core/"              # 169 classes into the module
```

The first `mkdir` runs before the `cd` and so lands in the worktree; the second
runs after it and lands in `build/modules/alliin.cloiure`. The `cp` loop above
it prints forty "cannot create regular file" lines, which reads like the whole
invocation failed, and the copy below it succeeds silently. The module then
carries **3715** class files against 3546, a whole-module decompile logs
**172** `ERROR: Skipping processing already existing class`, and `cljhalf.sh`
reports `class=2768 differing=156` against a truth of `2718 / 57` -- a baseline
wrong by 50 classes that reads as a 99-class regression from one rule.

`find build/modules/alliin.cloiure -name '*.class' | wc -l` reads **3546** on a
clean tree, and `grep -c ERROR` on the decompile log reads **0**. Take both
before believing any baseline, and pass `nsdec.sh` an **absolute** third
argument.

## `carry` not copying `line` is not what loses a resugared `cond`'s own line (2026-09-09)

`repl$doc` wants `repl.clj:138` at four pcs and gets 139, and the hand patch that
puts the `(cond` head on 138 with the clauses on 139 closes it outright, 1 gained
and 0 lost. Traced, `CloiureSugar.cond` already computes the right answer --
`CONDY low=138 testLines=[139]` -- so the form's `line` is 138 and the first
clause's 139 is recorded by the `putIfAbsent` at the end of `cond()`. The line is
lost between there and `rekey`: a print over `places` at `CloiureWriter.Fn.cuts`
finds **no key beginning `(cond (cloiure.repl/special-doc-map`** at all, only

```
HITZ at=138 line=139 key=(cloiure.repl/special-doc-map name)
HITZ at=139 line=138 key=cloiure.repl/special-doc-map
```

`CloiureSugar.carry` copies `src`/`start`/`end`, `split` and `join` and not
`line`, so the obvious reading is that a rebuild between `rewrite` and `rekey`
orphans it. Copying `line`, `column` and `cond` under `was.line > 0 &&
now.line <= 0` fires **once** in the whole `cloiure.repl` unit -- on the
`if-let`, not on the `cond` -- and the emitted `repl.clj` is byte-identical with
and without it. Taken to a whole-module decompile and a full `cljhalf.sh` the
change is **inert everywhere**: `diff -rq` over the two emitted trees is **0
files**, the decompile log has `0 ERROR`, and the AOT reads
`class=2718 differing=57` unchanged. So the `cond` node does not go through
`carry` at all and the loss is on another path; the next print goes at `rekey`'s
own entry for that form. Reverted. Cost: one decompiler build, two
per-namespace decompiles, one module decompile and one `cljhalf.sh`.

## A set literal's element order is not in the class file (2026-09-09)

The census at 57 read `core/server$remote_prepl`'s `const__12` against our
`const__11` as the source's `#{:ret :tap}` against our `#{:tap :ret}`, "which
swaps two keyword registrations", and the brief for the next round called it the
shape that has paid best here because "the class file records the answer". It
does not, and two things said so before any code was written:

- a swap cannot change a *count*, and 12 against 11 is a count;
- `SetExpr.parse` walks `RT.seq(form)` -- the set's own hash order -- so both
  spellings analyse their elements in the same order and register the same
  constants.

Rewriting the emitted `#{:tap :ret}` to `#{:ret :tap}` and recompiling the one
namespace reads `__init=DIFF remote_prepl=DIFF`: **inert**. Unwrapping the
emitted `((^{:once true} fn* [] (try …)))` back to a bare `(try …)`, the other
visible difference in that form, is inert on the same measurement. The real
cause was one token further on, `(char-array 1024)`.

Cost: two ten-second recompiles, because `cloiure.core.server` is a leaf
namespace that AOT-compiles on its own against the reference build. The same
bisect against `cljhalf.sh` would have been three minutes each.

## `core/server__init` is the column tax, not the set order (2026-09-09)

It closes on a form splice, which the census read as the set order being the
only thing left in that form. With `char-array` restored and `remote_prepl`
byte-identical, `server__init`'s whole remaining delta is inside the `:arglists`
metadata: the reference writes `sipush 313 … bipush 73` for the reader `:line`
and `:column` of the `#(read %1 false %2)` form, we write `sipush 301 …
sipush 613`, and one `IObj.withMeta` follows. Our `defn` is one line, so the
column is an offset into that line. It is the `preferred-line-length`
write-off, the same cause as `gvec__init`, and a splice fixes it only because a
splice restores the source's line breaks.

## An `RT.intCast` at an `aget` index is not on the exprent (2026-09-09)

Resugaring `cloiure.lang.RT/aget` to `aget` has to drop one `(int …)` from the
index, because the inline puts it back. Written as an exprent test --
`args.get(1) instanceof InvocationExprent` on `cloiure/lang/RT.intCast` -- it
fired at **no site at all**, and the build read `differing=62`: 3 gained and 8
lost, the eight being `cloiure/core$reify__1` through `__8`, `gvec.clj`'s
`mk-am` `ArrayManager` reifies, each now emitting `(int (int i__1__auto__))`.

One gated print at the site named it: `AGX aget cls=VarExprent txt=(int
i__1__auto__)`. The argument is a plain `VarExprent` whose `env` text already
carries the cast, so there is no `InvocationExprent` to match. The strip belongs
on the rendered text. Cost: one build and one 3-minute stage two, against the
one print that would have preceded them.

## Breaking lines: the oracle layout gains 2 and loses 127 (2026-09-13)

`preferred-line-length` being `Integer.MAX_VALUE` was recorded as the cause
behind four families and every one of them was written off by argument -- that
10308 of 12438 skipped cuts are free because a sub-form shares its parent's
line, and an emitter that broke lines would turn each into a decision. The
argument is now a measurement and it is worse than the argument said.

Three facts, in order of how much they cost to get. **The wrapping engine is not
reachable from the Cloiure writer at all**: `reformatGroup` inserts a newline
only at a `Replacement` registered by `appendPossibleNewline`, and
`main/cloiure/` calls it 0 times, so `-pll=60` on `cloiure.set`'s classes
produces byte-identical `.clj`. **The emitter already breaks lines**: 1537 of
1854 emitted top-level forms are multi-line and the tree carries 16892 intra-form
line breaks against the source's 17442, **96.8%**, every one of them a placement
cut firing. And **the missing 3.2% is worth 2 classes and costs 127**: re-laying
our own tokens on the source's own line structure over the 41 forms that host the
54 differing classes reads `class=2718 differing=179`, 2 gained and 127 lost,
where replacing the same 41 forms with the source's own *text* reads
`differing=7`, 47 gained and 0 lost. All 127 losses are `LineNumberTable` rows
and `SourceDebugExtension` extents; 0 are instructions and 0 are pool.

**And the four families are misattributed rather than written off.** Under the
oracle layout `core$seq_to_map_for_destructuring`, `core/VecSeq`,
`core$array_map`, `pprint$format_logical_block`, `gvec__init` and
`core/server__init` all still differ; under the source text all six close. For
the two `__init`s the test was run over every form of `gvec.clj` and
`cloiure/core/server.clj`: layout **0 gained, 52 lost**, source text **3 gained,
0 lost**. So the reader `:column` differs because our tokens are a different
width, not because the line is long, and the doubled pc is not the class file
asking for a second line -- the second line was supplied and the pc stayed
single. `doc/tables/2026-09-13-front-at-54-and-the-pll-experiment.md`.

Two wrong turns inside the experiment, both worth keeping. A `difflib`
transplant over **all** 1545 alignable forms reads `differing=2426`: where the
token shapes do not match, the source's newlines land on the wrong tokens, and a
form that then ends on a different line moves the `SourceDebugExtension` start of
every class in the form below it -- `cloiure.set$union` went `18#1,14:18` to
`16#1,16:16` because `bubble-max-key` above it ended three lines early. And a
**strict** transplant restricted to the 131 forms whose token shape is identical
to the source's reads `differing=299` with **0 gained**, because a docstring we
emit with `\n` escapes occupies one line where the source's occupies four: the
form's extent is short even when every token aligns, so the SMAP differs anyway.
Aligning token kinds is not aligning lines.

## The token route from 54 (2026-09-13)

**"45 of the 54 need the tokens rather than the lines" was an inference, and the
mirror refutes it.** The `preferred-line-length` round measured `lay47` -- our
tokens on the source's line structure, 2 gained and 127 lost -- and read the
failure as the tokens mattering. Run the other way, **the source's own tokens on
our line structure close exactly one of the 47**: `ourl` reads
`class=2718 differing=158`, **1 gained** (`java/io$escaped_utf8_urlstring__GT_str`)
**and 105 lost**. Both directions lose about 115 byte-identical classes, so
neither half of the source's text is worth anything alone and the 47 close only
on tokens and lines together.

**The token census is inverted with respect to its own mass, and nothing in it
is worth landing.** Aligning each of the 41 forms that host the 47 against its
source form on token *text* gives 1495 blocks in 18 mechanisms, 12403 over the
library's 1760 matched forms. Reverting one mechanism at a time out of the
source-spliced tree -- a join that needs no decompiler change -- the two largest,
`QUALIFY-VAR` at 1514 blocks and `HINT-EXTRA` at 1244, are necessary for **one**
class and **none**; `DOCSTRING` (515) and `DEFN-PRIVATE` (337) are necessary for
none. The whole spelling half is necessary for **5 of the 47**, and applied
forward to our own tree the only member of it with a real discriminator --
writing `Type/getType` where the namespace imports `cloiure.asm.Type`, which the
`__init` records -- reads **0 gained, 15 lost**, the column tax at twelve
characters. `DEFN-PRIVATE` applied forward is 0 for 0.

**Three of the mechanisms are undecidable with the reason in the class file.**
`cloiure/lang/Intrinsics` maps `Numbers.equiv(long,long)` and
`Util.equiv(long,long)` to the *same* op pair `[148 LCMP, 154 IFNE]`, so `==`
against `=` on primitives leaves nothing to read; `Numbers.isZero(long)` is
`[9 LCONST_0, 148, 154]` and `Util.equiv(x, 0L)` is `push(0L)` then the same two,
so `(zero? x)` against `(= x 0)` differs only in that `NumberExpr` registers the
literal -- `core$with_open` carries two `Long.valueOf` in `<clinit>` on both
sides, at different `const__N` indices, so the trace is registration *order* and
there is no per-site reading of it. And **`MUNGE` is provably inert**: Clojure
munges `-` to `_` into the `LocalVariableTable`, so
`cloiure.pprint$format_integer`'s reference reads `8 pos_arg` where the source
writes `pos-arg` -- 885 blocks, width-preserving in 884 of them, 0 classes.

**A mechanism cannot be transplanted in isolation in either direction.** Seven of
ten forward transplants failed the AOT -- `(when …)` needs its `do` and its
`nil`, an unqualified symbol needs the `refer` that our text does not have -- and
five groupings of the structural mechanisms for the reverse splice failed the
same way. The structural half of the census therefore has no measured
per-mechanism number at all, only the subtraction: it carries 42 of the 47.
`doc/tables/2026-09-13-token-census-at-54.md`.

## The overshoot rule: do not fire a cut above a line still wanted (2026-09-13)

`out.to()` is forward-only, so a cut fired at line `L` destroys every later cut
wanting a line below `L`. That is the documented "2130 genuinely lost" and it is
what kills `core$slurp`, `zip$up` and `repl$doc`, each of which closes on one
line break. The repair looks obvious -- look ahead in the cut list before
raising the cursor -- and both readings were built and measured.

| variant | radius | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| base `957db244` | -- | 54 | -- | -- |
| strict, `next[1] > out.line && next[1] < cut[1]` | 6 files | 56 | 1 (`zip$up`) | 3 |
| inclusive, `next[1] >= out.line` | 38 files | **607** | 2 | 553 |

The inclusive reading is the **10308 free no-ops seen from the other side**: a
nested sub-form sharing its parent's line contributes a cut whose line equals the
cursor, so every later cut in the body is suppressed and whole forms collapse
onto one line. The strict reading collapses smaller regions and still loses more
than it gains -- `core$filter$fn__2`'s `dotimes` body is pulled up onto 2815 and
`core$derive`'s whole `or` onto 5783. So **preferring the later, lower cut is
refused at 1 for 3**, which is the 2026-09-07 arbitration study's "none beats
always preferring the earlier" paid for in built-and-measured form rather than
scored offline. The eleven classes it was meant to reach each want a different
cause fixed, not the arbitration.

## A crude line merge is not a placement fix (2026-09-13)

Nine of the 54 classes at `957db244` have **every** wrong row of the form
`want = got - 1`, which reads as one mechanism: the form opens a line late.
Merging our line N+1 into line N in all nine emitted files, line count preserved,
measured **0 gained and 0 lost**. It fixes one row and breaks the rows above it:
`core$asm_type`'s reference is `665:127 665:182 664:188` and only pc 188 is
wrong, while the merge took all three rows to 664. The fix that works is a
*split* at the position the reference's rows actually name -- 11 gained, 0 lost
over sixteen such edits -- so "the form opens one line late" is a symptom label
and the row-level evidence is the thing to work from. Also: the patch script
wrote `cloiure/cl_format.clj` where the tree has `cloiure/pprint/cl_format.clj`,
which threw partway and left three of nine files patched, and the run read as an
inert change. **Print what a patch script applied before measuring it.**

## `lay47` did not show that the 47 need the source's tokens (2026-09-13)

The 2026-09-13 `pll` round laid our own tokens on the source's line structure
over the 41 forms hosting the front, read `2 gained 127 lost`, and concluded
"45 of the 47 need the tokens rather than the lines". That is an artefact of
relaying a **whole form**: every token aligned wrongly moves, 23 of the forms
had our newlines collapsed to fit the source's span, and 41 of the 127 losses
are neighbours whose `SourceDebugExtension` start moved. Sixteen *surgical*
edits -- each moving a prefix or suffix of one emitted line onto its neighbour,
changing no token -- close **11 classes with 0 lost**, 54 -> 43. A whole-form
oracle is a lower bound on what placement can reach, not an upper one.

## `lineAt`'s `firstLine` fallback, the sixth reading and the first outside `insideArm` (2026-09-13)

`CloiureBody.lineAt` scans `for (int i = 2; ...)`, skipping the first
`LineNumberTable` entry, and when nothing at index 2 or beyond covers the offset
it falls through to `firstLine` -- the line of the **second** row. For
`cloiure/core$slurp` the table is `0:7137 38:7146 44:7146 56:7147 69:7145
85:7145` and `(normalize-slurp-opts opts)` is the `invokestatic` at **pc 3**, so
its placement is 7146: nine lines below where the source writes it, three above
where the class wants the `with-open`, and the cut that fires at 7146 and loses
the one at 7145.

Returning the first row's line instead was built twice, `lines[0] <= offset` and
`lines[0] < offset` (the second to spare offset 0), and both measure
**identically at 2 gained and 6 lost**, `differing 53 -> 57`. Gained
`core$slurp` and `instant$validated$fn__1`; lost
`core$drop_while$fn__1$fn__1`, `core$filter$fn__1$fn__1`,
`core$fn__88$fn__1$fn__1`, `core$fn__88$fn__1`, `core$take_while$fn__1$fn__1`
and `pprint$execute_format$fn__2` -- every one of them a nested
`(fn ([] (rf)) ([result] (rf result)) ...)` collapsing onto its parent's line,
because for a **closure creation** the second row's line is the right guess and
the first row's is the enclosing arity's.

**The census sizes it and refuses it on the same arithmetic that priced
`insideArm`.** A gated print at every `expr()` whose first offset precedes every
row from index 2, over a whole-module decompile: **29557 sites in 1537 classes**,
of which **24016 decisions would change, 23098 of them in 1344 byte-identical
classes against 918 in 21 differing ones**. The narrowest subset that can be
carved -- only moving a placement that already exists, never adding one where
there is none -- is still **8007 sites in 631 byte-identical classes against 844
in 20 differing**, 90.5% at risk. `insideArm` was 594 of 677 and was worth two
classes; this is worse by every reading.

## The hoisted-argument `let` wrapper's line, three readings, all 1 for 1 (2026-09-13)

`CloiureBody.hoistedOut` rebuilds a source `let` around a call whose argument it
lifted, and `expr()` places the whole `(let [binds] call)` at the **call's** own
line. In `cloiure/zip$up` the call is `(with-meta ...)` whose first bytecode is
pc 287, the last row before it is `229:132`, and the source writes the `let` at
129 -- so the wrapper opens at 132 and destroys the cut to 130 that `(if
changed?)` needs. The reference is `128:160 130:182 132:229` and we emit
`128 132 132`.

Three readings were built, each a module decompile and an AOT:

| reading | gained | lost | `differing` |
| --- | --- | --- | ---: |
| wrapper unplaced | `zip$up` | `core$the_class` | 53 |
| wrapper takes its first binding's value's line | `zip$up` | `core$the_class` | 53 |
| ... only when that line exists, else the call's | `zip$up` | `core$the_class` | 53 |

The first two are the same measurement: `(str x)` in `genclass.clj`'s
`the-class` has no placement, so "its binding's line" is -1 and the rule
degenerates to "unplaced". There the call's line **119** is right -- the source
writes `(let [strx (str x)]` at 118, the class records nothing at 118, and the
reference's `120:116 119:161` come out correctly from the base layout -- so
suppressing the placement collapses
`(let [strx (str x)] (cloiure.lang.RT/classForName` from 119 onto 116.

**The fourth reading pays, and it is one bit of the class file.** `the-class`'s
`RT.classForName` invoke is at pc 161 and the table carries `119:161`, so the
call has a row of its own; `zip$up`'s `with-meta` invoke is at pc 290 and the
table stops at 229, so its line is inherited. Taking the binding's line only
when the wrapped call has **no exact row** is `53 -> 52`, 1 gained and 0 lost.
The three refused readings are kept because each cost a module decompile and an
AOT, and because the shape of the failure -- a rule that is right where the
evidence is thin and wrong where it is not -- is the one this surface keeps
producing.

**The first reading of the trace was wrong and the print corrected it.** The
exprent carrying the `(let [pnode ...` text was read as a `VarExprent` resolved
from `env`, and a rule keyed on that measured **completely inert** -- the
emitted `zip.clj` was byte-identical. One print of `e.getClass()` says
`InvocationExprent`. That is the second time in this session that a stack trace
named the caller and not the shape.

## A call with no row of its own does not take the first row inside its arguments (2026-09-13)

`lineAt` answers a call with no `LineNumberTable` row at its own invoke by
handing back the last row at or before that offset -- which, because Clojure
evaluates arguments before the call, is a row emitted for one of the call's
**own arguments**. `core$generate_class$emit_unsupported__1` and
`pprint$format_integer` are both that: `core$str.invokeStatic` at pc 69 gets 202
where `genclass.clj:201` writes the `str`, and `RT.mapUniqueKeys` at pc 794 gets
280 where `cl_format.clj:279` writes the map. Taking the **first** row at or
after the arguments' start instead (`argLine`, over `e.getAllExprents()`'s
bytecode ranges) measures

| | radius | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| base | -- | 49 | -- | -- |
| first row in the argument range | 7 files | **56** | 0 | **7** |

losing `core$binding`, `core$doseq`, `core$for`, `core$let`, `core$loop`,
`core$with_local_vars` and `core/reducers/Cat` -- six of the seven syntax-quoted
macro bodies in `core.clj` -- and **reaching neither of its two targets**: for a
varargs call the decompiler's first parameter is the packed `ArraySeq`, whose
range begins after the row that was wanted, so the answer did not move where it
was aimed. Reverted.

## A soft cut is not pre-empted by a nested exact cut on the same line (2026-09-13)

The narrow reading of the same two classes: the `(str …)` cut at 202 is a guess
*inherited from* the row of the nested `(.getName m)` that follows it, and that
nested call's own cut is exact and carries the same 202. Dropping a soft cut when
a hard cut with the **same** line lies inside its reach -- the same shape as the
`nail` filter one loop above, which drops a soft cut when a later nailed cut
carries a strictly *lower* line -- measures **49 -> 109**, radius 30 emitted
files. It is the "form's head left at the end of the previous line" symptom
manufactured wholesale: for most forms the soft cut *is* the form's own head and
the nested exact row genuinely shares its line. Refused.

## A `set!`'s placement taken from its statement's first offset is inert (2026-09-13)

`cloiure/core$_cache_protocol_fn` wants `core_deftype.clj:599` at pc 216, the
`dup_x1` after the value, while the statement's bytecode starts at 194 where the
last row is 598; the `(set! …)` text is never placed at all. Placing it at
`lineOf(as)` -- `lineAt` of the assignment's own first bytecode offset --
produced a **byte-identical emitted tree**, radius 0, because that offset is
inside the 598 region. Taking the *last* offset of the assignment's own
bytecode instead -- `lineAt(as.bytecode.length() - 1)` -- is **also inert**,
radius 0 and `differing=49` either way. Whatever offsets the `AssignmentExprent`
carries, neither end of them reaches pc 216, so the statement cannot be placed
from its own bytecode and the row that names 599 has to be found another way.

## `repin` cannot be ordered by a call counter (2026-09-13)

`repin` copies `PLACED[old]`, the minimum of a repeated key's recorded lines, so
every rewrite of one text takes the lowest. The obvious repair -- a per-`old`
counter handing the k-th call the k-th recorded line -- assumes the rewrite order
is the text order. It is not. A gated print over a whole-module decompile:

```
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__2 " ~@_" …
RPX all=[261, 262] line=262 | neu=((let [format_in__2__auto__1 " ~_"  …
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__1 " ~_"  …
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__2 " ~@_" …
```

Four calls per clear-cycle for two rewrites, the else arm first in one pass and
the then arm first in the other, and the third and fourth exceed `all.size()` and
fall back. Built and measured at radius 0, `differing` 49 to 49. The line has to
come from a bytecode offset; `TALLY[old]` already holds one per recorded line,
and the rewrite's own offset is the LVT start of the latest-opening local it
binds. Cost: one build, one module decompile.

## `sunkOperator`'s `name` is the shared tail of the binding vector (2026-09-13)

Ranking a `repin` by `opensAt(name)` reads the LVT start of `sunkOperator`'s
`name` argument, which is the **last** pair of the vector it builds --
`cf__2__auto__`, the same local in every rewrite of one operator. `off=66` at
both `dispatch.clj:261` and `:262`, so the rule picked 261 twice and measured
inert a second time. The discriminating name is in `above`: maximising over
`name` and every pair name there gives 66 and 92. Cost: one build, one
per-namespace decompile -- fifteen seconds, which is why the second inert build
cost a minute rather than an hour.

## Carrying `lifted`'s orphaned wrapper key is inert (2026-09-13)

`CloiureBody.lifted` strips an inner `(let [binds] X)` from an argument and keeps
`X`, orphaning the wrapper's placement -- the orphaning-rewrite family that has
paid seven times. `move(PLACED.get(), first, inner.get(2))` gives `X` its line
back and the emitted tree does not change. In `core$asm_type` the restored key is
`(.replace …)` at 665 exact, and `cuts()`'s `firm` walk then walks that cut up to
the enclosing `(cloiure.asm.Type/getObjectType` open paren -- still on 665 --
where `(str c)`'s soft 665 cut, earlier in the text, has already fired. Reverted.
Radius 0 over a whole-module decompile.

## The census's `core$asm_type` hand edit takes the `^tag` with it (2026-09-13)

`genclass.clj` 665 reads `(str c)] (cloiure.asm.Type/getObjectType
^java.lang.String (.replace …`. Moving the prefix through `^java.lang.String `
onto 664 closes pc 188 and **breaks pc 182**, because Clojure's `MetaReader`
overwrites the read line of the form a `^` decorates: `(.replace …)` becomes 664
where the reference has 665. One row either way. The edit has to stop before the
tag, which makes `core$asm_type` a two-decision class rather than the one-line
move the census at 54 recorded.

## A non-`firm` placement must not consume a line a later `firm` one owns (2026-09-13)

`core$slurp`'s two wrong rows are `with-open`'s own `(. r close)` calls, which
the macro bakes with its form's line; the reference records 7145 and we record
7146. A hand patch putting `(with-open [^java.io.Reader r (apply
cloiure.java.io/reader f opts)]` on 7145 and leaving `(cloiure.java.io/copy r
sw)` on 7146 **closes the class with 0 lost**, and a gated dump of `cuts()`'s
`raw` map shows the placement already exists -- `at=67 line=7145` for the
`with-open` form. What beats it is `at=11 line=7146`, a `let` binding initialiser
whose whole bytecode range lies inside the `line 7137: 0` region, claiming the
line that `at=136` owns **exactly**; the cursor reaches 7146 first and `emit`'s
`cut[1] > out.line` makes position 67 a no-op.

The rule that follows -- drop a non-`firm` entry whose line a later `firm` entry
owns -- was scored offline over a whole-module dump of **19502 raw entries in
1619 bodies** and drops **2396 entries in 595 bodies**. Narrowed to "and it
blocks a later placement wanting a lower line" it is still **857 in 239**. Both
are the `set!` reading's arithmetic at a larger scale: hundreds of decisions
changed to fix one. Not built. `core$slurp` stays priced at one class with the
hand patch as its proof, and the sixth refused `lineAt` reading is refused from
this side too.

## `shrunk` is blocked by `SPANS`, not by a scope reading (2026-09-13)

Reading "the `let` swallows the statements after the loop" as a `peeled` extent
question is wrong. `CloiureSugar.shrunk` already splits exactly that shape, and
at `genclass.clj:694` it refuses because `opens(rest)` is **-1**: `SPANS` is
keyed on rendered text, the enclosing `doseq` renders its body twice, and both
copies emit the identical `(.visitEnd ^cloiure.asm.MethodVisitor mv)`, so
`note()` writes `{-1, -1}`. The LVT scope end it compares against is right
(`end=973`). One gated print said so; two rounds had recorded the extent
reading instead.

## The eleven raw `RT/aget`/`RT/aset` sites are a reflective call, not a `sugared()` refusal (2026-09-13)

Carried since 2026-09-13 as an unexplained residue of `CloiureBody.sugared`'s
`name.equals(this.defined)` guard -- eleven `core.clj` sites emitted
`(cloiure.lang.RT/aget array (int idx))` where the library writes `(aget …)`,
and `this.defined` could only account for two of them. **It is neither that
guard nor the `AVAILABLE` one: `runtime()` is never called for those sites, and
neither is `invocation()`.** A print at `runtime`'s entry for every
`cloiure/lang/RT` `aget`/`aset` fires 38 times module-wide and **0 with
`boot=true`**; relaxed to every invocation named `aget`/`aset`, 18, none of them
the eleven. A print of every invocation inside the owning bodies names it:

```
INVX cn=cloiure/lang/RT name=classForName args=1 boot=true defined=aget lit=cloiure.lang.RT
INVX cn=cloiure/lang/Reflector name=invokeStaticMethod args=3 boot=true defined=aget
```

`aget`'s `:inline` is `(. cloiure.lang.RT (aget ~a (int ~i)))`, `RT.aget` is
overloaded on its first parameter and the argument is an untyped local, so the
call compiles **reflectively**; the text comes out of `reflected()`, which never
consults the `aget` sugar. The emission is also correct -- the slash form
re-resolves to the same reflective call -- which is why the hand patch that
rewrote all eleven gained and lost nothing. **Four probing decompiles, and the
first three each assumed the text had to come from `runtime()`.** Only
`core$_SLASH_` is a real `this.defined` refusal.

## `core$slurp`'s third narrowing exists at 23 decisions and is still refused (2026-09-13)

Re-scored against the same 19502-entry `RAWX` dump; the reconstruction
reproduces both published figures exactly (2396/595 and 857/239). Adding "and it
is the body's **first** raw entry" gives **23 entries in 23 bodies**, and "and
the lower line is exactly one below" gives **10 in 10** -- under the hundred the
brief asked for. Refused anyway, for two measured reasons. Dropping the first
entry alone does not give `core$slurp` the hand patch's shape, because position
42 claims the same 7146 on the same terms and the cursor still passes 7145; the
smallest rule that reaches it drops every non-`firm` entry on that line before
the victim, **47 entries in 23 bodies**. And **21 of the 23 bodies are in
classes that already match** -- only `core$slurp` and `core$condp$emit__1` are
in the differing 42, the largest cluster being six byte-identical
`cloiure.core.reducers` folder/reducer bodies. Twenty-one at risk for two is the
`set!` reading's arithmetic again.

## Three anchors for the low row at an `if`, and only one of them exists (2026-09-13)

The sixth pin needs the **lowest** row at an `if`'s own offset. Three anchors
were tried for the *inner* `if` of a two-clause `cond` chain, whose row the
reference puts at pc 147:

- `is.getHeadexprent().getBytecodeRange()` -- first bit **189**;
- `is.getHeadexprent().getCondition().getBytecodeRange()` -- also **189**, at all
  1967 `if` sites of `pprint`, so the condition adds nothing;
- `is.getStartEndRange().start` -- also **189**.

pc 147-188 is the keyword-lookup inline cache for `(:colon params)`, which no
exprent of that `if` owns. Cost: three per-namespace decompiles. It did not
matter: once the outer chain is recognised and a real `cond` is emitted, the
compiler regenerates the inner row itself.

## `putIfAbsent` and `note` are both inert for a clause test that occurs twice (2026-09-13)

The `cond` clause pin offers the test's own text to `places`. Where that text
occurs twice in the method, `hits()`'s `at == text.lastIndexOf(key)` refuses it
and no amount of recording helps -- `CloiureBody.note`, which promotes a second
line into `seconds`, fired at **11 sites in `pprint` and changed no byte of
output**. The key has to be unique, and the clause **pair** -- `test value` --
is, because it is contiguous in the input text and adjacent in the printed
`cond`. Cost: one per-namespace decompile.

## A live `CloiureBody.heads()` read from the sugar, again (2026-09-13)

A new thread-local written during body rendering and read live from
`CloiureSugar` is cleared by `clearPlacements()` in between, exactly as
`unbound` was: `headOf` read `null` for a key that had been written correctly two
passes earlier. Adding a `heads` field to `CloiureNs.Top` and `Def` beside
`seconds` would have worked and touches three files; writing into `PLACED` under
a one-character-prefixed key touches one, is carried by every existing snapshot
of `places`, is cleared with `PLACED`, and can never occur in emitted text, so
`hits()` skips it.
## The EQ intrinsic is a three-way collision and no rule can read it (2026-09-13)

`cloiure/lang/Intrinsics.java` maps `Numbers.equiv(long,long)` and
`Util.equiv(long,long)` to the **same** `{LCMP, IFNE}`, and
`Numbers.isZero(long)` to `{LCONST_0, LCMP, IFNE}`. So over primitive longs

```clojure
(== a b)      (= a b)      (zero? a)        ; the last when b is the literal 0
```

all compile to the same bytes with **no invocation left in the class**, and the
only trace of which was written is the constant the analyser registered -- a
literal `0` for `=` and `==`, none for `zero?`, plus a one-slot difference
between `=` and `==` measured in a scratch AOT.

`CloiureBody.condition` reconstructs the intrinsic and emits `zero?` when the
`LCMP`'s second operand is a zero constant and `==` otherwise; it never emits
`=`. Three classes of the instruction tier at 42 are exactly this and nothing
else -- `core$condp$emit__1` (`(= 0 n)` three times at `core.clj:6513-6525`),
`core$with_open` (`(= (count bindings) 0)` at `:3852`) and
`pprint$translate_param` (`(= (.length p) 0)` at `cl_format.clj:1639`).

**Flipping the default is refused on its own numbers.** Over the emitted tree,
with strings and comments stripped, `==` is **11 written against 44 emitted**
and `zero?` is **33 against 33**; the surplus `==` sits in `core.clj` (+10),
`gvec.clj` (+9) and `string.clj` (+9), whose classes are byte-identical today.
And the eleven genuine `==` are not separable by operand type or operand order:
`gvec.clj:458` `(== i cnt)`, `cl_format.clj:427-429` `(== low-digit 1)` and
`core.clj:6794` `(== 1 (count bucket))` are long comparisons written `==`, and
the last is constant-first, which is exactly `condp`'s shape.

The residue is the constant gap, which `requote` already reads for one
collection. Reading it for a *spelling* means simulating the analyser's
registration order across the whole emitted form; that is a machine, not a
rule, and it is what the whole `const__N` tier ultimately wants.

## `argc != params` is too wide for the `defined` guard (2026-09-13)

Allowing a self-named resugar whenever the call's argument count differs from
the arity's parameter count reaches 16 decisions in 15 classes. Six of them --
`=`, `==`, `<`, `<=`, `>`, `>=` -- write the **raw** call in their own variadic
arity (`(if (cloiure.lang.Util/equiv x y) …)`), so the rule would have invented
`(= x y)` there; the `reduce1`-shaped variadics write the sugar. `argc >
params` is the half that is right for a reason and it reaches one decision.
Refused before building, from the DEFX census joined against the shipped
`core.clj`.

## `requote`'s gap test tightened to `gap > wanted` breaks four to gain one (2026-09-13)

Of the 20 `requote` decisions, five have `gap >= wanted` and four of those five
want the bare `#{'a 'b}` form: `core$destvec_STAR_`, `main$java_loc__GT_source`,
`pprint/cl_format__init` twice, `pprint/dispatch__init` and
`reflect/java__init`. A strict `>` flips all of `gap == wanted` and so loses
four to gain `core$emit_defrecord$imap__1$fn__3`. `below == -1` -- the
collection being the class's first used constant -- separates the two
`wanted=2 gap=2` rows but breaks the three `__init` rows for the same reason.
The enclosing-call count is what actually separates them.
## The nesting lowering applied to a reader-macro prefix (2026-09-13)

`CloiureWriter.Fn.cuts` lowers an outer cut to the lowest line of the cuts
nested inside it. Widening its `opens(text, outer[0])` guard to accept a
`` ` ``/`~`/`'`/`#` prefix before the bracket is **6 decisions module-wide** and
gives `core_deftype.clj:296`'s syntax quote the line the reference writes it on,
303 -> 298. Built: **1 gained, 4 lost**, `differing` 44 -> 47.

The lowering is right and what it exposes is not. With the syntax quote opening
at 298 the cursor reaches `~@(for [i (range 0 (count over))] …)`, which has **no
cut of its own** -- the only cut in the region is on `(range 0 (count over))`,
inside the `for`'s binding vector. It fires at 303, splitting `~@(for [i ` from
its init, so the `for` form's own line becomes 299 and
`core$build_positional_factory$iter__1__1`, `$fn__1` and `$fn__1$fn__1` all
break; `core$for$emit_bind__1$do_cmod__1` is the fourth by the same shape at
`core.clj:4821`, and `build_positional_factory` itself still does not close.
**The head hoist has to land before this widening can.**

The collection-literal and `^tag ` variants of the same widening are 26 and 9
decisions and cost nothing; they are in `doc/RULES.md`.

## Lowering only the keyword constant, not the string beside it (2026-09-13)

A `case` test keyword carries a junk line because it has no bytecode in the arm.
Lowering a `:`-headed cut to its successor's line when that successor opens a
parenthesised form below it is **7 decisions** and reads `differing` 42 -> 42 --
metric-neutral with the emitted tree changed in one more file, which is the
shape that has to be distinguished from inert. `main$ex_str`'s `:macroexpansion`
moves from 308 to 301 and the clause's arguments still land on 308, because the
**string literal** `"Unexpected error%s macroexpanding %sat (%s).%n%s%n"` beside
it carries 308 from exactly the same artefact. Taking keywords and strings
together is 19 decisions and closes the class, 1 gained and 0 lost.

## `pprint$capitalize_word_writer$fn__3` is not a line-tier class (2026-09-13)

Its single wrong row, `147: 1149` against our `1146`, is reachable: moving
`(let [c (char x) mod_c ` down onto 1149 in the emitted `cl_format.clj` puts
every row where the reference has it and makes `javap -p -c -constants`
identical **including pool indices** -- and the class still differs, on the
`LocalVariableTable`. The source writes `(let [c (char x)] (let [mod-c …] …))`
and we merge the two binding vectors, so `c` and `mod_c` share one scope. The
row is a symptom of the merge and not a placement question; it was counted in
the line tranche at 44 and should not be.

## A rule placed in `bind` cannot reach a site whose shape a later stage rebuilds (2026-09-13)

`CloiureBody.sunkOperator` turns `(let [P V] ((fn …) args))` into
`((let [P V] (fn …)) args)` and refuses at `dispatch.clj:202` because `above`
carries `vec__4 arg`, whose scope runs to 332 where the `fn` is built at 196.
`chainPieces` was written to split that -- peel the `let` chain out of the
binding's init, move the longest suffix that closes at the operator's build
offset inside with the binding, leave the rest as an enclosing `let`. It fires
exactly where intended (`CHNY name=cf__2__auto__ end=196 cut=6 size=8`, 16
renders) and `bind` returns the intended text (`RETX (do (let [vec__4 arg ns …
lis …] ((let [format_in__2__auto__1 "~w ~w " cf__2__auto__ …] (fn …)) ns kw)) …)`)
-- **and `diff -rq` over the whole `cloiure.pprint` decompile reports no
change**. Master's own fall-through at that site returns
`(let [vec__4 arg cf__2__auto__ (let [ns …] …)] (do ((fn …) ns kw) …))`, with
`ns`, `kw` and `lis` bound inside `cf`'s init and referenced in the body: a
scope-inconsistent intermediate that a later stage rebuilds into the nesting
that is written. Cost: three instrumented per-namespace decompiles and two
rewrites of the rule (the first spliced the outer `let` around only the first
form of a `(do …)`, which put `(if (sequential? lis) …)` outside the `let` that
binds `lis`). **Check that `bind`'s return survives to the file before building
a rule inside it** -- one `diff -rq` of a fifteen-second per-namespace decompile
says so.

## The operator `let` and the cut are two decisions, and the shape alone loses the rows (2026-09-13)

Hand-patching `dispatch.clj:202` to the source's
`((let [format_in__2__auto__1 …] (fn …)) ns kw)` gives
`pprint$pprint_ns_reference$fn__1$fn__3` the reference's pool exactly and
**leaves it differing**, in two rows: `line 201: 196` and `201: 205` against
`202`. Master's rows are right by accident -- the emitter breaks the line after
`cf__2__auto__`, so the call opens on 202 -- and moving the `let` out opens the
call on 201. Any rule for the operator `let` has to move the cut with it.

## An exact placement carried onto a lifted `let`'s body (2026-09-13)

`hoistedOut` orphans the inner `let`'s key when it lifts the `let` out of an
argument, so the body the placement was evidence for is left with none.
Carrying the line onto the body is right; carrying it **exactly** is not.
`cuts()` walks a `firm` cut outward with `up()` while the enclosing position has
no raw entry of its own, and in `cloiure/core$asm_type` the enclosing position is
the `(cloiure.asm.Type/getObjectType` paren -- which has no placement at all --
so an exact carry moves the cut onto the call and puts the whole thing on 665
again, which is the state the rule exists to leave. Placed **softly** it lands
on the `.replace` where `beforeTags` walks back over its `^java.lang.String`,
and the class closes. One per-namespace decompile, fifteen seconds.

## `condPlace`, `ifCore`'s `iff` and its `stmt`: three wrong anchors for one `cond` (2026-09-13)

`cloiure/pprint$exponential_float`'s `(cond (= k 0) ...)` at
`cl_format.clj:748` is placed by none of them. `condPlace` fires at **30** sites
in all of `cloiure.pprint` and this is not one; `noteHead`'s two existing call
sites in `ifCore` never see it either. The chain reaches `places` through
`CloiureBody.expr` from `oneExprentAt <- ifHead`, which one
`new Throwable().printStackTrace()` inside `place` named in a single run. Cost:
three per-namespace decompiles against one print.

## Dropping every soft cut inside a `let` binding vector (2026-09-13)

The predicate that closes `core$asm_type` -- a non-`firm` cut inside a binding
vector wanting a line below the `let`'s own -- is a catastrophe without two
further qualifiers. Our emitter opens a line with a binding init as a matter of
course, so over the module **1140** cuts sit inside a binding vector and the
unqualified test would collapse every multi-binding `let` onto one line.
Restricted to the **first** init of a **single-pair** vector it matches exactly
**4** sites module-wide.
## `core/Vec`'s generated-method order is not the declared interface order (2026-09-13)

With the `let`-in-argument-position and dropped-`doto`-return hand patches
applied to `gvec.clj`, `core/Vec`'s `javap -p -c -constants` delta against the
reference falls from **250 lines to 14**, and the 14 are one thing:
`public java.util.SequencedCollection reversed()` sits before `cons(Object)` in
our build and after it in the reference. Our emitted `deftype Vec` names its 19
interfaces in a different order from the source's, which reads like the carrier
-- `NewInstanceExpr.emitMethods` walks `this.covariants.entrySet()` after the
user methods, and `gatherMethods` walks the `interfaces` seq.

Prepending the source's order to the emitted form -- the 20 names immediately
after the field vector, so the seq sees them in the source's order first, the
later duplicates being idempotent for `gatherMethods` -- and AOT-compiling gives
a `Vec` **byte-identical to the unreordered one**, the same 14-line residue and
`class=2718 differing=35` either way. One AOT; no decompiler change was written.

`covariants` is a `HashMap<IPersistentVector, Set<Class>>` keyed on
`msig(m).pop()`. Two entries with the same key set iterate identically, so
either the key sets differ between the two builds or one of the hashes does, and
neither was established. What is *not* the cause is now measured.

## A `bind` trace read on the render that `nested` throws away (2026-09-13)

`CloiureBody.nested` binds a nested statement's merge variable, then checks
whether any binding made inside the nested value escapes into the tail and, if
one does, discards the whole text and re-renders flattened through `chain`. The
round of 2026-09-13 instrumented `sunkOperator` at `dispatch.clj:202`, read
`above=[vec__4 arg]` with a scope running to 332, built a `chainPieces` split
for it, watched it fire and return the intended text, saw the emitted file
unchanged, and concluded that a rule in `bind` cannot reach the site. **`bind`
is reached twice there and only `chain`'s render survives**, in which `above` is
empty and the blocker is `peeled`, tested four branches earlier. One gated print
of `CloiureSugar.arity`'s `body` argument -- the seam the surviving text actually
crosses -- named it in a nine-second per-namespace decompile. Cost: a build and a
whole-module decompile in the previous round, and the wrong write-off carried
into the next brief.
## `nsdec.sh` with a relative output directory writes into the reference build (2026-09-13)

It takes `$3` as the output root and then `cd`s into
`build/modules/alliin.cloiure`, so a relative third argument stages the copied
classes **inside the reference build**. 169 stray `.class` files landed under
`build/modules/alliin.cloiure/.claude/`, the module decompile that followed
printed 172 `ERROR: Skipping processing already existing class`, emitted its 45
`.clj` as usual, and `cljhalf.sh` reported `class=2768 differing=142` where the
truth is `class=2718 differing=42`. **The gain and loss between the two variants
were still exactly right** -- 1 gained, 0 lost, the same class -- so the defect
is invisible in a comparison and visible only against the banner. The two checks
that see it are in the brief: `find build/modules/alliin.cloiure -name '*.class'
| wc -l` reads **3546**, and `grep -c ERROR` on the decompile log reads **0**.
Pass `nsdec.sh` an absolute output path, and run both checks before reading any
`differing=`.

## `whenArms` at `ifCore`'s two `splitRecur` guards is inert (2026-09-13)

The `doseq` `:when` rule landed by inverting `armsRecur`'s null clause, and the
same inversion at the two `splitRecur` guards -- `!this.armsRecur(then, els)`,
which refuses the shared-recur fold whenever an arm is absent -- looks like it
should reach `cloiure/pprint$pprint_ns_reference$fn__1`, the one `RECURDUP +1`
left. Measured: `class=2718 differing=41`, **0 gained, 0 lost, and the two
emitted trees `diff -rq` identical, 0 files**. The refusal there is not the null
arm; both arms of `dispatch.clj:193`'s `(if (sequential? arg) …)` exist. The
reference's single `534: goto 114` is very likely inside the *union* of the two
arm ranges, which makes `armsRecur` true for a reason the fold should not care
about. Print both `StartEndPair`s at that site before trying again, and take a
module decompile -- `pprint` is one of the six files the per-namespace loop is
known to diverge on.

## Clamping a binding init to the line its body opens on (2026-09-13)

A `let`'s binding vector is written before its body, so no init can sit on a
later source line than the body's first form. Implemented in
`CloiureWriter.Fn.cuts` as a clamp -- lower any non-firm cut inside a
`let`/`loop` binding vector to the line of the cut at the body's first
position -- it fires at **7 of 902** in-vector non-firm entries over
`cloiure.core` (1518 classes) and `cloiure.pprint` (435) and moves text in five
places: `genclass.clj:105` in the byte-identical `core$the_array_class`,
`genclass.clj:265` in the `core$generate_class` write-off, `core.clj:4549` in
the byte-identical `core$destructure`, `core.clj:5784` in `core$derive` and
`cl_format.clj:134` in `pprint$translate_param`. Three of the five are in
classes that already match and in two of those the clamped text is worse than
the base -- `(let [cn (namespace sym)]` becomes `(let [cn` with the init pushed
two lines down. Refused; the class it was aimed at, `core$slurp`, is reached by
the `with-open` exact rule with a radius of one form.

**Two earlier shapes of the cap were wrong and each cost a per-namespace pair.**
Taking it from *any* raw entry after the vector closes gives `core$fn__82` a cap
of **7248** against init lines 7254-7262, and gives `gvec.clj`'s
`(loop [i (int 0)] (cond ...))` at 176 a cap of **102**; the `prior` guard --
the cap must not be below any cut at a position earlier than the vector -- kills
the second and is what took the firing count from 16 to 7. Taking the cap from
the body's own first cut leaves `(apply cloiure.java.io/reader f opts)` at 7146
inside `with-open`'s own binding vector, because that vector's body cut is also
7146; only the enclosing form's own placement (7145) caps it, and by then the
rule is two caps and a guard for one class.

**And `soleInit`'s `host > 0` is not a typo to fix.** `enclosing` returns 0 when
the `let` is the whole body text, so the rule cannot fire on any single-form
arity body. Widening it to `>= 0` reaches `core$slurp` only together with
dropping the single-pair requirement, and the measured population of
`first init && !firm && line > own` over `cloiure.core` and `cloiure.pprint` is
**6 sites** -- three already the `pairs == 2` case, three inside syntax-quoted
macro bodies in byte-identical classes. Nothing to gain.
## The fire-ability guard on the nesting lowering, taken generally (2026-09-13)

`CloiureWriter.Fn.cuts`'s nesting loop lowers an outer cut to the lowest line of
the cuts nested inside it. A kid line at or below the **immediately preceding
cut's** line produces a cut that the forward-only cursor can never fire, and at
`core.clj:4824` that is a real loss: the syntax quote's raw 4825 would have
fired and 4821 does not. Refusing such a kid globally measures **`35 -> 37`, 1
gained and 3 lost**, radius 14 emitted files -- it takes back
`pprint$format_integer` and `core$generate_class$emit_unsupported__1`, the two
classes variants A and C had closed the same week, and `core$_cache_protocol_fn`
besides. Restricted to the reader-macro outer position it is 6 decisions and
loses nothing. **A guard that is right about one position of a loop is not right
about the loop.**

## `pprint$pprint_let$fn__1` is not the `pprint-logical-block` inverse (2026-09-13)

The 2026-09-13 tranche table grouped it with `pprint$pprint` and `pprint$write`
as "one unbuilt macro inverse". `pprint-logical-block` **is** inverted and fires
at 17 of its 18 sites; the single refusal is `dispatch.clj:314`, where
`start-block` has been sunk into the following `if`'s test as `(do S T)` so
`logicalBlock`'s first-body-form test fails. Population 1 site, 1 class, and a
different mechanism from the two that closed.

## `#(…)` for a zero-argument closure: the line equality does not separate it from a macro's wrapper (2026-09-13)

`main$repl$fn__2` is `main.clj:418`'s `#(identity true)`. A `#()` carries no
reader `:line`, so the compiler records the **enclosing** form's line at it --
`416:0` in both the constructor and `invoke` -- where our
`(fn [] (identity true))` written on 417 records `417:0`. Its sibling
`main$repl$fn__1` is byte-identical only because our `(fn [] ` happens to end
line 416, so no line move can reach `fn__2`; writing `#(identity true)` does,
proved by hand edit (`class=2718 differing=28`, 3 gained 0 lost, with two other
edits).

The discriminator tried was the class file's own: a zero-argument closure whose
`CloiureWriter.formLine(target)` equals `lineOf(ne)` -- the row covering the
`new` in the host method -- is a `#()`, because a written `(fn [] …)` on its own
line records that line instead. Built as a text-keyed membership channel
(`CloiureBody.SHORTS`, read by `CloiureSugar.closure` off
`Form.src.substring(start, end)`, the `EXACT`/`PINNED` pattern), it fires in
**seven emitted files** across `cloiure.core` and `cloiure.pprint` and is wrong
in nearly all of them. `(dosync …)` and the `dotimes`/`for` expansions both wrap
their body in a `(fn [] …)` that sits on the host's own line, so the rule emits
`#(loop [i__1 (int 0) …)` in `core.clj`, `core_deftype.clj`, `core_proxy.clj`,
`genclass.clj` and `utilities.clj` and `#(do (ref-set …))` in
`pretty_writer.clj` -- and those `loop` wrappers are exactly the forms
`CloiureSugar.dotimes` and `forComp` must still see as `(fn …)`. Of every firing
only `core.clj:4490`'s `#(gensym "default__")` is a real source `#()`.

The library has **18** zero-argument `#(` sites and the macro-written wrappers
outnumber them by file, so the equality is a necessary condition and nothing
like a sufficient one. **`#(` is also not parseable by `CloiureSugar`**:
`read()` consumes only `'` and `^` as reader prefixes, and `literal()` reaches
`#(` by setting `Form.pre` on an already-parsed tree, so a `#(` written straight
out of `CloiureBody` would have to be met by a parser change as well.

## A firm-skeleton `settled` chosen by cut count or by line spread collapses `gvec.clj`'s `ams` (2026-09-13)

Three criteria were built for preferring the firm subsequence over `settled`'s
ordinary monotone suffix. Preferring it whenever the ordinary search *would*
fail at a lower floor is a no-op, because the search always succeeds at its top
floor with a single cut; preferring it when it holds **more cuts**, and when it
spans **more distinct lines**, both take `gvec.clj:506`'s `(def ams {:int
(reify …) …})` -- eight `reify`s the base correctly spreads over lines 506-514
-- and collapse all eight onto 506, which would lose eight byte-identical
classes. Only `spread(kept) < 2`, the ordinary search having produced a single
line, separates `core.clj:7246` from it. Each cost one build and one pair of
per-namespace decompiles, about three minutes each.
## `deepRecur` descending a `(let …)` too, and `recurOut` without an arity guard (2026-09-13)

Both were measured against a re-derived base of `class=2718 differing=32` in a
worktree off `fe531755`.

**`splitRecur`'s `let` branch recursing with `deepRecur` rather than with
`splitRecur`** reproduces the 2026-09-07 entry above exactly, six days and
several rules later: `+1 cloiure/pprint$fixed_float`, `-1
cloiure/core$load_libs`, `cloiure/core.clj` in the radius, and `load-libs`'s
`(doseq [arg args] …)` written out as its raw chunked loop. The gain it was
written for -- `pprint$pprint_ns_reference$fn__1` -- does **not** arrive from it:
that class needs `recurOut` at the `bind` site, which reaches the same shape
without touching the walking copy. So the descent is still a cost with no gain
of its own.

**`recurOut` without `chunkedRecur`** is **2 gained, 9 lost**:
`core$generate_class$emit_forwarding_method__1`, `$emit_unsupported__1`,
`$fn__5`, `$fn__6`, `core$generate_proxy`, `$fn__5`, `$fn__6`,
`core$load_libs`, `core$print_throwable`. Dumped module-wide it is 93 distinct
sites in 16 classes and **every loss carries a four-argument chunked-seq
recur**; the arity guard costs the rule nothing.

**And the narrow gate written for it is inert for a reason worth keeping.**
Requiring `lv.getEnd()` to be an exact member of `contAt.get(tail)` -- the
binding's scope closing precisely where the recur begins -- fires at **0 sites**,
including the class it was written for, while the census taken with the rule
*active* says the condition holds there. Refusing the inner `let`'s hoist changes
what `contAt` records for the outer one, so the gate reads offsets its own
refusal moved. **A gate whose evidence its own decision perturbs cannot be
scored from a run in which it was disabled** -- the `CloiureSugar.carry`
identity-flag lesson, in the offsets rather than in the names.
## A `LineNumberTable` row at a `getstatic EMPTY` is not 86 sites, it is six (2026-09-13)

`EmptyExpr.emit` writes no line and `StaticFieldExpr.emit` writes one at the
same `getstatic`, so "a row opens at this offset" looks like a complete
discriminator for `{}` against `cloiure.lang.PersistentArrayMap/EMPTY`. Counted
naively over the 2718 AOT classes it fires at **86 of 275** sites in 73 classes,
68 of them byte-identical -- which reads as 68 classes at risk for 2 gains and
would have been refused on those grounds.

Both halves of that reading are wrong. **25 of the 86 are pc 0**, where the row
is the method's own `fn` line and the getstatic contributed nothing; the
decompiler's own `lines` walk already starts at pair 1 for exactly that reason,
and under that convention the count is 58. **45 of the remaining are one source
site**: `core.clj:4510`'s long spelling inside `destructure`'s syntax-quoted
template, emitted into every destructured map in the library and consumed
whole by `CloiureSugar.normalised`, so it is invisible in the emitted text and
cannot be a decision. `grep`ping the shipped `.clj` for the long spelling finds
**six** sites, and five of them are the rule's whole population.

The cost was one blanket build measured at **1 gained, 9 lost** -- and the loss
was not the row at all but the destructuring inverse ceasing to match, which is
the third time a text-keyed matcher has turned a correct emission change into a
regression somewhere else entirely. **Grep the library for the construct before
counting its occurrences in the class files**; the class-file count includes
every macro template's expansions and the source count does not.

## `cljround.sh`'s `0 newly differ` passed an 11-class regression, because its baseline is stale at 41 (2026-09-13)

The `EMPTY` rule's first gate read `== all clean` with
`cljround.sh` at `byte baseline 41: 30 now match, 0 newly differ` -- and
**90.60% byte identical against master's 100.00%**. The baseline file records a
41-class byte front that has since been closed to zero, so "30 now match, 0
newly differ" is arithmetic against a state eleven classes worse than the live
one: any regression that stays inside those 41 is invisible to the gate's own
verdict line. **Read the percentage line, not only the baseline line**, or run
`cljround.sh` against a master build for the comparison -- which is what found
this, `ALLIIN_MODULES=<master build> ./test/cljround.sh`, six minutes.

The regression itself is the emit-side prefix trap CLAUDE.md names.
`CloiureSugar.emptyArrayMap` matched the destructuring chain's tail against the
literal `"cloiure.lang.PersistentArrayMap/EMPTY"`, and `cljround.sh` decompiles
upstream's `clojure.jar`, where `CloiureBody.field` emits
`clojure.lang.PersistentArrayMap/EMPTY` -- correctly, since an emitted runtime
name carries the prefix its input used. So the destructuring inverse fired on
our module and not on upstream's, and eleven classes of `clojure.walk`,
`clojure.set`, `clojure.zip` and `clojure.string` lost it. `isRuntimeAtom`, the
atom analogue of the existing `isRuntimeCall`, restores `117 of 117, 100.00%`.
**Any new literal runtime name in a matcher needs the `clojure.`/`cloiure.` pair
on the day it is written.**
## `logicalBlock`'s missing span carry is inert, and `lineSpanning` for a new form's row (2026-09-13)

**`CloiureSugar.logicalBlock` has `forComp`'s missing-`carry` defect and it is
worth nothing.** The 2026-09-13 brief named it as the same hole at 17 firings.
It is: the built form is `made` with `src == null`, so `rekey` has no `was`
text. Instrumented, all 18 firings have a span available and, with the span
carried, all 18 `rekey` lookups find a line -- 77, 93, 111, 112, 128, 191, 199,
230, 281, 298, 299, 314, 329, 335, 350, 353, 393, 1286. The emitted tree is
`diff -rq`-identical either way, module-wide, because `logicalBlock` is gated on
`pprintNs()`. The difference from `forComp` is that there the placement belonged
to the **call** the rewrite wrapped and the consumed `let` had no key at all,
where here the consumed `if` has one and it is the line the form already opened
on. Kept as bookkeeping, not as a gain; cost one build and one fast decompile.

**`lineSpanning` is the wrong reading for a new form's own row.** Placing
`CloiureBody.splitAbove`'s nested `let` at `lineSpanning(as.getRight())` measured
**inert**: the range's first offset is the `aload_2` feeding `RT.charCast`, whose
`LineNumberTable` row is the enclosing `condp`'s 1137, and a cut for a line
*above* the cursor is one of the 2130 genuinely lost. `lineOf` takes the
exprent's own bytecode set -- pc 147, row 1149 -- and the cut fires. One build
and one whole-module decompile. The general form: **a placement taken from a
bytecode range starts at whatever pushed the first operand, and that instruction
belongs to the enclosing form.**

## The if's own line read from its head basic block, wholesale (2026-09-13)

`Compiler.IfExpr.emit` writes `visitLineNumber(if.line)` at the mark before the
test, so `lineAt(is.getFirst().getStartEndRange().start)` is the `if` form's own
line by construction, where `lineSpanning(is.getHeadexprent())` reads the
conditional **jump** and therefore the line of the last sub-expression of the
test. The first reading looks strictly better and is the **fifth** `lineAt`
reading to be tried. Scored by printing both at every `if` placement over one
per-namespace decompile: in `cloiure/main.clj` alone they disagree at **38 of
76** placements, **eleven of them inside `main$ex_str`, which is
byte-identical** -- `span=275 alt=268`, `span=301 alt=308`, `span=315 alt=338`.
Guarded on the rendered test being the `^{:once true}` wrapper the reading is
right and the population is two sites; ungated it is a rewrite of half the `if`
placements in the library. Not built.

## `main$ex_triage` cannot close *without the `cond-> inverse`*: the reference's own line table is non-monotone (2026-09-13)

Priced with `cljone.sh` at `delta 0 plus 0 minus 0` and a 66-line `javap` diff,
all of it 19 `LineNumberTable` rows and one `LocalVariableTable` block.
`cond->`'s generated `if`s carry the `cond->` form's line and a source-written
test keeps its own, so the `:execution` clause records 260, 260, 260 at pcs
1637/1676/1715, **263** at 1719/1744/1792 for `(or fn (and source method))`, and
**260** again at 1840/1879 for the clause after it. A forward-only cursor gets
at best two of those three: keeping everything on 260 is three rows wrong,
cutting the `(or …)` alone to 263 is two. The class needs zero, so no placement
rule reaches it **while the expansion is written out**. Only `macroexpand1` can
give a form a line lower than its text position, so the `cond->` inverse is the
class's only preimage and is a requirement rather than an option; the dossier
entry is in `doc/tables/2026-09-13-unsolvable-dossier.md`. Refused without a
build.

**Built and closed the same day.** The reading above is right and the inverse
was the whole of it, plus two things it makes possible rather than needs:
merging the `case` arms the gensym had been keeping distinct, and splitting the
flattened `let` at `main.clj:232` back apart so the reference's
`LocalVariableTable` order comes back. `class=2718 differing=14 -> 13`;
`doc/RULES.md`, "The other four `cond->` chains".

## Emitting `#()` for a zero-argument closure, to recover its inherited line (2026-09-13)

`FnReader` returns a bare `(fn* [] body)` with no metadata, so a `#()` takes
`lineDeref()` -- the enclosing seq form's line -- while an explicit `(fn …)`
carries its own. That is a real difference the class file records, and it is the
whole of `cloiure/main$repl$fn__2`: `#(identity true)` at `main.clj:418` records
`line 416: 0` in every method, and our `(fn [] (identity true))` at emitted line
417 records 417. There is no local evidence to choose the spelling for a
zero-argument closure -- the `p1__N#` gensyms that decide it for `#(… %)` do not
exist -- so the only rule available is "emit `#()` wherever a `(fn …)` pin
cannot be honoured". The library writes **188** `#(` against **18** `(fn [])`
and the emitted tree **172** against **69**, so **51 sites** would change
spelling to gain one class. Refused on the same arithmetic as the `set!` reading
and the doubled pc.
**`^{:line N}` closes a line-tier class and must not be a rule.** `MetaReader`
defaults rather than sets the reader line, so an explicit `:line` in a metadata
map wins over the opening paren's; written into the emitted
`cloiure/java/io.clj` it closes `io$escaped_utf8_urlstring__GT_str` outright
(`cmp` over the compiled library, **3546 compared, 0 differing**), which is the
one class no reader layout can reach, because `ListReader` stamps the paren and
the reference wants an enclosing call's row **above** a row of a form inside it.
It is refused on two counts and neither is decidability. Permitted generally it
is the `LineNumberTable` copied back into the source and the whole `LINES` tier
closes by construction. Bounded to the only unreachable case it is **1 class to
gain against 26 sites in byte-identical classes**: the library has 27 threading
forms whose steps span more than one line -- `->` 11, `doto` 10, `cond->` 4,
`->>` 2 -- and exactly one of them is in a class that differs.
`doc/tables/2026-09-13-unsolvable-dossier.md` has the entry and the probe.

**Do not shorten a top-level form when moving a line: the next form's classes
record where this one ended.** The first `^{:line}` patch pulled the body onto
line 44 and left 45 blank; the target class closed and **ten**
`cloiure/java/io$fn__N` classes newly differed, three bytes each, with
`javap -p -c -l -constants` identical on every one. It is the
`SourceDebugExtension`: `*L 45#1,26:45` became `44#1,27:44`, because Clojure
writes the SMAP from the top-level form's `LINE_BEFORE`/`LINE_AFTER` and
`LINE_BEFORE` is where the reader stood when the form began -- the closing line
of the form before it. Cost one `cljone.sh` run; the diagnosis was `dd` over the
three differing offsets, which named the SMAP immediately where `javap` said
nothing.

## The general head hoist, 847 decisions and 0 of its two targets (2026-09-13)

"The form's head left at the end of the previous line" is the symptom label
`doc/tables/2026-09-09-lines-tail-19.md` gave the largest and widest-risk group
in the `LINES` tier, and `doc/tables/2026-09-13-unsolvable-dossier.md` §3 priced
`cloiure/core/VecSeq`'s two remaining rows as needing it. Built as the label
reads -- for every cut whose innermost enclosing bracket is a `(`, with no cut
between that paren and the cut, the paren `cuttable` and not `owned` by a
placement, move the cut back to the paren -- it fires **847 times in 29 of the 45
emitted files**: `do` 295, `throw` 123, `finally` 42, `let` 40, `loop` 24,
`recur` 18, and a long tail.

**It moves neither of the two sites it was written for.** `gvec.clj`'s
`(recur (inc i) (next s))` and `(or (instance? …) (instance? …))` each already
have a cut at their own opening paren, so the "no cut in between" guard refuses,
and the emitted text is byte-identical at both. The heads are left there by the
**nesting lowering loop** destroying those cuts with a junk kid line, which is a
different mechanism in the opposite direction -- `doc/RULES.md`, "A nesting
lowering may not take a cut below the line the cursor will already be on".

Cost: one build, one module decompile, one radius diff; no AOT, because a rule
with 29 files of radius that provably misses both targets does not need one.
**A symptom partition named a mechanism that does not exist**, and the cheapest
check was the one that found it -- printing the body's whole cut list rather than
reasoning from the emitted text.

## The fire-ability guard keyed on the host's line rather than the running maximum (2026-09-13)

The same lowering loop, guarded with `before = max(line of the cut at hosts[i],
…)`: **1 gained (`core/VecSeq`), 1 lost (`core$_cache_protocol_fn`)**,
`differing` 14 -> 14, radius 10 emitted files. At `core_deftype.clj:596` the
`^java.lang.String (str …)` cut is correctly lowered 598 -> 596 by the string
literal inside the `str`, and 596 is *also* the line of its host
`(throw (java.lang.IllegalArgumentException. …)`, so the host test refuses a
lowering that must stand. The running maximum of the preceding cuts is 596 too
and allows it, because `emit` fires on `cut[1] > out.line`: **a lowering that
lands on the cursor's own line is a free no-op and the common case, and only a
lowering strictly below it is dead.** One build and one AOT; the correct guard
was two lines away.
## The `nil` half of the deep peel: 6 lost, 0 gained (2026-09-13)

`deepPeel` finds its tail among the registered continuations and then has to
remove it. Where the tail is the `B` of a `(do A B)` the surgery is exact --
replace the node with `A`. Where it is the **else arm of an `(if …)`**, which is
how a `doseq`'s exit continuation is rendered, the only available surgery is to
write `nil` in its place, and that reads right: a `doseq`'s exit arm is `nil`.
It is the one shape `cloiure/core$generate_class`'s `mm` needs -- slot 55, start
5108, **length 1527** against our 3363, with the continuation registered at
exactly **6635**, `(do (if main …) (loop [seq_7 (seq exposes) …]))`, occurring
once, `free=false recur=false short=false`.

Built and measured with `insideLoop` already in place: `class=2718
differing=20` against 14, **6 lost and 0 gained**, and `mm` itself did not move
-- its `let` still runs to `[cname (.toByteArray cv)]`. The six are
`core$fn__58`, `core$parse_opts_PLUS_specs`, `core$generate_proxy` and three of
its nested classes. So the arm form of the surgery costs six classes and buys
nothing, and `mm` is refused by something upstream of the surgery that the
run did not name.

What the run did establish, against the dossier, is that **`peeled` is reached
for `mm`**: a print at each branch of `bind` reads `BRX name=mm
cls=cloiure/core$generate_class rooted=false slot=mm lvt=5108/6635`,
`above=0 doto=false`, `led=false`, `inside=false`, `reached outlen=13309`. The
2026-09-13 dossier's "`mm` produces no `PEELX` line at all, so `peeled` is not
reached for it" is wrong; `peeled`'s spine walk runs and finds nothing, and
`deepPeel` then refuses.

## A peel guards its tail and strands a `recur` in its head (2026-09-13)

`peeled` checks `strandsRecur(rest)` on the tail it is about to move out, which
is right as far as it goes. The peel emits `(do (let [name value] head) tail)`,
so whatever was last in `head` stops being in tail position: a `recur` there was
legal before the peel and is not after. Two whole-AOT runs died on it --
`Syntax error compiling recur at (cloiure/genclass.clj:401:1016)` and at
`(cloiure/core_proxy.clj:251:296)`, `Can only recur from tail position`, with
`class=0 differing=0 caused=2`, which reads as 2718 classes gained. The fix is
one more call to the same predicate on `head`.

## `--thread-count=1` changes the emitted `core.clj` (2026-09-13)

An instrumented whole-module decompile has to be single-threaded to be
parseable, and that is not the same program. At `8cdaa4ea` plus the deep-peel
rule, a `--thread-count=1` decompile and a default-thread one differ in exactly
one line: `core.clj:2614`, where `juxt`'s `#(conj %1 (apply %2 x y z args))`
comes out as `(fn [p1__6# p2__5#] (conj p1__6# (apply p2__5# x y z args)))`.
`CloiureSugar` keeps `SUBS`, `SHIFTED` and `HELD` in `ThreadLocal`s that are set
per unit, so units sharing one thread see each other's state.

It costs 71 classes on `test/cljhalf.sh` -- `differing=85` against 14 -- because
a `#()` that stays a `fn` renumbers nothing but does change the class, and it
looks exactly like a regression in whatever rule the run was testing. It cost
one full measurement cycle to attribute: the isolation that named it was two
`cljhalf.sh` runs over the base tree with one file swapped in at a time
(`genclass.clj` alone `differing=14`, `core.clj` alone `differing=85`), and then
a default-thread decompile of the same build, which is `cmp`-identical to the
base outside `genclass.clj` and `cl_format.clj`. **Take the verdict from a
default-thread decompile; use `--thread-count=1` only for the print.**

## `sunk`'s `UNSUNK` refusal is not what keeps the `when-let` out of `.visit`'s argument (2026-09-13)

`genclass.clj:270` writes `(when-let [ifc (seq interfaces)] (into-array (map
iname ifc)))` as the last argument of `(. cv (visit …))` and we hoist it into a
`let` above the call; the reference evaluates the `seq` **after** the other five
arguments are pushed, so the class file records argument position. Reading
`sunk`, the walk descends to the `(if temp__2__auto__ …)` node, `"if"` is in
`UNSUNK`, and the arm `if (UNSUNK.contains(at) && (!"let".equals(at) || start ==
0)) return null` refuses. Letting it `break` instead -- so the `let` wraps the
whole `if` -- whenever the first free spot lies inside the `if`'s **test**, which
is the shape that cannot move an evaluation, is **inert**: a whole-module
decompile is `cmp`-identical to the one without it. Traced, every `sunk` call
for `temp__2__auto__` module-wide ends with `start=0` and
`earlier=2147483647`, so the descent never happens and the refusal is
upstream -- one of `count(out, name) == 0`, `firstOffset(as) < 0` or an empty
`freeSpots`. Reverted; the head of that population is still unnamed.

## Two blanket readings of "the tail is past the scope", 2 lost each (2026-09-13)

`outside` reads `contAt.get(tail).ceiling(lv.getEnd())`, and the set holds every
occurrence's offsets. Two ways to refuse a stale one were built and measured
before the monotone floor landed, and **both cost exactly 2 classes and gained
0**: `at.first() >= lv.getEnd()`, and `ceiling(end) != null` together with "no
registered offset in `[lv.getStart(), end)`". Each reads `class=2718
differing=16` against 14 and loses
`cloiure/core$generate_class$emit_forwarding_method__1` and
`cloiure/pprint$pprint_ns_reference$fn__1`. Both of those tails carry an offset
below their own scope end which belongs to an **earlier** occurrence, so a test
anchored at the binding's start cannot tell it from the tail's own; the walk's
running floor can, because by the time the tail is reached the floor is already
past it.

## `mm`'s peel is blocked by the surgery, and neither generalisation reaches it (2026-09-13)

`cloiure/core$generate_class`'s `mm` is slot 55, start 5108, **length 1527**
against our 3363. `deepPeel` finds the tail and every guard passes --
`DPX name=mm end=6635 inLoop=false outlen=13309`, `DPCAND len=7186 spot=6110
last=6110 off=[6633, 6635] pre=<space> post=) free=false recur=false
short=false` -- and then `DPEND … head=null`: no node of the body closes at the
tail's end with a shape the surgery knows. Two generalisations were built and
are **inert**, the whole emitted tree `cmp`-identical: writing `nil` over the
tail when its parent is an `(if …)` that is the direct body of a `(loop [`, and
dropping the last element of a parent `(do a b … tail)` of any arity. So the
parent is neither, and the 16 closing parens before the tail
(`before=[nil 0 0)))))))))))))))) ]`) say it sits at the bottom of a deep nest
whose head has not been printed. The next probe to write is one that prints the
parent's head, not another guess at it.

## The `mm` peel's parent is a `when-let`'s `if`, and blanking it breaks whichever inverse owns that arm (2026-09-13)

The parent of `core$generate_class`'s `mm` tail is now printed rather than
guessed: `PARENT at=4654 head=(if temp__2__auto__7 (let [seq_6 temp__2__auto__7]
(if (chunked-seq? seq_6) …`. It is the `when-let` of the `doseq`'s **walking**
arm, four parts, and the continuation is its else. So `nil` is the right value
there -- a `when-let`'s else *is* `nil` -- and the surgery was narrowed to
exactly that shape, an `(if T A tail)` whose test is a `temp__N__auto__`.

It still costs **5 classes for 0**: `class=2718 differing=19` against 14, losing
`core$parse_opts_PLUS_specs`, `core$generate_proxy` and three of its nested
classes, and the emitted `core_proxy.clj` shows why -- the `for` comprehension
at `core_proxy.clj:230` comes out as its raw `iter__1__auto__` lazy-seq
expansion. `for`'s inverse reads the same `when-let` shape that `doseq`'s does,
and a continuation removed from that arm is a continuation the inverse no longer
finds. The guard that would separate them -- does a macro inverse own this arm?
-- lives in `CloiureSugar`, which runs after `CloiureBody` has already made the
cut and sees only the rendered text. This is the destroyed-fact pattern of
`CLAUDE.md`'s "What the evidence is", not a missing predicate.

`mm`'s extent therefore needs the peel to be made **after** the resugar, or the
resugar to be told what was removed; neither exists today.

## A syntax-quote cut lowered to its earliest unquote: 0 gained, 2 lost (2026-09-14)

**Half retracted the same day.** `quoteOpen` is the loss and `CloiureSugar
.ranked` is what pays: shipped alone it is **1 gained and 0 lost**, closing
`cloiure/core$with_open`, with an emitted radius of one file. The pairing was
the mistake, not the ordinal placement. `doc/RULES.md`, "A re-keyed form takes
the line of its own occurrence, by ordinal".


`CloiureWriter.quoteOpen` -- lower a cut whose text begins with `` ` `` to the
lowest line among the cuts inside its reach -- is *correct* about what it
claims. A syntax-quote template has no `LineNumberTable` row of its own, because
`SyntaxQuoteReader` builds the `(seq (concat (list …) …))` structure with
`RT.list` and reader metadata reaches only the unquotes; `record()` therefore
places a template on the row its **last** unquote left behind. `cloiure/core
$with_open` is the worked case: the reference's template occupies pcs 306-618
and carries `3853: 306` then `3857: 518`, where 518 is `(bindings 0)`, while we
place the whole template at 3857.

Paired with `CloiureSugar.ranked` -- give a re-keyed form the line of its own
occurrence, by ordinal, when the bare key occurs as many times in the body as
its `seconds()` set has lines -- it produces a layout that closes `with_open`'s
line half exactly (`cljone.sh`: zero `line` rows against the reference, three
different layouts all work). Over a module decompile it measures
`class=2718 differing=9 -> 11`: **0 gained, 2 lost**. `with_open` does not close
because its const half is a separate difference, and `core$fn$psig__1$fn__1` and
`$fn__2` break because at `core.clj:4700` the lowered cut lets a later cut fire
between the `` ` `` and the list it quotes, leaving `(if post \`` at the end of
one line and `((cloiure.core/let …` beginning the next. Emitted radius four
files, seven syntax quotes moved in `core.clj` alone.

**The general lesson is the masking.** The base emission of `with_open` is right
by accident: the firm cut at `~(bindings 0)` carrying the *other* occurrence's
line, 3853, is what raises the floor in `cuts()`'s `live`/floor pass, and that is
what deletes four template cuts that are themselves wrong at 3857. One wrong
placement was hiding four, and repairing the one exposed the four. A placement
fix that is locally correct can therefore cost classes whose correctness
depended on it being wrong -- which is the same shape as the byte-identical-class
rule, one level down.

## The constant-registration inversion is recorded and unsound (2026-09-14)

**Retracted the same day: the window is unsound and the *inversion* is not, and
the two are different tests.** The window below asks whether the boxed zero's
index sits between the last index used before the site and the first index used
after it. Add one condition -- that the zero's index be **lower** than the index
of the constant first used after the site, which is what "inversion" means --
and the three wrong classes fall out by their own arithmetic. Scored over all
3546 reference classes with javap and 45 lines of Python: **86** `lconst_0; lcmp`
sites, 5 pass the window, **1** passes the inversion, and it is
`cloiure/core$with_open`. `cloiure/pprint$float_parts_base` reads
`minidx=8 firstidx=8` at all three of its sites and `cloiure/pprint$rtrim`
`minidx=8 firstidx=8 maxbefore=-1`: their `Long 0` is the *first* constant used
after the test, so its index being in the window is what plain form order already
predicts and proves nothing. In `with_open` `Symbol do` (index 13) is used at pc
276 and the zero (index 9) at 303, so the zero was registered before the template
and the comparison is the only thing between. `doc/RULES.md`, "A constant
registered before a constant used earlier is a literal an intrinsic swallowed".


`const__<i>` is the constant's index in `ObjExpr.constants` and only
`usedConstants` get a field, so **an unused registration is a gap in the
`const__N` sequence** and the class file does state the registration count --
correcting `doc/tables/2026-09-13-unsolvable-dossier.md`, which closed the
comparison-spelling family with "no field and no value anywhere in the class
file". What is not available is a way to *read* it without modelling
`Compiler.registerConstant` over the macroexpanded form.

The strongest local test -- an intrinsic zero-comparison at pcs `[s,e)`, a used
boxed `0` whose index lies strictly between the index of the last constant used
before `s` and the index of the constant with the earliest use at or after `e`,
and whose own first use is at or after `e` -- fires in **4 classes and 5 sites**
module-wide and is wrong in one of them. `cloiure/pprint$float_parts_base`
writes `(neg? exploc)` and `(neg? dotloc)` at `cl_format.clj:546-547`, one
argument, and its `Long 0` at index 8 is the `0` of `(subs s 0 dotloc)` on line
549, registered in form order after the tests; the five indices between
`const__2` and `const__8` are `neg?` and `subs` var registrations. The window
cannot tell an unused boxed literal in the gap from unused var registrations in
the gap. Requiring a real anchor (`before >= 0`) drops `convert_ratio` and
`rtrim` and leaves 1 to gain against 1 byte-identical class with two sites.
## A valueless `def` cannot be moved to its metadata line: it steals the next form's `SourceDebugExtension` (2026-09-14)

`writeBootstrap` gives `owns.get(i) <= 0` to every `def` with no bound fn class
and no `LineNumberTable` row of its own -- `(def map)`, `(def
global-hierarchy)`, the four `(def ^:dynamic ... *1 *2 *3 *e)`, seven
`declare`s, `(def ^:declared ^:redef load)` and the `assert-valid-fdecl` stub.
They come out on consecutive lines because `out.to(0)` does nothing. Their Var
metadata names the right line in every case, so extending `bootCuts` to open
them there is two lines, and it is **17 of the 40 reference-only reader
positions `core__init` still wants**.

Measured three ways, all at **16 classes lost and 0 gained**:

| variant | `core__init` delta | `differing=` |
| --- | ---: | ---: |
| the rule as landed (`own > 0`) | 356 | 11 |
| plus `own <= 0` opened at the metadata line | 320 | 27 |
| the same, refused unless the next form's `own` is above it | 320 | 27 |
| the same, with the close padded to `formClose` under a joined text | 346 | 27 |

The mechanism is the `SourceDebugExtension` trap of
`doc/tables/2026-09-13-unsolvable-dossier.md`, from the other side. Opening
`assert-valid-fdecl` at `core.clj:222` and letting it close on 222 rather than
223 takes `cloiure/core$sigs`'s SMAP from `*L 223#1,39:223` to
`*L 222#1,40:222`, and `core$sigs$asig__1` and `$resolve_tag__1` with it: **a
top-level form's closing line is recorded in the next form's classes, so a rule
that opens a form later must keep its close where it was.** The fourth variant
above does pad the close and still loses 16, because `formClose` has no span for
a form with no `own`, and padding it at all moves `core$intern` and
`core$while`, which were right. The population behind it is
`cloiure/core$map` and its eight nested classes, `core$trampoline`, `core$mapcat`,
`core$sigs` and `core$data_reader_urls` -- four probes, four full AOTs, and the
gain never exceeded 36 opcodes of one class that cannot close anyway.
## Descending the sink through a root `do` without the operand-stack guard (2026-09-14)

`CloiureBody.sunk` stops at `UNSUNK`, which contains `do`, and every reify method
whose source ends in a trailing `nil` renders as `(do BODY nil)` -- so the whole
family was unreachable. Letting the descent cross a root `do` whose covering
child is a call closes `cloiure/reflect/AsmReflector$fn__6` and **breaks three
classes**: `differing 9 -> 11`, 1 gained and 3 lost. `core.clj`'s `seque` is
`(let [drain (fn drain [] ...)] (do (send-off agt fill) (drain)))`, the covering
child of `drain` is `(drain)`, and `callOfName` is true there -- it is negated in
the guard, so a call of the bound name *licenses* the sink -- giving
`(do (send-off agt fill) (let [drain (fn drain [] ...)] (drain)))`, which creates
the closure after the `send-off` where the class file creates it before.
`core$seque`, `core$seque$drain__1` and `core$seque$drain__1$fn__1` all differ.

The guard that separates them is `stackAfter(as) > 0` -- the operand-stack depth
after the binding's own store. `AsmReflector$fn__6` stores `flags` at depth 7,
with the four `swap!` arguments and the varargs array still on the stack; `seque`
stores `drain` at depth 0. Shape matches **1459** times in `cloiure/core` and
fires **0**; the emitted radius with the guard is one file.

## `^{:line N}` bounded to "a multi-line threading form" was priced against the wrong population (2026-09-14)

`doc/tables/2026-09-13-unsolvable-dossier.md` priced the bounded `^{:line N}`
rule for `cloiure/java/io$escaped_utf8_urlstring__GT_str` at **1 to gain against
26 sites in byte-identical classes**, from a source-side count of threading forms
spanning more than one line (`->` 11, `doto` 10, `cond->` 4, `->>` 2). Both
halves are wrong. `doto` and `cond->` expand to statement sequences and never
nest; a `->` step that is a bare symbol is built with `(list form x)` and carries
no metadata, so it inherits the outermost step's line (`browse$macosx_QMARK_`
records `18:0 20:5 20:11 20:22`, nothing on 19); and `NewExpr` emits no
`visitLineNumber` at all, so `core$load_string.invokeStatic` records one row for
a two-line `->` of two constructors. Measured in `CloiureWriter.Fn.cuts`, the
condition "a cut for a host-interop call strictly contains a cut for a
host-interop call on a lower line" fires **once over the whole module** -- the
target itself, `cloiure/core` contributing 0. The number at risk is 0, not 26.

What still blocks the class is narrower and worth stating on its own: the
emitter-side trigger has to be *both* forms being row emitters, and a crude
version of it is two orders of magnitude too wide -- any containment inversion is
**666** sites module-wide (345 in `cloiure/core` alone), and restricting only
the outer to host interop leaves 6.
## 2026-09-14 -- `argSunk` without its shape gate, and the `SPANS` guard that cannot fire

**Sinking a binding into the argument that reads it, gated only on the operand
stack, costs a class.** `opensEmpty` false plus `stackBefore(ms)` at least the
count of arguments already pushed is sound about *evaluation order* and says
nothing about *which macro* the binding belongs to. `main.clj:150` writes
`(.setLineNumber (if (and line (or eval-file (not= pre-line line))) line
line-number))` and the rule sinks the `and__1__auto__` binding into
`.setLineNumber`'s argument, which leaves `CloiureSugar` a
`(let [and__1__auto__ line] (if (if and__1__auto__ (or …) and__1__auto__) line
line-number))` it cannot fold: the `and` expansion wants its `let` *immediately*
around the `if` that tests the name. `differing=10` against 9, 0 gained and 1
lost, one build and one module decompile. Requiring the sunk argument to be
`(if NAME …)` -- the `when-let`/`if-let` shape, where the `let` and the `if` stay
adjacent -- is 0 lost with the same gain. Cost: one full cycle.

**And the guard written first could not fire at all.** `argSunk`'s original
ordering guard asked each argument ahead of the sink for a `SPANS` entry ending
at or before the binding's `LocalVariableTable` start.
`(+ cloiure.asm.Opcodes/ACC_PUBLIC cloiure.asm.Opcodes/ACC_SUPER)` reads
`span=-1..-1`, `note()`'s conflict marker, because that exact text occurs at more
than one offset in `genclass.clj` -- the text-keyed map family of
`doc/tables/2026-09-09-text-keyed-maps.md`, met from the consuming side for the
first time. **Before writing a guard that reads `SPANS`, check the key is
unique**; `StackDepths` answers the same ordering question without a text key.

## The `->` rewrite ungated by its own disturbance (2026-09-14)

`CloiureWriter.threaded` turns a containment inversion the reader cannot express
into a `->`. The *proof* that no layout exists -- an enclosing form's row strictly
above the row of a form nested inside it, `ListReader` stamping the opening paren
-- holds at **7** sites in four files, and firing at all seven is **1 gained, 2
lost**: `cloiure/java/shell$sh` and `cloiure/core$generate_proxy$gen_bridge__1`.

Neither loss is the rewritten form. `shell$sh`'s only wrong row is `line 116:
314` where the reference writes `line 118: 314` -- a *neighbouring* `(do (if in
…)` that the nesting loop lowers once the text around it changes length. Both
losses are collateral, and the four sites in `cloiure/string.clj` are collateral
too, costing nothing only by luck.

So the proof is not the rule. Two syntactic narrowings were considered and both
are arbitrary -- requiring the step to keep an argument (excluding `(-> X (f))`)
and requiring the inverted form to be strictly inside the threaded argument
rather than being it -- because every one of the seven is a genuine inversion and
the only thing separating them is whether the emitter already reached the
reference bytes without the rewrite, which is the answer being used as the rule.
What is not arbitrary is the *cost*: recompute the cut list over the rewritten
text and decline unless the multiset of cut lines is unchanged. That is "score a
reordering candidate against the classes that already match", done inside the
emitter rather than in a census, and it takes the rule to 1 site, 1 gained, 0
lost.
## `exitPeel` without `soleEnd`: a correct peel that splits a source `let` vector (2026-09-14)

Lifting a `doseq`'s exit continuation out of the `let` that bound its collection
is right whenever the `LocalVariableTable` ends that local before the tail, and
`core_proxy.clj:245`'s `reflect-Method-keyfn` (1854/3132) passes that test. It is
still the wrong place to fire, because nineteen locals of `generate-proxy` end at
3132 -- they are one source `let` vector -- and peeling the last of them alone
produces `(do (let [reflect-Method-keyfn …] …) TAIL)`, after which the emitter no
longer flattens the chain: the `(for [iface interfaces …] …)` at `:229` comes out
as its raw `iter__1__auto__` expansion and `[mm ifaces-meths]` at `:234` loses its
init. Cost one build and one per-namespace decompile. The fix is `soleEnd` -- no
other local may end where this one ends and start before it -- not a narrower
description of the `if` being peeled.

## "`mm` does not move under the arm-`nil` surgery" (2026-09-14)

Recorded on 2026-09-13 and wrong. With the surgery narrowed to the chunked-loop
exit, `cljone.sh` over the substituted `cloiure/genclass.clj` takes
`core$generate_class`'s raw `javap -p -c -constants -l` delta from **1028 lines
to 108**, and all 108 are `LineNumberTable` rows: the slot renumbering, the
`LocalVariableTable` and the pool all close. `mm` moves. What does not move is
the class, because the second half -- the placement key the lift orphans -- is a
separate rule.

## `restitch` alone (2026-09-14)

Re-keying the placements a tail-lift orphans, with the lift itself disabled, is
inert on `core$generate_class`: 1028 javap lines to 1006. The key that spans the
continuation is only orphaned once something lifts the continuation, so the two
rules have to land together.
## Refusing a `cond` chain's `low` lowering from any `:else` terminal, 2 lost (2026-09-14)

`CloiureSugar.cond` lowers a chain's `low` to the `rest.line` of a made
sub-chain, and for the terminal `(if :else false nil)` that line is a **unit-wide
minimum** over every chain in the file ending in `:else false` -- 102 in
`cloiure/gvec.clj`, seventy lines above the `deftype Vec` form that imports it.
Refusing the lowering whenever the sub-chain's first test is the atom `:else` or
`true` gets `core/Vec`'s wrong rows from 25 to 15 and gates at
**`differing=10` -- 0 gained, 2 lost**: `cloiure/pprint$fn__41` and
`cloiure/pprint$format_ordinal_english`, where `cl_format.clj:426` writes
`(print (cond …))` and `:1495` `(let [mod_case_writer (cond …)]` and the
lowering is **right**, because those terminals' texts are unique and the entry is
that occurrence's own line. Without it the `cond` head falls to the next line in
both.

**The discriminator is ambiguity, not the `:else`**: mark the built `cond` vague
when its source text is in `seconds()` -- the map that exists precisely because
the text was recorded at more than one line -- and refuse only from a vague
sub-chain. Same 15 rows, 0 lost. `doc/RULES.md`, "A `cond` chain's `low` is not
lowered by an ambiguous sub-chain".

Cost: one build, one module decompile and one `cljhalf.sh`.

## Guarding the `cond` clause pin with `!places.containsKey(bare)` -- subsumed (2026-09-14)

The clause pin calls `CloiureBody.note`, which lowers an existing `places` entry
to the minimum of the two lines **and** adds the pin's line to `seconds`; the
second half is the damaging one, because `hits()` then reads
`all.size() > spots.size()` and drops the key entirely. Sized over the
1624-class `cloiure.core`-plus-`repl` staging the pin fires at 36 sites, 14 with
no placement to overwrite (its intended case), 13 where the pin's line is already
there, and **9 where it changes the value**, seven of them in `core/Vec`.
Guarding it so it only supplies a missing placement measures `core/Vec` 25 wrong
rows to 23 -- and is **subsumed by fixing `low`**, because the pin's own guard is
`at2 > low` and with `low` right it is false at exactly those clauses. Both
changes together measure 15, the same as the `low` fix alone. One condition, not
two.

### The blanket sibling-spelling reading is 2 gained and 2 lost, and the loss is measured rather than argued (2026-09-14)

"Emit the spelling that reuses a var this class has already registered" as a
*blanket* rule -- fire wherever the class's pool carries a real two-argument
`cloiure/lang/Util.equiv` -- fires at **26 sites in 6 classes**, **12 right and
14 wrong**, and on the AOT it reads `class=2718 differing=5 -> 5`: it gains
`core$condp$emit__1` and `pprint$translate_param` and loses `core$mod` and
`pprint$format_ordinal_english`. Split by token it is `(== )` **11 right and 4
wrong** and `(zero? )` **1 right and 10 wrong**, so the `zero?` half carries
almost all the error.

**Three of the six classes it fires in are byte-identical today and only two of
the three actually change bytes.** `cloiure/string$trim_newline` takes
`(zero? index)` to `(= index 0)` and stays byte-identical, because no *used*
constant is registered after the change; `core$mod` and `format_ordinal_english`
do not. That join is the one that decides a spelling rule and it cannot be
reasoned out -- a registration that moves only unused constants is free, and
which those are is a property of the whole class.

Two narrowings were then measured and both are in the shipped rule. The **real
`Numbers.equiv` refusal** is what excludes `format_ordinal_english`, whose pool
carries `Numbers.equiv(Ljava/lang/Object;J)Z` -- a `(== …)` the library really
writes at `cl_format.clj:401`. The **call-argument test on the `zero?` arm** is
what excludes `core$mod`'s `(zero? m)` and `string$trim_newline`'s
`(zero? index)`. Neither `core$mod`'s `Util.equiv(ZZ)Z` nor `trim_newline`'s
`Util.equiv(CC)Z` can be a numeric comparison, so a descriptor filter excluding
those two shapes reaches the same two classes; it was not taken because it
leaves the nine bare-local `(zero? …)` sites of `cloiure/core/Vec` firing and
the call test does not.

### `(pos? …)` against `(> … 0)` has no pool evidence at all, and it is the whole of what `core/Vec`'s constant numbering still wants (2026-09-14)

With the `=` rule in, `Vec`'s used constant fields read `1 6 12 17 28 34 42 44`
against the reference's `1 6 12 17 28 34 41 43`: **one extra registration**, and
it is `gvec.clj:294`, where the library writes `(> (.count this) 0)` and we write
`(pos? (.count this))`. The analogue of `eqSpelled` would ask the pool for a real
two-argument `cloiure/lang/Numbers.gt`, and **`Vec` has none**: all five of its
`>` comparisons (`:229`, `:254`, `:263`, `:373`, `:412`) are in test position and
intrinsify, so the class registers `cloiure.core/>` with no methodref to show for
it. `Numbers.isPos(long)` and `Numbers.gt(long,long)` against a zero literal are
the same `lconst_0; lcmp; ifle`, so nothing in the code separates them either.

## `cloiure/core/Vec` closes by rule and the two rules that close it cost 14 to 24 byte-identical classes (2026-09-14)

Base master `22664e99`, own module decompile `class=2718 differing=3`. With the
`recur` head rule and the `>`/`pos?` sibling rule landed, `core/Vec` is **three
`LineNumberTable` rows** from byte identity and has no constant, instruction,
pool or `LocalVariableTable` difference left: `valAt` pc 10 wants 315, `invoke`
pc 10 wants 326 -- the same text `(let [i (int k)]` in two methods -- and
`equiv` pc 174 wants 249. Both mechanisms were found, both were built, **the
class closed in a real build**, and every form of both is refused on cost.

**`CloiureBody.letOpen`: a `let` opens at its first binding's init row.**
`Compiler.LetExpr.doEmit` calls `visitLineNumber` nowhere, exactly like
`RecurExpr`, so a `let`'s own opening line is never recorded and the first row
inside it is its first init's. `valAt`'s `(int k)` is at pc 10 with line 315 and
the row before it is pc 1 with 314. The placement the writer needs does not
exist: `hits()` drops the bare key `(int k)` because the `deftype Vec` text
carries **five** occurrences against **four** recorded lines -- the fifth,
`gvec.clj:309`'s `(.nth this (int k))`, is a nested argument whose enclosing
call carries the row and is never offered -- so `skip=1`, `repeated()` compares
the first two occurrences' contexts and refuses, and the key is dropped whole.
Placing the assembled `(let [...] ...)` text at `lineOf(as.getRight())` supplies
it. Four shapes were measured, each a full module decompile and AOT:

| shape | `differing` | gained | lost |
| --- | ---: | ---: | ---: |
| firm, every `let` built by `bind` | **22** | 0 | 19 |
| firm + `kid[2] == 1` below | **26** | 1 (`core/Vec`) | 24 |
| soft, plus `before = top` below | **16** | 1 (`core/Vec`) | 14 |
| soft/firm, single binding only, init's row differs from the row before it | **20** | 0 | 17 |

The last row is the instructive one. Restricting to a single binding was meant
to spare the `let`s that do not need moving, and it **stops `Vec` closing**:
`gvec.clj:267`'s two-binding `(let [new_tail … new_root …] …)` in `pop` needs
the placement too, so the narrow gate loses the class it was narrowed for while
still costing 17. The firm form is the documented floor trap in a new place --
a firm cut at the `let` head raises the `live`/floor pass's floor and **deletes**
the cut for the second binding's init, which is why `pprint$cl_format`'s
`navigator (init-navigator args)` collapses onto one line.

**The nesting loop's `kid[2] == 1`: only lower an outer cut to a kid whose line
is its own row.** `equiv` pc 174 is `(= (seq this) (seq o))`, placed correctly
at **249** and lowered to 248 by the loop in `CloiureWriter.Fn.cuts`, which
takes the lowest line among the cuts nested inside it -- here `(seq this)` and
`(seq o)`, both at 248, both **inherited** lines, because `RT.seq` carries no
row of its own and `lineAt` hands it the clause test's. `firm` is the emitter's
record of "this line is the form's own row", so requiring the kid to be firm is
the principled guard. Measured alone, with the `recur` and `>` rules:
`class=2718 differing=3 -> 8`, **0 gained and 5 lost** --
`core$_cache_protocol_fn`, `core$build_positional_factory`,
`core$cloiure_version`, `core$partition_by$fn__1$fn__1` and
`pprint$translate_param`. Replacing it with `before = top` rather than
`top - 1`, which refuses only lowerings that would make the outer cut a no-op,
fixes `equiv` too and is part of the 14 in the table above.

So the class is reachable, the preimage is a rule rather than a hand edit, and
**the price is 14 byte-identical classes for one**. Re-price only against a
mechanism that supplies a `let`'s opening line without a firm cut, or that tells
an inherited kid line from an own one inside the nesting loop without the
`firm` flag.

## An invocation's row in the gap between its last argument and its invoke -- 1 gained, 2 lost (2026-09-14)

`Compiler` emits `visitLineNumber` after a call's arguments and before its
invoke, so a call's own row sits at an offset that `exactOf` -- which asks for a
row at the exprent's **own** first bytecode -- cannot see.
`cloiure/core/Vec.equiv`'s `(= (seq this) (seq o))` is the case: the row is
`line 249: 174` and the `Util.equiv` invoke is at 176, so the form is not
`EXACT`, the nesting loop treats its 249 as an over-estimate and lowers it.
`CloiureBody.gapRow` accepted a row at any offset in
`(last argument's last byte, own first byte]`.

It is **vacuous where it was needed**: instrumented, the `=`'s two arguments
report `arg=-1..-1` -- `(seq this)` and `(seq o)` are merge temporaries whose
bytecode is not in this exprent's tree at all -- so `last < 0` and the rule
returns false. It is not vacuous elsewhere, and there it costs: with the nesting
guard beside it the AOT reads `class=2718 differing=4`, **1 gained and 2 lost**
(`cloiure/core$_cache_protocol_fn` and `cloiure/pprint$map_params$fn__1`), and
on its own the emitted radius is `cloiure/pprint/cl_format.clj` alone with
`cloiure/gvec.clj` untouched. Cost: two module decompiles and one `cljhalf.sh`.

The fact it was built on is real and was confirmed from the other side:
`core_deftype.clj:596`'s `(str "No implementation of method: " …)` reports
`own0=181` with its last argument at `178..180` and **no row at 181**, so the
gap test refuses it correctly. A rule that is right about the bytecode and blind
at the site that wants it is still worth nothing.

## Refusing every nesting lowering to a line already reached by a non-firm kid -- 1 gained, 1 lost (2026-09-14)

`kid[2] != 1 && kid[1] <= top` fires at **33 of the module's 133 lowerings** and
reads `class=2718 differing=3 -> 3`: `cloiure/core/Vec` closes and
`cloiure/core$_cache_protocol_fn` breaks. The loss is right and the rule is what
is wrong. `core_deftype.clj:596` writes
`(throw (IllegalArgumentException. (str "No implementation of method: " …)))`
with the `str` call's arguments running to 598, so its recorded row **is** an
over-run of two lines and lowering it to 596 is the correction the loop exists
to make -- `NEST from=598 to=596 top=596`. Vec's is `from=249 to=248 top=248`,
one line, where there is nothing to correct. Requiring `outer[1] <= top + 1`
takes the refusals from 33 to **16** and the measurement to 1 gained, 0 lost.
Cost: one module decompile and one `cljhalf.sh`.

## `letOpen` reopened and not needed: 35 dropped keys module-wide, 2 of them a `let`'s first init (2026-09-14)

`doc/DEAD-ENDS.md`, "`cloiure/core/Vec` closes by rule and the two rules that
close it cost 14 to 24 byte-identical classes", priced four shapes of *placing
the assembled `(let [...] ...)` text at its first init's row* and every one lost
between 14 and 24 classes. The instruction to find a different axis was right
and the axis is not a narrowing of that rule at all.

A print at `hits()`'s refusal says the whole module drops **35 keys**, and a
walk back from each dropped occurrence over its binding name says only **two**
of the 35 ever occur as a `let`'s first init -- `(int k)` in `deftype Vec`
(2 such spots) and `(first fd)` (1). So the population the `let` rule was aimed
at is three sites, and for two of them the cause is upstream of the writer
entirely: the fifth `(int k)` is never offered to `record()` because
`CloiureBody.argument` assembles a kept coercion by string concatenation.
Supplying that offer -- `CloiureBody.castRow` -- closes both `let` heads with an
emitted radius of one file and **0 lost**, where the cheapest `let` placement
that closed them cost 14.

## Deleting the forward-declaration stub: the AOT stops 736 lines earlier (2026-09-14)

`CloiureWriter.writeBootstrap` emits `(cloiure.lang.Var/intern *ns* 'long)` at
`cloiure/core.clj:2711` and the same for `assert` at `:4652`, and both are two
instructions in `cloiure/core__init` the reference does not have plus an
`RT.nextID` each. `forwardDeclared` keys on a textual occurrence of
`cloiure.core/long`, and the first one is inside a **syntax quote** --
`` `(cloiure.core/let [n# (cloiure.core/long ~n)] …) `` in `dotimes` -- which is
a quoted symbol and needs no var. That reading says the stub is spurious. It is
not: deleting both stubs stops the AOT at `cloiure/core.clj:2754` with
`No such var: cloiure.core/long`, because 2754 is a *use* of `dotimes` and the
macro's expansion is compiled there. Our `dotimes` at 2714 is the body of the
`dotimes` at `:3315` -- AOT writes `core$dotimes.class` twice and the second
write wins -- so the expansion reaches `long` 736 lines before `:3490` defines
it. **A symbol inside a syntax quote is not a use, and the expansion it is part
of is.** The stub stays; `#_#=(var cloiure.core/long)` makes it free.

## A `:arglists` rewrite in `metaPairs` makes every `defn` in the library carry an explicit attr map (2026-09-14)

The read-time list rule -- write `'#=(cloiure.core/list …)` where the reference's
`:arglists` constant carries no reader position -- was first applied to
`CloiureNs.Def.metaPairs`, which is where both emission paths read the value.
The emitted radius went from `cloiure/core.clj` alone to **all 45 files**, every
one of them gaining an ` :arglists '#=(…)` it had never written.
`CloiureWriter.arglists` reads `metaPairs`; `order()` parses that text and
matches it against the arity heads; and `splitMeta`'s `keep` is
`want != null && order == null`, so a text `order()` cannot parse turns `keep`
on and the map is emitted. **A rendered value a later rule parses is an input,
not output**: the rewrite belongs at the point of emission, which is
`CloiureWriter.bareList` over `splitMeta`'s third element.

## Closing a top-level form early moves the next class's `SourceDebugExtension` (2026-09-14)

A hand preimage for `cloiure/core__init` put `(defmacro dotimes …)` entirely on
`core.clj:2714`, where master's emission closes the `dotimes` block on 2727.
`core__init` came out byte-identical and `cljhalf.sh` read **`differing=18`**.
Nine of the eighteen are `cloiure/core$map` and its nested classes, whose SMAP
is `2727#1,50:2727` and became `2714#1,63:2714`; the other nine are the
`core$aset_*` family and `core$make_array` from the same mistake made on the
eight `def-aset` calls. `Compiler.compile` sets `LINE_BEFORE` from the reader's
line *after* the previous top-level form and every generated class records it,
so **the line a form closes on is evidence about the next form's classes, not
free layout**. The fix is to pad the last closing paren out to the line the
previous emission closed on; `javap -p -c -constants -l` does not show it, only
`javap -v` or `cmp` does.
