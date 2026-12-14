# Open threads

Each of these has been looked at far enough to know where it stops.

- **`java/util/concurrent/ConcurrentSkipListMap` is four methods and five
  causes, and `MergeHelper.splitSharedHead` is one hunk of the 37.** The
  recorded reading -- twelve hunks over five methods, all of it the
  `splitSharedHead` guard, ceiling needing `compute` -- is wrong twice over.
  `compute` and `findPredecessor` are **owed nothing**: splicing the originals
  of `doGet`, `doPut`, `findLast` and `doRemoveLastEntry` alone is `diff=1` and
  `equiv.py` clears it. Six hand patches, none of them a whole original method,
  take the class to **0 code hunks**. The causes and what each is worth with the
  others in place: `doGet` tail-loop declaration order 6 and the inner
  `while ((r = q.right) != null)` pin 1; `doPut` `V v` at the insertion loop's
  top before `int c` 8 and `b = q.node; break;` inside the descend loop 1;
  `findLast` the trailing `if (b != null)` swallowed into the descend loop 7;
  `doRemoveLastEntry` the same swallow 13 and the `else { b = q.node; break; }`
  back-edge pin 1. **The swallow, 20 of the 37, is closed** by the
  `extractNestedExit` guard below, leaving the class at 17: `findLast` 1,
  `doGet` 7 and `doPut` 9. The second cause was **declaration placement**, worth
  14 and blocked by `VarDefinitionHelper.ownsSlot` demanding that every LVT row
  on a slot carry one name -- both slots are reused by another name in a disjoint
  earlier scope. **`doGet`'s 6 are closed** by comparing the two slots when the
  two LVT rows overlap, as a fallback inside `hoistOverSlots` alone; relaxing
  `ownsSlot` itself is `doGet` 7 hunks to 1 against `doPut` 9 to 20 and `equals`
  0 to 8, because it also opens `hoistOverScope`. **The class is at 11**:
  `doPut` 9 and one goto each in `doGet` and `findLast`. **`doPut` needs one
  thing, not two, and it is a measured loss.** `orderScopeDefinitions` already
  orders bare declarations across a scope by original slot, so the whole gap is
  that `findFirstBlock` descends past the level `hoistOverSlots` chose and
  `scopedBranch` puts `V v;` back in the else. Stopping that descent when the
  candidate block **starts after** the higher-slot neighbour's own block takes
  the class from 11 code hunks to **3** with `test/iterate.sh` at 0/0 -- and is
  **0 gained against 3 lost** over a 36-file radius (`ProcessImpl` 0 code hunks
  to 9, `UnicodeSet` 0 to 4, `JarSigner` 0 to 8) and **2 lost** on the semantic
  measure, `ML_DSA` leaving the provably-equivalent set. The damage is one
  shape: the bound lifts a declaration out of a scope the source wrote it in --
  `ProcessImpl`'s loop counter goes `istore 7` to `istore 12`. Four formulations
  and the population (83 sites in 77 methods) are in `NOTES.md` "`doPut`'s
  nine". Relaxing
  `splitSharedHead`'s empty-head guard is still a net loss and now has a
  19-line repro for the `findPredecessor` half of it: an explicit `continue`
  where the source's `else break;` shares the loop's one back-edge goto, wanting
  the un-negated mirror of `IfHelper.pairBreakThen`. Detail in `NOTES.md`
  "`ConcurrentSkipListMap` decomposed".

- **A construct swallows the statement after it**, and the switch is only the
  special case this was first seen in. `DecHelper.isChoiceStatement` keeps a
  destination whose only predecessor besides the head lies inside the choice, so
  the block after a switch becomes its last case group whenever some case breaks
  to it. The render in `RULES.md` puts it back when the group is a flat block of
  exprents with one edge (`SignatureParser.reconstruct`); allowing statement
  bodies as well changes nothing.
  **The loop and the catch halves are closed for their first classes.** It is
  not `DomHelper` -- the loop's tail is fused into the branch by
  `DeadCodeHelper.mergeBasicBlocks`, because `removeGotos` has deleted the
  written `break`'s jump and the tail then has one predecessor, and
  `SequenceHelper.mergeFlatStatements` re-does it at the next
  `condenseSequences`. `crossesBackEdge` and the generalised
  `MergeHelper.extractNestedExit` in `RULES.md` are the fix, and
  `BytecodeDescriptor.parseSig` is IDENTICAL on both corpora. For the catch it
  was `CatchStatement.absorbedTail` all along, blocked by a handler whose tail
  is a right-nested chain of `SequenceStatement`s; `childrenOf` flattens it now
  and `FtpClient.openDataConnection` is 283 normalised diff lines to 9.
  **What is left of the loop half is the tail that does not leave the method.**
  `MergeHelper.exitsLoop` requires every edge out of the extracted group to
  reach `DummyExitStatement` or stay inside it, and
  `ArrayBlockingQueue.removeAt`'s `count--; if (itrs != null) itrs.removedAt(i);`
  falls through to the `notFull.signal()` after the enclosing if/else, while
  `ParseUtil.decode`'s tail continues the *outer* loop. `ConcurrentSkipListMap
  .doRemoveLastEntry`, `KeyFactory` and `KeyPairGenerator` are the same shape.
  All five are marked in the output: where `crossesBackEdge` keeps the two
  blocks apart and the extraction then declines, the render carries a blank line
  at the seam, so `diff` against an older decompile names every site.
  **That prescription is stale and was already done**: `exitsLoop` takes a
  `DoStatement loop` argument and refuses only a destination back inside the
  loop being extracted from. The two `ConcurrentSkipListMap` carriers were a
  different cause again and are closed -- the enclosing-loop guard subtracted
  the extracted group's own offsets before measuring the enclosing loop, so a
  group that is the last statement of the enclosing loop too made that loop read
  as ending where the group starts. Deleting the `andNot` is `findLast` 7 code
  hunks to 1 and `doRemoveLastEntry` 14 to 0, blast radius one file on each
  corpus. **The other three carriers do not move with it** --
  `ArrayBlockingQueue.removeAt`, `ParseUtil.decode`, `KeyFactory` and
  `KeyPairGenerator` were never priced against the real blocker.
  **They are priced now and the loop half is closed.** Instrumenting every
  decline of `extractNestedExit` over the whole `rtg` decompile is 13 sites
  where it fires, 475 where `collectNestedExits` finds no holder at all, and
  **13 declines holding a holder**: 3 `exitpred` (the `StringLatin1`/`StringUTF16`
  `lastIndexOf` family, refused deliberately and with a recorded measurement),
  6 `betweenDo` (`TimSort`/`ComparableTimSort` `mergeHi`/`mergeLo`,
  `ConcurrentLinkedDeque.pollFirst`/`pollLast`) and 4 `hasSuccessor` (the
  `ArrayPrefixHelpers$*CumulateTask.compute` family). **All seven classes
  behind those ten are already IDENTICAL**, so relaxing either guard can only
  cost. `ParseUtil.decode` and `RSAKeyPairGenerator.generateKeyPair` report
  `found=0` -- no holder is ever offered for them, so whatever they need is
  upstream of this rule and is not the swallow.
- **The inner switch's `break` spelled as a `continue` is closed**, by
  `SwitchStatement.leavesThisSwitch` plus `tailDefaultGroup`; `CSV` is IDENTICAL
  on both corpora and `DocCommentParser` is 10 normalised diff lines to 6 on
  `rtg`. `LoadProc` did not move: its pin sits at the **outer** switch's close,
  so the goto immediately after the inner switch's range is not the one to read.
  The paragraph below is the derivation and its first half's measured zero.
- **The inner switch's `break` spelled as a `continue`, and its other half is
  closed.** `com/sun/tools/jdeprscan/CSV`, `com/sun/tools/javac/parser/
  DocCommentParser` and `com/sun/tools/jdeprscan/LoadProc` are
  `AnnotationWriter`'s idiom with the outer switch as a loop body: the source's
  arms `break;` the inner switch and the group `break;`s the outer one, and we
  write `continue;` in every arm. Spelling the arms correctly at render time was
  measured at **2 files and 0 verdicts**, because the pin *also* needs the last
  arm to fall out of the inner switch and we rendered an invented
  `default: break;` after it. That second half is now
  `SwitchStatement.tailDefaultGroup` and it took `StackMapWriter` and
  `CodeStackTrackerImpl` on its own. What is left is the arm spelling, and it is
  coupled the wrong way round the pipeline: `hideDefaultSwitchEdges` would drop
  the invented group -- empty, last, `hasTrailingBreakJump` false -- and only
  `fallsOutOfClosure` refuses it, for taking a break edge where this one is a
  continue; widening that alone is unsound, because falling out of the inner
  switch falls into the next outer group and only the group's own break reaches
  the loop, and that break is written textually one pass later. The route is
  `breakNestedSwitchGroups`' surgery moved before `hideDefaultSwitchEdges`, with
  the model synthesised from the arms (no sibling group breaks here) and
  `countJumpsTo` counting only non-empty arms (it fails by exactly one
  otherwise). `LoadProc` needs one thing more: its pin sits at the **outer**
  switch's close, so the "goto right after the inner switch's range" test cannot
  see it. Derivation and the 47-line repro are in `NOTES.md`.
- **`$SwitchMap` order in `JrtPath$2` and two others.** An empty case group ends
  up after the group that should follow it. Ordering it by the switch
  instruction's target offset for its key puts it back -- javac's `Lower` numbers
  a `$SwitchMap` in source-case order and the values are still plain ints at
  `reorderCases` time -- but then the group before it loses its break, because it
  carries an *explicit* type-1 edge into the empty one and `reorderCases`'
  fall-through guard only looks at implicit edges. It needs a change to the edges
  rather than to their order.
- **Sibling pattern ifs against `else if`** is `siblingPatterns` in `RULES.md`. The
  arrow-case scoping cause recorded here is taken by
  `scopeSlotSharingCases`, which braces the arms instead.
- **`UnixChannelFactory$Flags.toFlags`** is closed, and the note understated
  it: it was a wrong program, every `case READ: flags.read = true; break;`
  falling out of the switch and throwing `UnsupportedOperationException`.
  `LabelHelper.replaceContinueWithBreak` now reads the jump per edge, which is
  cheaper than the "every jump leaving the branch" scan this note proposed.
- **A loop body of the shape `if (a || b) return; for (x : xs) { if (!p)
  return; } if (c || d) return; y;`** comes back as `while` with the update
  inside an else and a `continue`: DecHelper nests the rest of the body as the
  first if's then-branch, `pairExitIf`'s mirror case repairs it only from
  `ClassWriter`, and `matchFor` has by then failed to find the update.
  Removing the inner loop or either `||` structures it correctly; `F.java` in
  the `pairChainedElse` entry of `NOTES.md` reproduces it.
- **`JarFile` is one `static { }` block away.** With the code hunk closed by
  `liftedLead`'s new precedence it is slot-only and `equiv.py` clears it, and
  the whole of what is left is that `java.util.jar.JarFile` has **two** static
  initializer blocks. Each is its own scope, so the second one's `for (int i =
  0; ...)` gets slot 0, reusing the slot `jarVersion` had in the first; we
  merge the two into one block and allocate slot 3. The same is true on rt.
  Splitting `<clinit>` back into several blocks wants the LVT as evidence -- a
  slot reused at the top level of `<clinit>` by a variable whose scope does not
  overlap the earlier one -- and is a feature rather than a rule.
- **`URI$Parser` is two causes and neither is cheap.** `parseAuthority` drops
  the third initializer of `int p = start; int q = p; int qreg = p;` because the
  store is dead, which is the recorded `StackVarsProcessor.simplifyStackVar`
  dead end and is carried by 5 classes none of which it would finish; and
  `scan(int,int,long,long)` duplicates a `break` into both arms of an if, which
  is the `duplicatedJump` dead end above.
- **`String.decodeUTF8_UTF16` is priced out at three edits and the site of the
  first is exact.** The `isMalformed4_3` spelling this entry used to describe is
  gone; the live hunk is `284: goto 0` against our `284: goto 628`, which
  `equiv.py` clears as a chain, so the class costs the differing count and not
  the semantic one. `findGeneralStatement` is called twice for the method and
  each call has a single candidate, so there is no region ordering to make: the
  `else` is dropped in **`IfStatement`'s constructor**, whose `regedges == 2`
  case sets `post = elsestat` as soon as the then-branch has no type-1 successor
  -- both arms here end in a `continue`. Forcing it to keep both arms does not
  change the method at all (`prettifyIf` flattens the else back at
  `FinalPrettifyIfs`) and regresses `String.repeatCopyRest`. So the ceiling is
  the constructor, plus the recorded `prettifyIf` refusal (220 files, 0 gained
  against 3 lost; 48 and 0 against 1 narrowed), plus
  `writesContinueInsideThen`'s third arm (0 against 2). Derivation in `NOTES.md`
  under 2026-08-29.
- **`JavacParser.foldStrings` is the semantic set's other member and it is not a
  region choice.** The source writes `while (true) { if (curr.hasTag(PLUS)) {...}
  else { needsFolding |= foldIfNeeded(curr, ...); break; } }` and we write the
  `while` with the else's statements after the loop, which costs the one
  instruction `90: goto 93` -- a `break` javac emitted and could not compact.
  `findGeneralStatement` **does** offer the loop region that contains the tail
  (`head=4 raw=[26, 4]`), and forcing it to the front is accepted and gives
  byte-identical output, so ordering cannot reach it. `MergeHelper.matchWhile`'s
  first arm is what collapses the loop, and refusing it is not available: the
  method then comes back as a `$AL` marker,
  `IllegalStateException: No successor exists for {If}:28` from
  `IfHelper.mergeIfs`. The fix has to move the tail *into* the loop. The trigger
  -- the exit destination's last instruction followed by a `goto` to the next
  instruction -- is **9 methods in 9 classes** on `rtg` and only `JavacParser` is
  in the differing set, so a rule on it alone is 1 gained against up to 8 lost.
- **An assert whose condition is a ternary.** `ObjectStreamClass` writes
  `assert cl.isRecord() ? localDesc.cons == null : true;`, which javac
  compiles to a conditional jump and a goto where the `!A || B` form we
  emit has one jump. Semantically identical, one class.

- **`FutureTask` is down to one hunk and it is not `finishCompletion`.** That
  method is byte-identical now. What is left is `removeWaiter`, which is
  **correct** and only spelled differently: `matchFor` over a multi-declaration
  init. `for (WaitNode pred = null, q = waiters, s; q != null; q = s)` resolves
  its exit chain at its own pc where our `while (q != null)` merges with the
  enclosing `break` -- `77: goto 80; 80: return` against `77: return`,
  reproduced in a two-method class. Dropping `addContinueOrBreak`'s refusal of
  an INFINITE outer loop gives the source's exact structure and is 1 compile
  error and 1 class worse: `LinkedTransferQueue` gets `break; return false;` and
  five `unreachable statement`s on both corpora, and `Phaser` goes 49 normalised
  lines to 150.
- **An outer case group whose body is a nested switch loses its `break;`** and
  falls through into the next group -- `ObjectInputStream$HandleTable`, with a
  twelve-line repro. `LabelHelper.processEdgesWithNext` would synthesize it,
  but only when `lstEdges.size() > 1`, and the inner switch's returned
  `mapEdges` holds a single edge. Central machinery every statement goes
  through.
- **`TreeSet.addAll`'s pattern needs more than `getThisVars()`.** It is the only
  one of the 7 slots-only classes that `equiv.py` does not clear, so a slot fix
  alone would finish it. Exempting slot 0 version 0 of a non-static method from
  `FieldExprent.hasRawInstance` directly -- reading the `StructMethod` off the
  `VarProcessor` and falling back to `DecompilerContext.CURRENT_VAR_PROCESSOR`
  when `CURRENT_METHOD_WRAPPER` is null, which is the whole of what the note
  below said was missing -- **changes zero files on the whole corpus**. So either
  `hasRawInstance` is not reached with slot 0 here or the refusal is elsewhere;
  instrument `IfPatternMatchProcessor` before writing the plumbing the note
  describes. The original note follows and is unverified: `FieldExprent.hasRawInstance` exempts `this` by looking it up in
  that map, which `VarDefinitionHelper` fills only after every structuring
  pass, so inside `MethodProcessor` every `this.field` of a generic class
  reports its erasure and `IfPatternMatchProcessor` refuses the pattern.
  Filling it at `MethodProcessor` entry touches `AssignmentExprent`,
  `InvocationExprent`, `NewExprent` and three sites in `VarExprent`.
- **A labelled bare block is not recovered**, and its other half is closed.
  `RandomSupport.convertSeedBytesToLongs` writes `search: { for (...) { if
  (result[j] != 0) break search; } ... }` and comes back as a `continue`
  with the tail duplicated. Same family as the `while (true) { label: {...}
  }` shape below. The labelled **try-with-resources** carrier is
  `resourceContinueSplit` plus `coveringHandlers` in `RULES.md` and
  `com/sun/tools/jdeprscan/DeprDB` is IDENTICAL; note what it took, because a
  bare block wants the same thing -- the label has to end up on the construct
  the source labelled and not on a block `lowClosures` invented inside it.

- **`jdk/internal/classfile/impl/ClassPrinterImpl` is IDENTICAL on `rtg` and
  still differs on `rt`.** Four rules took it. Two are recorded above --
  `SwitchStatement.selectorAfterBindings` with `IfStatement.unbracedSwitch`, and
  `SwitchPatternMatchProcessor.recoverTotalPattern` -- and took 104 normalised
  hunks to 12 with `equiv.py` clearing it. The last two closed the 12 on
  2026-08-29: `markSwitchTailBreaks` now steps over the tail switch's **own back
  edge** before reading the pin, so the FLOW arm's exit comes out `break;` of the
  inner switch rather than `break label80;` of the outer, and
  `VarDefinitionHelper.scopeClosesInArm` braces a case arm whose alive range ends
  before the next case entry. Both are in `RULES.md`.
  Two things the earlier briefs had wrong and that cost a round each: **the
  discriminator is the brace, not the arrow form** -- arrow and colon are
  byte-identical with braces either way -- and the recorded "**`toXml` carries no
  hunk at all**", which was true of the *slots* and false of the class: `toXml`
  carried one `goto` of its own and the same two-line change closes it.
  What is left is `rt`, where the class still reads `instruction count` in three
  methods. The `ListNodeImpl` arm's braces are gone with the `break`, but the
  `MapNodeImpl` FLOW arm's are not: the brace evidence is a LocalVariableTable
  alive range and there is none, and the colliding declaration on the other side
  is a **for-each iterator**, which javac gives no row and our tree no arm-level
  declaration, so neither half of `scopeSlotSharingCases` ports. `codeToTree` is
  a third, unexamined cause. `rt` 311 raw probe diff lines to 309.

- **The try-with-resources desugaring cluster is empty, and the index that
  claimed otherwise was wrong.** `grep -B4 addSuppressed | grep '\.close()'` is
  an index of `addSuppressed`, not of the J11 desugaring, and it cannot tell the
  two apart: all ten files it still names write the suppression **by hand**.
  `java/nio/file/Files` has eight real `try (` in the original and eight in the
  decompile. Refusing the declines those files produce would turn correct output
  into wrong output, which is why both attempts to skip the leading
  caught-variable copy were inert -- there was nothing there to resugar. Check
  that an index indexes what you think before mining it; counting `try (` in
  `test/corpus/.roundtrip-cache/origsrc/` against the decompile settles it in
  seconds.
- The unrecovered `instanceof` pattern cluster is closed at four of five.
  `IfPatternMatchProcessor.ownsSlot` was reading the binding's slot evidence
  even when there is no real `else` -- and with no else the slot is freed and
  reused whether the source wrote a pattern or a cast, so the LVT says nothing.
  `Thread`, `SignatureUtil` and `AbstractPoolEntry$Utf8EntryImpl` fell to that;
  `TreeSet` needed the operand typed from the expression the `TransPatterns`
  temporary was folded from, because `this.m` reports its erasure through the
  temporary. `Locale`, `MemberName` and `LambdaFormEditor` still carry sites and
  differ for other reasons. Counting the shape overstates it badly: most of the
  47 sites a grep finds are genuine pre-pattern source -- `DatagramChannelImpl`
  writes the explicit cast four times and `LambdaFormEditor` twice -- so check
  `test/corpus/.roundtrip-cache/origsrc/` before counting a site.
  **The opposite defect -- inventing a pattern the source did not write -- is
  closed, and the note that said its discriminator "is not the relative order of
  the branch and the binding" was wrong about the operand rather than the
  reading.** javac binds a written pattern on the true path, immediately after
  the conditional jump, and carries control over the exiting arm with a `goto`;
  a plain `instanceof` and a cast put the exiting arm first and emit no `goto`.
  `IfPatternMatchProcessor.bindingAdjoinsCondition` reads that off
  `CURRENT_METHOD_SEQUENCE` as "nothing but jumps between the condition and the
  binding store". `sun/misc/Signal` on `rtg`, plus
  `com/sun/tools/jdeps/Graph$Edge` and `java/util/concurrent/ForkJoinTask` on
  `rt`; 0 lost on either, nine-module corpus, 2026-08-28. Note the anchor has to
  be the instruction sequence: the head exprent's bytecode range includes the
  trailing conditional jump for a merged `||` and excludes it for a bare
  `instanceof`, so a numeric gap test rewrites this project's own `SwitchHelper`
  and `SimplifyExprentsHelper` with `var10` temporaries.
- **We invent labelled breaks, in 36 of the differing classes.** Counting
  `break label\d+;` in a corpus decompile against `break <name>;` in
  `test/corpus/.roundtrip-cache/origsrc/` gives 597 sites in 67 files against 156 in
  33, and per file the excess names the carriers: `CodeStackTrackerImpl` 18
  against 0, `ClassPrinterImpl` 16, `Parser` 13, `DualPivotQuicksort` 12. **Most
  are harmless** -- `CharacterData01` has 278 of them and is IDENTICAL, because
  javac collapses a jump chain whose intermediate is not an entry point. They
  bite when the intermediate *is* one, and then the class file keeps
  `goto X; X: goto Y` where we jump straight to Y.
  `jdk/internal/classfile/impl/CodeStackTrackerImpl` is 24 raw diff lines from
  identical and is entirely this -- **and `equiv.py` now clears it**, because the
  chain resolves. That is the measure of the whole cluster: only three differing
  classes differ in a branch target and nothing else (`HashMap$TreeNode` at 1,
  `ObjectInputStream$HandleTable` at 4, `CodeStackTrackerImpl` at 12), all three
  are chains, and all three are cleared. So the invented labelled break is
  **cosmetic wherever it is the only difference**, and the classes that carry it
  alongside real code hunks -- `ClassPrinterImpl`, `Parser`,
  `DualPivotQuicksort` -- are differing for those hunks and not for this. Do not
  brief a round on the 36; brief it on whatever else those classes carry. A **21-line repro**: an outer arrow switch
  whose `case 1 ->` arm is a nested arrow switch **with no default**, plus a
  `case 2 ->` and a `default ->`, and a call after the switch. We render every
  inner arm as `break label14;` and invent a `default: break label14;`; the
  reference has the inner arms break to the inner switch's end and the outer arm
  break after it -- `65: goto 73` against our `65: goto 89`. Adding a `default ->`
  to the inner switch makes the two spellings compile *identically*, which is why
  the shape has to be reproduced without one. `LabelHelper.processEdgesWithNext`
  is **not** where it happens: its `next == null` branch is never reached for
  this method.
  **Two carriers are now located exactly.**
  `com/sun/tools/javap/ClassWriter$SignaturePrinter` is the whole shape in one
  hunk: the source writes `switch (ta) { case Unbounded _ -> ...; case Bounded
  bta -> { switch (bta.wildcardIndicator()) { case NONE -> ...; case EXTENDS ->
  ...; case SUPER -> ... } } }`, we invent a `default: break label14;` on the
  inner enum switch, and deleting that one group by hand takes the class to
  IDENTICAL -- `168: return` against our `168: goto 171`. A 21-line repro
  reproduces it and recompiles byte for byte with the group gone.
  `jdk/internal/classfile/impl/ClassPrinterImpl` is the same shape twice, in
  `toYaml` and `toXml`, and rewriting both in arrow form closes **eight of its
  ten hunks** -- the two `+goto L` *and* every slot hunk in those methods, since
  the colon rendering gives the iterator a different slot. What is left there is
  one method whose reference stores the pattern-switch selector into a slot
  above the arm bindings and ours below, with an `aload 17 ; astore 16` arm --
  a trailing type-pattern case that binds and does nothing -- that we drop.
  **The invented `default:` is closed, and the guard was the destination and not
  the position.** `LabelHelper.fallsOutOfClosure` in `RULES.md` lets
  `hideDefaultSwitchEdges` drop the group when falling out of the switch reaches
  exactly where the group's explicit `break` was going, walking up to the edge's
  closure and skipping a pattern switch's unrendered `MatchException` group on
  the way. `SignaturePrinter` is IDENTICAL and `com/sun/tools/javac/code/Types`
  -- the recorded loss, `case BYTE: switch (...) { ... default: break label62; }`
  one group short of the end -- is untouched, because the walk stops at its first
  step. `ClassPrinterImpl` loses the same invented group twice, in `toYaml` and
  `toXml`, and still differs: what is left is eight slot hunks from the colon
  rendering of two arrow pattern switches, plus the method whose reference stores
  the selector above the arm bindings. The earlier attempt's position test
  (require the group holding the inner switch to be the last of its enclosing
  switch) does not fire, because `hideDefaultSwitchEdges` runs inner-first and
  the enclosing pattern switch still carries its exhaustiveness group, so the
  child reads as index 1 of 3.
- **The deque trio was three causes and one is left.**
  `ArrayDeque.bulkRemove` is closed by `extractNestedExit` in `RULES.md`.
  `ConcurrentLinkedDeque.skipDeletedPredecessors` is closed as a **dead end
  with a number**, below.
  `ArrayBlockingQueue.removeAt` is the one still open, and the recorded
  diagnosis holds: `InlineSingleBlockHelper` pulls the trailing `count--; if
  (itrs != null) itrs.removedAt(i);` into the `if (i == putIndex)` branch, and
  guarding `isInlineable` on bytecode order **does not fire**, because
  `removeGotos` has already merged the block at 96 -- which belongs inside the
  branch -- with the block at 120 across the deleted `107: goto 120`. The
  candidate's offsets are `{96..107, 121..144}` and the loop's are `{76..95,
  110..116}`, so the two *interleave* rather than the candidate simply starting
  late; declining the inline on that interleaving does not help either, because
  it would leave `items[pred] = null; this.putIndex = pred;` outside the branch
  where it belongs. It needs the merged block split at the deleted goto, which
  is a CFG-construction change, and at that point no loop has been identified
  yet -- the only evidence available there is that the goto jumps forward over a
  range that contains a back edge.

- **The scope-end pin is readable in the input, and it closed `EPollPort` and
  `FdLibm`.** `Code.endScopes` calls `curCP()`, which resolves the pending
  jumps at the pc it is at, and `Code.branch(goto_)` steals `pendingJumps`
  before it tests `isAlive()` -- so without a scope end an exit chain is merged
  into the next goto and lands wherever that goto goes, and with one it stops
  at the block's close and a second goto is emitted there. What is left in the
  class file is `goto X ; X: goto Y` with nothing falling into `X`: an
  uncollapsed chain, an **input** fact rather than a statement about the shape
  we are about to emit. The earlier note here said the only evidence was the
  absence of that goto in *our* output and stopped; that was wrong.
  `bodyJumpsToHead` now reads a try tail as well as a trailing if, and
  `hoistOverForInit` reads a `for`'s exit destination against
  `backEdgeOffset(loop) + 1`; both are in `RULES.md`.
  `EPollPort$EventHandlerTask` and `FdLibm$IEEEremainder` both come out
  provably equivalent under `equiv.py`. Note that neither becomes IDENTICAL:
  each carries a *second* difference that is a goto chain resolving to the same
  instruction (`140: goto 45` against `140: goto 298` where `298: goto 45`, and
  `359: goto 299` against `359: goto 396` where `396: goto 299`), which
  `show.py` normalises away. The old notes' claim that the declaration alone
  made them recompile byte for byte was a reading of `show.py` output.
  `test/classify/pins.py` counts the pins on each side: **37 differing classes
  disagree**, 21 of them with the probe inventing a pin and 16 missing one that
  the reference has. The four the two rules reach were `EPollPort`,
  `FdLibm$IEEEremainder`, `BidiBase` and `BidiLine`; the missing-pin direction
  is untouched and is the larger half, though the small carriers sampled
  (`URI$Parser`, `Charset$2`, `SynchronousQueue$Transferer`,
  `TypeAnnotationParser`) each turned out to be a different cause -- a lost
  copy, a lambda-numbering mismatch, a materialised temporary and switch case
  order. `gotonext.py`'s 18 classes are **not** this cluster: it counts gotos
  whose target is the following instruction, and neither `EPollPort` nor
  `FdLibm` appears in it.

- **`ChunkedInputStream` is pure slot numbering, and `equiv.py` cannot clear
  it**: `istore 4` against `istore_1` is an instruction-length difference, so it
  lands in the `instruction count` bucket rather than the slot one. The cause is
  **not** `scopeSlotSharingCases` -- narrowing that rule to top-level
  declarations stops it firing here and the braces stay. They come from the
  name-clash scoping in `VarDefinitionHelper`: `processRaw` declares
  `int pos; int i;` above the `while`, javac gives each two LVT alive-ranges on
  slots 1 and 2, we make two variables per name in two case groups, and rather
  than rename we brace both groups -- which restarts the slots. Merging the two
  same-slot same-name LVT ranges into one declaration above the loop reproduces
  the reference exactly.
- **`ModuleInfo$ConstantPool` is one scoping fix from IDENTICAL**, proven by
  hand-edit. The LVT has three entries on slot 6 all named `index`, one
  alive-range each; we treat them as three variables, `iterateClashingNames`
  braces all three groups to keep the name, and the braces free the slot early --
  `dvalue` lands on 6 where the reference has 7. The merge is blocked in
  `mergeVars`: `keepDeclaredBefore` is called with `limit = -1` for every
  non-head case group and clears `leaked`. Leaking a case group's definitions to
  its **siblings** instead is **26 files and 14 stop compiling** -- an arrow arm
  is a block and does not share scope, and `arrowCases` is not set until
  `LabelHelper.markArrowCases`, long after `setVarDefinitions`, so
  `writesArrowCases()` reads false at merge time and cannot guard it.
- **`StreamTokenizer`'s `var10001`** is `ctype[low++] |= CT_ALPHA`: `isSimple`
  rejects a FIELD array operand and `elementWasDuplicated` wants index offsets a
  stack temp does not have. Relaxing both refusals folds the assignment and is
  0 gained and 0 lost, because `updateAssignments` runs after
  `setVarDefinitions` and nothing inlines the now single-use temp. Re-measured:
  the fold that fires is `updateAssignment`'s, not the early
  `identifySecondaryFunctions` one, which refuses on
  `midlayer.equals(cond.getExprType())` -- the `i2b` narrowing against an `int`
  constant, which only `narrowedInPlace` strips. Adding a `simplifyStackVars`
  after the late `identifySecondaryFunctions` does not inline the temp either.
  So it is three relaxations and a pass move, for a class with a second code
  hunk anyway.
- **`StackCounter`** is the jump-chain cause and nothing else: the
  `default -> throw new AssertionError(...)` arm of a nested arrow switch has
  `athrow; goto` in the reference because that pc is an entry point four arms
  jump to, and we render all four as `continue;` and collapse the chain.
  `equiv.py` cannot clear it because the instruction counts differ.
- **`String.newStringUTF8OrThrow` is closed** and this entry was stale.
  `DomHelper.postInsideLoop` landed on 2026-08-25 and the method is now the
  source byte for byte; the derivation is in `NOTES.md` "The loop-region round".
  What keeps `String` in the differing set is a slot hunk in another method and a
  loop inversion, `598: ifeq 631 ; 601: goto 0` against our
  `598: ifne 0 ; 601: goto 631`. The reading that survives is the general one --
  it was a `DomHelper` region choice and not a `matchWhile` guard -- and the
  instrumentation that settled it (printing every candidate head, post and node
  set as bytecode ranges from `findGeneralStatement`) is worth re-adding for any
  region question.
- **`ObjectStreamClass$FieldReflector` is an unrecovered switch expression**,
  `vals[offsets[i]] = switch (typeCodes[i]) { ... }`, and **not** the recorded
  `liftedLead`-applied-to-a-switch fragment.
- **`StackCounter` is not one `goto` spelling**, and the exact source that
  recompiles byte for byte is known:
  `case 178..181: { TypeKind tk = ...; switch (...) { ... } } break;` -- braces
  round the group, **the break outside them**, and the inner arms falling out of
  the inner switch. A `break;` *inside* the braces compacts the chain, and
  unbraced compacts it too, so **the brace is the pin**. Our tree carries four
  `continue` edges on the *inner arms* and no edge at all on the group, so
  `tailBreak` finds nothing; closing it needs the inner arms made implicit, the
  inner switch's edge bubbled to the group, and that edge rendered as a `break`
  of the outer switch. Our current output is **not** a wrong program -- the
  `continue`s are what stop it falling through -- and rewriting the arms as
  `break;` with the group's break inside the braces **is** one.
- **The `final`-local trade's population is 313 sites, 301 right and 12 wrong**,
  corrected on 2026-08-27 from the recorded 302/11. `sun/nio/cs/EUC_TW$Encoder
  .<clinit>`'s `dbSegSize` is a twelfth wrong site the earlier scoring passed,
  because it matched `final` against the whole source file and `EUC_TW$Decoder`
  declares a `static final int dbSegSize` **field** of the same name where the
  local is `int dbSegSize = Decoder.dbSegSize;`. Score a site against the
  *method*, not the file. **All twelve are refused now**:
  `interiorDeclarationRun` took `Date.parse`'s `millis` and `wst`, and
  `slotIncrementedInPlace` took `ML_DSA.sampleInBall`'s `k`, so the rule is
  313 right and 0 wrong over its own population.
  The claim that "a `final` and a non-final unread constant local are
  byte-identical under `-g`, so there is no discriminator in `rtg` at all" is
  true of the *store* and false of the method: what separates them is the rest
  of the instruction sequence, which is why nine were reachable.
- **`java/math/BigInteger` is closed and the note below was wrong.** Five of its
  six hunks were one uniform slot shift through `add(int[], long)`, from
  `int[] y;` at the top of the original -- declared, never assigned, so it
  reserves slot 3 with **no LVT entry anywhere** -- and this file called the type
  unrecoverable and the fix "inventing a declaration". The type *is*
  unrecoverable and nothing needs it: the slot is all javac allocated and any
  category-1 declaration reproduces it. `VarDefinitionHelper.declareLeadingHole`
  places the phantom when the hole sits immediately above the parameters, which
  `insertHole`'s two-adjacent-bare-declarations test could never reach, and the
  sixth hunk was `declaredByStore` reading `left.getIndex()` where it wanted the
  slot. The class is IDENTICAL on `rtg`.
- **The `final`-local trade is closed, at a ceiling of three classes** --
  corrected from two: `IntegerPolynomial25519`, `EUC_JP$Encoder` **and**
  `MontgomeryIntegerPolynomialP256` all go IDENTICAL when the invented `final`
  is removed by hand. `ML_DSA` and `EUC_TW$Encoder` are **not** in the trade at
  all: a slot shift of one survives removing their `final`, so they carry a
  second cause. An LVT slot-hole discriminator (`declaredAtSlotTop`) is **2
  gained against 4 lost** over 7 files -- the hole is not evidence of finality,
  it only detects that a bare declaration precedes the point. The
  measurement is an oracle: disabling `markFoldedConstants` outright gives, for
  every file the rule is *wrong* on, exactly the output a perfect refusal would
  produce. **Re-measured on the seven-module corpus on 2026-08-27: the radius is
  71 files, 29 differing with the rule and 89 without, so the rule is worth 60
  classes and the ceiling for a perfect discriminator is 4** --
  `com/sun/tools/javac/comp/Attr`, `java/util/Date`, `sun/nio/cs/EUC_JP$Encoder`
  and `sun/security/util/math/intpoly/IntegerPolynomial25519` are IDENTICAL
  without the rule and differing with it; 64 classes are the other way round and
  25 differ either way. `MontgomeryIntegerPolynomialP256` has left the wrong
  list. `com/sun/tools/javac/comp/Check` **is** a carrier, corrected on
  2026-08-27: the source writes `boolean unconditionalFound = false;` and we
  write it `final`, shifting every later slot in
  `checkSwitchCaseLabelDominated`, and hand-deleting the word takes the class
  from 11 code hunks to 0 under `test/bulk.sh` -- what is left is one `tableswitch`
  `default: 155` against `default: 105` with `105: goto 155`, a chain
  `equiv.py` clears. The earlier note here read the strict list and said it
  differs either way; on the measure the goal names the ceiling is **5**, not
  4.
  The older java.base-only figures were 61 files, 12 against 69, worth 57 and a
  ceiling of 2. The field-copy idea reaches
  neither: its only carrier in the whole radius is `EUC_TW$Encoder`, and the
  identical evidence sits on five genuinely-`final` locals -- `FdLibm.Pow` writes
  `final double P1` through `P5` while the nestmate `FdLibm.Exp` declares
  `private static final double P1` with the same value, same name, same value,
  opposite verdicts. `inputSize` and `k` are not field copies at all.
  The `-g` blindness is now verified rather than assumed: `int x = 0;` and
  `final int x = 0;` compiled `-g` give the same nine instructions and the same
  LVT row, because `Gen.visitVarDef` writes slot and store
  `if (v.getConstValue() == null || varDebugInfo)`.
  **The trade is closed and no site is left.** `Date.parse`'s `millis`
  and `wst` fell to `interiorDeclarationRun` in `RULES.md`, which refuses a
  candidate with a non-candidate declaration on **both** sides of it inside one
  `(const push, local store)` run: constants are declared together, so a constant
  block occupies one end of a run, and over the 313-site population that is 2
  right and 0 wrong. It is the run-length observation as a shape rather than a
  number -- `Date`'s run is 12 and the largest correct-to-keep is `FdLibm$Pow`'s
  7, so a threshold of 8 also scores 2 and 0 and was rightly rejected as fitted
  to one class. Two earlier arms stay rejected: the declaration-run arm with the
  default-value conjunct dropped is **7 right against 25 wrong**, and
  reassignment *within the neighbour's own LVT range* is **7 against 23**, since
  `FdLibm`'s slots really are reassigned in range. `ML_DSA.sampleInBall`'s
  `int k = 8;` stands alone between a call and a `for` init, so it has no
  declaration run at all and `bipush 8` appears three more times in the method.
  It fell to **`slotIncrementedInPlace`**: an `iinc` on the candidate's **own**
  slot, which is the signal `zeroedWorkingLocal`'s last arm already trusts for
  the candidate's *neighbours*, and which is true here because the method's
  earlier `for (int i = 0; i < 8; i++)` had slot 7. One carrier in 313 sites and
  no counterexample -- thin, and taken because it generalises an existing test
  rather than adding a number. Five other candidates were scored against the
  rebuilt oracle and all cost more than they bought: an empty declaration run is
  1 against 62, with a non-default push 1 against 54, with the value pushed
  elsewhere 1 against 59, with the scope ending before the method **0** against
  21, and with the slot stored elsewhere -- the bytecode form of the recorded
  **"the slot has an earlier LVT row under another name", 1 right against 15
  wrong** -- 1 against 5, losing `JRTIndex.bundleName`,
  `Main.showClass:algorithm`, `MethodHandleImpl.varargsArray:MAX_ARRAY_SLOTS`
  and `FdLibm$Pow`'s `INV_LN2` and `OVT`. Conjoining the LVT form with an empty
  run was **1 against 1**, the loss being `FdLibm$Pow`'s `final double OVT`.
  **The population harness is worth rebuilding rather than re-deriving.** A
  `System.getenv("ALLIIN_FINALSITES")` print at the `setVarFinal` call, naming class,
  method+descriptor, slot, LVT name and value, plus a `javap -p -c -l -s` of the
  80 classes it names, makes every candidate discriminator a ten-second Python
  scoring run instead of a decompile and a `test/bulk.sh`. Six were scored that way
  in one session and the offline model reproduced the recorded 7/25 and 8/24
  numbers exactly, which is what says the model is right before trusting a new
  one. Rebuilt again on 2026-08-27 and exact on all 313 sites; four traps, three
  recorded and one new -- `javap -c` alone prints no `descriptor:` line, so the
  method key needs `-s`, and the member-header regex has to take the identifier
  before the **first** `(` or it loses `Class<?> loadModuleInfoClass(InputStream)`.
  Nine sites need their ground truth resolved by hand, all of them a second
  declarator, a bare declaration assigned later, or a name colliding with a
  nestmate's field.
- **A declaration with no initializer reserves its slot at the declaration**,
  not at its first store -- `Gen.visitVarDef` calls `code.newLocal(v)` in its
  `else` branch too. That is the second cause under `EUC_TW$Encoder` and
  `ML_DSA`: `encodeArrayLoop` writes `int inSize; int outSize;` before the `try`
  so the finally's saved return value gets slot 11 where we give it 10, and
  `ML_DSA.generateA` writes `int tmp;` before an `if`. The LVT says it plainly --
  `tmp` slot 19 starting at 398 with `l` slot 20 starting at 304, a lower slot
  starting later and uncovered throughout `l`'s lifetime. `findUnusedSlots` and
  `declareHole` already handle the **whole-method** hole; the missing case is the
  **partial** one. It gains nothing alone -- `EUC_TW$Encoder` also needs the
  field-copy discriminator that does not exist, and `ML_DSA` is cleared by
  `equiv.py` since `slotIncrementedInPlace` landed -- and `IdentityHashMap` and
  `StackMapGenerator`, which carry the same shift and nothing else, are already
  cleared by `equiv.py`.
- **The switch-swallow thread now has a six-line repro and its discriminator.**
  `switch (k) { case 1: h(); break; default: return; } h();` comes back as
  `case 1: h(); h(); break;` with the trailing call swallowed -- and **adding a
  second non-default case makes it IDENTICAL**. With two groups the tail block
  has two predecessors and `DecHelper.isChoiceStatement` takes it as the post;
  with one it has a single predecessor, and `ControlFlowGraph` has already fused
  the blocks across the goto **before `DomHelper` ever runs**, so at `Initial`
  the group is already a basic block. Generalising `jumpsPastCases` past a
  non-empty default, and relaxing `isChoiceStatement`'s `set.size() <= 1`, are
  both **0 effect** for that reason. It is the same wall as the recorded negative
  about refusing the basic-block fuse, now isolated to six lines.
- **Three defects the 203-shape battery found and did not close.**
  (a) `while (true) { label: { ... n--; continue; } n += 2; ... }` **loses the
  `continue`** -- `17: goto 0` in the reference against `17: iinc 0, 2` in ours,
  so `n` moves +1 where the source moves -1. The tree is right by
  `SimplifyStackVars_PPMM_1`; the render is wrong.
  (b) `try { switch (n) { case 0: return; } } finally {...}` **loses the whole
  method body** -- `DomHelper.parseGraph` throws `parsing failure!`, in 6 of 10
  variants. Not a regression. `CatchAllStatement.isHead`'s `LastBasicType.GENERAL`
  guard is part of it, and relaxing it to refuse only `IF` just moves the failure
  to `computing post reverse post order failed!`.
  (c) `try { return 1; } catch ... finally { return 3; }` loses the catch-all and
  we emit `finally { ; }` -- degenerate, and the second expected bare `;` if it
  ever reaches the corpus.
- **The `rt` side's 63-class interface-typing cluster is closed**, re-measured
  2026-08-27: `opcodes.py` there put `invokevirtual` more in 213 classes and
  `invokeinterface` fewer in 212 when it was recorded, and now puts
  `invokevirtual` more in **1** and `invokeinterface` in **none**, with
  `only.py` giving that signature a single carrier. Nothing has replaced it at
  that size. `test/bulk.sh` over the whole `rt` decompile is a valid rt-side
  roundtrip -- copy its `h.txt` to `bytediff.h` and the verdict to
  `differing.u`, `ln -s probe probeflat`, and every `test/classify/` tool works --
  and the current ranking is in `NOTES.md` under "The rt front, ranked". Note
  that **`test/classify/lib.sides` memoises on the class name and ignores the work
  directory**, so a script that reads two work directories in one process gets
  the first one's javap for every class they share; that read `rtg` as 28
  semantically differing where the truth was 3. Run one work directory per
  process.
- **The merged unread local is closed** and is `slotNeverLoaded` in `RULES.md`:
  a store to a slot nothing in the method ever loads is a written declaration,
  because every temporary javac generates is read. 4 classes gained and 0 lost,
  `rt` 431 differing to 427 and 212 semantically differing to 208, the
  `var10000` index 17 files to 10, and `rtg` untouched. What is left of that
  index on `rt` is a **different** shape -- `java/io/PushbackReader`,
  `java/nio/channels/Selector` and `java/security/KeyFactory` materialise a
  value returned across a `try` or `synchronized` boundary -- and must not be
  counted with it.

- **The `rt` declared-type family is measured, and the class file does not carry
the answer.** With no LocalVariableTable a local is typed from its initializer,
so `Set s = new HashSet<>()` comes back as `HashSet s`. Using the **`rtg`
decompile as the oracle** -- a four-line print at the point `VarExprent.toJava`
renders a declaration, dumping `class | method+descriptor | original slot |
type`, run on both jars and joined -- **1325 of 56601 comparable declarations
differ**: 420 `OBJECT`->`OBJECT`, 407 `OBJECT`->`GENVAR` (the generic type only
`LocalVariableTypeTable` carries and `rt` cannot have), 358 int-width, the rest
small. Of the 420, **332 in 188 classes are `rt` narrower than the source**; 27
are a slot holding two different variables, which is a placement question and
not a type one, and 7 are the other direction.

**It is mostly unrecoverable, and one compile settles it.**
`Set<String> s = new HashSet<>()` and `HashSet<String> s = new HashSet<>()`
compiled `-g:none` are **byte-identical** when the variable is passed as an
argument, returned, or stored to a field, and differ only when a method is
called **on** it -- `invokeinterface Set.add` against `invokevirtual
HashSet.add`. So the declaration is in the class file only through the
**receiver**, which is what `raiseDeclaredTypes` already reads. Scoring the
alternatives over all 56601 declarations: raising to the descriptor position is
**238 gained against 2699 lost**, 233/1170 excluding `Object`, 179/2609 for
argument positions alone, 165/848 restricted to a direct supertype, 86/509 to a
direct superinterface, 218/2613 requiring the constraint to be unique. Every one
is five to eleven times more losses than gains, for the reason the compile
gives: those positions accept the subtype without a cast. **Only 30 of the 420
have receiver evidence at all** and 28 of the 30 are the slot-reuse artefact, so
the ceiling for the whole family is one site. The non-compiling form -- a
derived type so narrow that a use is illegal -- has **zero corpus carriers**,
the `rt` error column being 0; it exists only in batteries 5 and 6.

**The int-width half is priced too, and 99% of it is invisible.** `boolean`,
`byte`, `char`, `short` and `int` share an int-width slot and an `istore`, so the
LVT normally separates them. Of the **385 int-family declarations that differ**
between `rt` and `rtg`: **233 reach no int-family descriptor position at all**,
**147 reach only an `int` position**, and **5 reach a narrow one** -- `B`, `C`,
`S` or `Z` -- which is the only decidable bucket and the one the recorded
no-`i2b` rule already reads.

**An `int` position is not evidence and the compile says so.**
`byte b = 3; s(b)` and `int b = 3; s(b)` are byte-identical, as are the `char`
and `short` pairs, because a narrow local widens to `int` with no instruction.
The pairs that differ are the ones where a narrowing conversion is *required*:
`byte b = (byte)(n+1)` against `int b = n+1` (an `i2b` before the store),
a narrow local at a `B` parameter against an int one (`i2b` at the call), and a
store into a `byte[]`. A local's width is therefore observable only where the
value is computed or the use demands a narrow type -- or where it is
**captured**, since `LambdaToMethod` passes each captured local to the
invokedynamic under its own static type.

**And the correlation is a trap worth recording.** Widening a `byte`/`short`
local to `int` when its only descriptor position is `int` scores **94 right
against 10 wrong** on the oracle, excluding parameter slots -- the best-looking
candidate of the session. Built and measured, it changes **77 `rt` files and
moves the verdict by exactly zero**, 32 differing before and after over the same
classes, and `rtg` is byte-identical. It is a spelling guess resting on a
correlation, not on evidence, and it was not committed. Without the parameter
guard it also **loses a class**: `CertificateRequest$ClientCertificateType
.nameOf(byte id)` writes `(int) id` in a concatenation and the widened parameter
dropped the cast, changing the string-concat bootstrap. A parameter's type is in
the method descriptor and must never be inferred.

**The `rt` side has one real cluster and it is 63 classes.** `test/bulk.sh` over
  the whole `rt` decompile is a valid rt-side roundtrip -- copy its `h.txt` to
  `bytediff.h` and the verdict to `differing.u` and every `test/classify/` tool works.
  `opcodes.py` there puts **`invokevirtual` more in 213 classes and
  `invokeinterface` fewer in 212**, nothing else above 81, and `only.py` says
  **63 classes carry it and no other code hunk**. The shape is
  `List<String> r = new ArrayList<>(); r.add(x);` -- with no LVT we type the
  local from its assignment, where the bytecode names the interface, so the
  evidence is exact and free. `populateTypeBounds` already collects the
  invocation owner into the *upper* bounds, but the declared type is the **lower**
  bound `VarVersionsProcessor.setNewVarIndices` reads; raising it is sound only
  if every other use accepts the interface, and that guard is the whole of the
  work.
- **`ParserVerifier`** writes `!switch (TypeKind.from(type)) { ... case VOID ->
  false; }`, the switch expression is not recovered, and the statement switch
  left behind has a `case VOID: break;` whose median offset lands before
  `REFERENCE`, so `reorderCases` moves it.
- **Two `var10000` files are left on `rtg`**, measured 2026-08-28 --
  `JavacParser` and `HostnameChecker`. The paragraph below said five and is kept
  for the diagnosis of the one it names; `ArgumentAttr`, `LazyDocCommentTable`
  and `JavacTrees` have closed. Down from 24 on `java.base` when the index
  was first used. `java.base` is down to one: `HostnameChecker` writes
  `new SNIHostName(expectedName);` for its side effect and we invent a variable
  for the discarded value, and it is not in the differing set. The other four
  are `jdk.compiler` and unexamined -- `JavacParser`, `ArgumentAttr`,
  `LazyDocCommentTable`, `JavacTrees`.
- **A condition that reads a field twice**, 18 classes when it was measured --
  `Spliterators$ArraySpliterator`'s `if ((a = array).length >= (hi = fence) &&
  ...)` folds its first assignment and materialises a temporary for it while the
  rest stay statements. Most of it should have gone with `foldLeadingStack`;
  re-rank before treating it as open.
- **The trailing-`continue` false positive** is known and kept: javac collapses a
  jump chain, so a real if/else sometimes compiles to `goto head` as well and
  `WeakHashMap.EntrySpliterator.tryAdvance` gets a `continue` the source did not
  have. It reads differently and compiles identically, which is why no sweep
  moves.
- **A ternary with a constant arm read as an `||`.** The `&&` half is closed:
  `a ? b : false` and `a && b` separate in the false arm of an enclosing
  ternary, which is what `AssertProcessor.restoreElseTernaries` reads, and
  `Wrapper$Format` reproduces. The `||` half outside an assert is still open --
  `assert c ? x : true` is handled by `asTernary`, but the decompiler folds
  `c ? x : true` into `!c || x` everywhere else and loses the spelling. A
  four-method repro separates them byte for byte.

- **`-ldc_w ; +ldc` was 8 classes on the `java.base`-only set and is about 3
  now**, re-measured 2026-08-28: `opcodes.py` on `rtg` puts `ldc` more in 2
  classes and fewer in 1, and `only.py` gives each of the two width signatures a
  single sole carrier -- which is also why `only.py` on `rtg` names nothing that
  is a code fix. It is a constant-pool effect
  and half of it is now understood: a constant the source named and javac
  folded still interns its owner as a Class entry, which `nameFoldedConstants`
  in `RULES.md` puts back. What is left is pool *order* rather than size --
  `ZipOutputStream` has `ZipEntry`, `ZipConstants64` and `ZipUtils` at #1, #3
  and #5 because javac interns a class when it resolves the name, before `Gen`
  runs, where ours arrive wherever the code first mentions them. Compare the
  pools with `javap -v` over `test/corpus/.roundtrip-cache/refflat/<class>` and a
  `KEEP=1 ./test/probe.sh` work directory; the difference is not visible in
  `javap -c`.

- **(CLOSED) Self-hosting.** Reached: `total=2041 differing_class=0
  differing_java=0`. All three defects the javac import exposed are fixed and
  are written up in `RULES.md` -- the owner list walked in pool order, the
  for-update bound in `scopeCoversUpdate`, and a generated variable name
  colliding with its own previous self through the `LocalVariableTable`. The
  two dead ends that cost the most are kept in `NOTES.md`: `scopeEndsAtUpdate`
  looks like the for-update rule and is not, and *inverting* `scopeCoversUpdate`
  instead of tightening it blew the radius from 41 classes to 211 and was wrong
  against javac's own source.

- **(FIXED, kept for the method) The constant-naming 2-cycle in `alliin.recompiler`.** Importing javac put
  five of its sources into a stable oscillation -- `jvm/Gen`, `jvm/ClassReader`,
  `comp/Attr`, `comp/Check`, `comp/LambdaToMethod`, 53 class files behind them,
  rounds 1 and 3 byte-identical across the whole tree and 2 and 4 likewise.
  `Gen.zero(int)` is the readable case. javac writes `case INTcode: case
  BYTEcode: case SHORTcode: case CHARcode: return iconst_0; ... case FLOATcode:
  return fconst_0;`; we write `case 0: case 5: case 6: case 7: return 3;` and
  then name 2 and 4 `CRTFlags.CRT_BLOCK` and `Flags.PROTECTED`, constants of
  unrelated classes that share the number. Under-firing on the type codes and
  over-firing on two values of the same switch, so it is one decision made
  wrongly in both directions rather than two bugs.
  The cycle is the naming flipping with the input's `LineNumberTable`: one
  state emits three static imports where the other emits two, every later line
  shifts by one, the next round reads the shifted table and flips back. The 53
  class files are only that shift -- `javap -p -c -constants` on `Gen.class` is
  identical between the two states.
  **No older measure can see it.** `roundtrip.sh` compares `javap` output and a
  case label's name is not in the bytecode, so it reports 100% inverted with the
  source wrong; the sweeps ask only whether the output compiles, and `case
  CRT_BLOCK:` compiles. Start at `SecondaryFunctionsHelper.nameFlagBits`,
  `nameWindowConstant` and `nameFieldConstant`, and score right and wrong
  separately against `origsrc/`, per site.

- **Three things the optional whole-`src.zip` corpus found in its first run.**
  `./test/mkcorpus.sh --full` and `./test/sweep.sh rtg.full`; see
  `doc/CORPUS.md`. None of the three is visible to the primary corpus, which is
  the argument for having built it.
  (a) `ERROR: Statement cannot be decomposed although reducible!`, twice. The
  primary corpus never produces it. It comes out of the CFG-to-statement
  structuring and the class is still emitted, so it is a silent partial failure
  rather than a crash -- find which class raises it before anything else.
  (b) A `$AL:` give-up in `sun/awt/X11/XNETProtocol`, a method the decompiler
  abandons entirely. The primary corpus expects **zero** give-ups and
  `measure.sh` prints that count as a standing invariant, so this is exactly the
  class of defect the expansion was for.
  (c) **`jdk.hotspot.agent` is pathological.** 1486 classes still decompiling
  after twenty minutes, against 26 seconds for `java.desktop`'s 5419 -- 3.6
  times the classes in a fraction of the time. Something in that module is
  quadratic or worse. Bisect the module by package to find it; it is the single
  thing standing between the full corpus and being routinely runnable.

- **The decompile is two phases with a barrier, and merging them is not free.**
  `ContextUnit.save()` runs `processClass` over every class, waits, then runs
  `getClassContent` over every class, then writes. That barrier is why a corpus
  larger than about ten thousand classes will not fit one run: every statement
  tree in the corpus is alive at once. It is **not** buffered text --
  `getClassContent` already calls `destroyWrappers` in its `finally`, so a tree
  is freed the moment its class is rendered.
  Merging the two loops, so each class is processed and rendered by the same
  task and its tree freed immediately, was **built and reverted**. It reaches
  2040 0 0 on the two modules here, and then breaks the primary corpus: **1
  error on `rt`, 7 across 4 files on `rtg`** -- `comp/ArgumentAttr`,
  `comp/DeferredAttr`, `comp/Resolve`, `java/lang/invoke/BoundMethodHandle`.
  The reason is visible in `java.awt.Container.AccessibleAWTContainer`, which
  the merge started emitting a constructor for. Its superclass
  `AccessibleAWTComponent` lives in `java.awt.Component`, a **different root**,
  so what a class renders can depend on another root having been processed.
  The mechanism, traced: the constructor is hidden only when its rendered body
  comes out **empty**, and `AccessibleAWTContainer`'s body is the implicit
  `super(Container.this)`. Eliding that outer-instance argument needs the
  decompiler to know `AccessibleAWTComponent` is an inner class taking an outer
  instance, which is established by `NestedClassProcessor` while processing
  `java.awt.Component` -- a different root. Merged, `Container` can render
  before that has happened, so the argument survives, the body is not empty, and
  the constructor is printed.
  **Two things rule out the cheap fixes.** The shared analysis cannot be hoisted
  into a pre-pass: `ClassesProcessor.processClass` runs `initWrappers` -- the
  expensive part, which decompiles every method -- and only *then*
  `NestedClassProcessor`, so what other roots read is produced after the work
  whose memory we are trying to bound. And ordering the submissions is not
  enough either, because they go to a `ForkJoinPool`: a subclass can render
  before its superclass's root is processed whatever order they were submitted
  in. A real pipeline therefore needs the dependency **explicit** -- a class
  waits on the roots it reads -- rather than implied by a global barrier. Worth
  doing: it is the only thing standing between this and a corpus of any size in
  one run.
  Measuring it needs care. **Peak RSS tracks `-Xmx` rather than the
  requirement** -- the same `java.desktop` decompile reports 12.4 GB at
  `-Xmx24g` and 25.6 GB at `-Xmx48g`.

- **The complement corpus's first clean run: 473 errors across 104 files.** The
  primary corpus is at zero, so every one of these is a construct this project
  has never had to handle. `./test/sweep.sh rtg.full`; 59 modules, 17727
  classes, 8721 sources decompiled after two modules hit the deadline and 12
  CLDR classes ran out of heap. Ranked by what looks cheapest to attack:
  **94 `not an enclosing class: HttpNExchangeImpl`** -- one class producing a
  fifth of all errors, so almost certainly a single bug in the qualified
  `Outer.this` form for a nested class. Start here; it is the best
  errors-per-fix ratio on the board.
  **26 `= expected`** -- a *syntax* error, meaning the decompiler emitted text
  that is not Java at all. Rare and severe: everything else at least parses.
  Worth looking at before the larger diffuse categories.
  **117 `cannot find symbol`** and **52 `unreachable statement`**, both diffuse,
  and **15 `reference to firePropertyChange is ambiguous`**, which is the
  overload-resolution family `InvocationExprent` already fights.
  Separately, **15 `$AL: Couldn't be decompiled`** give-ups and **3 `Could not
  resugar all assert statements!`**, against zero on the primary, plus 3
  `Statement cannot be decomposed although reducible!`.

- **`extends Outer<T>.Inner` where the source wrote `extends Inner`: 94 of the
  complement corpus's 474 errors, from one token.**
  `jdk/internal/net/http/Http3ExchangeImpl.java` is the whole cluster.
  javac's source:
  `private final class PushHeadersConsumer extends HeadersConsumer {`
  ours:
  `private final class PushHeadersConsumer extends Http3ExchangeImpl<T>.HeadersConsumer {`
  Both are members of `Http3ExchangeImpl`, so the nesting is right; it is the
  qualification that is wrong. Qualifying a **sibling** inner class in the
  `extends` clause makes javac stop treating `Http3ExchangeImpl` as an enclosing
  class of the subclass, and every `Http3ExchangeImpl.this.field` inside it then
  fails with `not an enclosing class` -- **93 of them in that one file**.
  The same over-qualification appears one class up:
  `HeadersConsumer extends Http3Stream<T>.StreamHeadersConsumer` where the
  source has `extends StreamHeadersConsumer`, inherited from the superclass.
  The likely cause is that the `Signature` attribute genuinely encodes an inner
  superclass with its enclosing type, so the renderer is being faithful to the
  signature where Java source wants the simple name. The rule wanted is: when
  the superclass's simple name resolves in scope -- a sibling member of the same
  enclosing class, or one inherited from a supertype -- write the simple name.
  Verify against the primary corpus before believing it; the `extends` clause is
  rendered for every class there too.

## After the five-agent round (2026-09-01)

**The decompiler bails out of literal-hoisting under memory pressure, and the
output is not deterministic.** `sun/text/resources/cldr/ext/FormatData_th`
decompiles to 33 KB or to 195 KB from the same class file and the same build,
depending on how much heap is free. This is the only known place where the
decompiler's output depends on something other than its input, and it makes
those packages unmeasurable: a radius over them is noise, and a fix aimed at
them cannot be scored. Finding the bailout and making it either unconditional
or a loud failure is worth more than any single error count, because it is a
correctness property rather than a quality one. `e07`'s 739
`sun/util/resources/**` classes OOM at 8g on both sides of every comparison,
which is where to start.

**Three `DomHelper.parseGraph` failures, each with a minimal repro in
`test/repros/`.** `processStatement` exhausts its five reducibility rounds on a
graph that is reducible, and `IrreducibleCFGDeobfuscator.splitIrreducibleNode`
only fires when the graph is *not* reducible, so there is no fallback and
`parseGraph` throws. The three triggers are a `while` loop in a switch arm that
falls through to the next arm (`SSLStreams.doHandshake`), a returning switch arm
inside `try`/`finally` (`XNETProtocol.requestState`), and a pattern switch inside
a `try` inside a `while` with a `return` earlier in the same `try`
(`QuicEndpoint.readLoop`). Each repro ships its own controls -- the same shape
with an `if` instead of the switch, or without the return -- and each control
decompiles. The stuck region for `SSLStreams` is a switch head with three case
successors where one arm is a two-block loop whose exit block is also reachable
from the head: `DoStatement.isHead` requires `LastBasicType.GENERAL` and the head
ends in a conditional, so the loop is never formed, and `findGeneralStatement`
never isolates the pair. A fix wants either tail duplication for
reducible-but-undecomposable regions or a loop rule that can take a conditional
head out of a switch arm. Do not attempt either without the repros as the test.

**Two `$assertionsDisabled` give-ups, and they are two different structural
gaps.** In `java.net.http`'s `QuicEndpoint.writeLoop0` the if arrives with
`iftype=0` and `getIfstat() == null`, the if-branch a `TYPE_CONTINUE` edge and
the `throw` the fall-through sibling; `followingThrow` is the right handler and
refuses on its first line. A `TYPE_BREAK` if-edge is already special-cased two
frames up and continue is not, but relaxing it is not one line: the rebuild path
then adds a null `getIfstat()` under `throwAfterIf`, and the continue edge has to
be re-hung on the new sequence. In `jdk.sctp`'s `AssociationChange.association`
the source is `assert event == CANT_START ? true : association != null;`, which
reaches the render as an if with an empty then-branch and the throw nested one
level inside the else; `isAssertionError` wants a statement holding exactly one
exprent, so it returns null twice and `followingThrow` finds the return instead.
`asTernary` and `restoreAndTernaries` exist and never run, the bail happening
before `getAssertionExprent` is called. That one needs the if-shape flattened
upstream, not a patch in `AssertProcessor`. Declaring the synthetic field as a
floor compiles and is the wrong output -- the source has no such declaration.
A 20-line repro of the `QuicEndpoint` case is the way in.

**An implicitly typed lambda parameter the source had to spell out.**
`jdk.jpackage`'s `LinuxPackagingPipeline` writes `(LinuxLauncher launcher) -> ...`
with an explicit parameter type to pin `U` in `normalizeLauncherProperty(...,
Predicate<U>, Function<U, Optional<T>>, BiFunction<U, T, U>)`. The decompiler
emits implicit parameters and `U` falls back to the bound `Launcher`, 3 errors.
This is its own cluster -- "the lambda parameter type that inference needs" --
and it is not the split-slot cluster it was first filed under.

**`XSAttributeChecker`'s 99 errors do not exist, and the way they were counted
is the thing to remember.** They were reported from a `javac
--module-source-path -m java.xml` run of that module *alone*. Compiling one
module without the rest of the corpus as context produces a large tail of
`package X does not exist` and everything that follows from it, so a per-module
count is inflated and its *absolute* value means nothing -- java.xml reads 137
that way and 79 in the sweep, which compiles every module against
`corpus/context.full`. In the sweep baseline and in a context-complete compile
alike, `XSAttributeChecker` has **0**. Deltas measured module-alone are still
usable, because the artifact tail is constant across a change; totals are not.
`jdk.internal.le`'s `StringsCompleter` constructor ambiguity and a raw-type
`List` cast are what is really left in that module.

**Two chunks of the complement cannot be measured at all**, because the baseline
fails on both sides: `jdk.hotspot.agent`'s 565 `sun/jvm/hotspot` classes time out
at 900 s, and 739 `sun/util/resources/**` classes OOM at 8g. 1304 of 17727
classes, in families the decompiler struggles with independently of any change.

**Two more places where a concurrent write decides the output, neither
reproduced.** They are the same shape as the `OutOfMemoryError`-as-source defect
fixed on 2026-09-01 and would present the same way: a handful of files differing
between two runs with nothing in the log. `main/rels/LambdaProcessor.java:69`
writes `clProcessor.getMapRootClasses().put(...)` during phase 1 while other
classes are being processed on other threads, and `ClassWriter`,
`SimplifyExprentsHelper`, `NestedMemberAccess` and `InitializerProcessor` all
read that map by name -- so whether another root's lambda node is visible is
scheduling-dependent. `ClassesProcessor.writeClass` calls `destroyWrappers(root)`
in its `finally`, in phase 2, in pool order, while other classes are still
rendering, so a cross-root `getWrapper()` can see a wrapper or a null depending
on timing. The instrument for both is the one that caught the first: run the 16
largest classes of a package twice at a heap that is tight but sufficient, and
diff the outputs.

**`java.base` is absent from the complement's *decompile* context, and that
makes a class of rule unmeasurable there.** `rtg.full.jar` is the complement by
construction -- it excludes the primary's nine modules so nothing is decompiled
twice -- and `sweep.sh` passes `-e="$WORK/flat"`, which is that jar and nothing
else. `corpus/context.full` supplies the primary's nine as *sources to compile
against*, which is a different thing: during decompilation `java/util/Map.class`
is simply not readable, so `Map`, `List` and `Set` have no generic signature and
`map.entrySet()` comes back as a raw `Set`.

Three consequences, all measured. A rule keyed on "this type came back raw"
misfires: a first cut of the for-each cast rule produced 4 wrong casts out of 5
firings for exactly this reason, and gating on `iterated.isGeneric()` was the
price of keeping it honest. A rule that needs a JDK collection's signature is
harder to score here, but **not automatically unreachable, and that inference was
made once and was wrong**: `util/JrtFinder` resolves `java.util.List` from
`jrt:/`, so the signature is available even though the class is absent from
`flat/`. `LineReaderImpl` was filed as unreachable on this ground and then fixed,
its defect reproducing on a standalone 14-line class with no complement context
at all. Establish that the evidence is really missing before dropping a file. And **some of the remaining
errors may be artifacts of the missing context rather than decompiler defects**,
which is the part that matters for reading the number.

The fix is to add the primary corpus jar to the decompile context, `-e=` taking
both, since a real user decompiling `java.desktop` would have the JDK on hand.
It is a one-line change to `sweep.sh` and it moves every complement number, so
it is a deliberate re-measurement rather than a tweak: do it, re-save the
baseline, and record that the population changed. Until then, treat a complement
error involving a JDK collection's type arguments as unproven.

**`ApplicationBuilder`'s error is a latent defect unmasked, not a new one.** When
the `forceGenericQualfication` gate removed 22 invented witnesses on 2026-09-02,
`jdk.jpackage/.../ApplicationBuilder.java` went 0 errors to 1. The witness was
holding it together the way two of them hold `CompletionStage` together. The
defect underneath is older and is in the erasure-invisible cast family: the
original writes

    .stream().map(launcher -> { return (U)launcher; }).map(launcher -> { ... })

and the decompiler emits `.map(launcher -> launcher)`, dropping the `(U)` cast
that is the only thing pinning `U` -- verified present in the pre-gate output
too, so it predates the gate. `(U)launcher` where `U extends Launcher` erases to
nothing, so no `checkcast` records it.

The cast-recovery rule already handles argument and return positions; this is a
**lambda body's return**, which it does not reach. Extending it there is the
natural next step, and the five gates in `doc/DEAD-ENDS.md` apply unchanged --
in particular a lambda body return is exactly where the "target type is itself
inference" gate matters most.

Restoring the witness would hide it again at the cost of 22 invented constructs,
which is the wrong trade: a visible error is worth more than text the source does
not have.

**`nameFoldedConstants` can name a plain `String.indexOf(char)` argument and
produce a constant that is numerically right and semantically absurd.** Writing
`name.indexOf(36)` in the decompiler's own sources came back as
`name.indexOf(Character.MAX_RADIX)` — same value, same bytecode, a lie in the
source. This is the first-come-first-served owner walk CLAUDE.md already
documents under "Idempotence", surfacing on an argument that is not a constant
reference at all but an ordinary character literal. It was sidestepped in the
Cloiure emitter by writing `indexOf("$")`, the `String` overload, which has no
integer literal to name. A gate worth considering: refuse to name a folded
constant at an argument position whose parameter type is `char` or `int` on a
method that has a `String` overload, or more generally where the literal is
small and the owner is unrelated to the receiver.

## The for-update placement oscillates after a try/finally (2026-09-02)

**One class in the whole tree is not at the round-trip fixpoint, and it is a
period-2 oscillation rather than drift.** `cloiure/lang/Compiler.compile` line
1337 alternates between

```java
for (int n = 0; n < numInits; n++) { ... }
for (int n = 0; n < numInits;) { ...; n++; }
```

and the two compile to **identical instructions**: `javap -p -c -constants` on
the two `Compiler.class` is a 0-line diff, and the whole class-file difference
is `LineNumberTable` plus `clinitgen`'s `LocalVariableTable` length, 163 against
160.

That length is `MergeHelper.scopeCoversUpdate`'s own evidence and it is being
read backwards here. javac ends a body-declared variable's scope at the update
when the source wrote a for-step and past it when the source wrote a body
statement -- the rule CLAUDE.md's "Idempotence" section describes -- and in this
shape each state produces the other's evidence.

**The repro is 14 lines and oscillates at this build:**

```java
public class M {
    static void use(Object o) {}
    public static void compile(int n2) {
        for (int n = 0; n < n2; n++) {
            Object g = new Object();
            try { use(g); } finally { use(g); }
            use(g);
        }
    }
}
```

`javac -g` gives `g` at `[15, 37)`, ending exactly at the `iinc` at 37. The
decompiler emits the body form; compiling that gives `g` at `[15, 40)`, covering
the `iinc`, and the decompiler emits the for-step form again.

**Four reductions that do *not* reproduce, each of them a build**: the plain
loop with a body-declared variable; the loop with the `try`/`finally` and
nothing after it; a post-loop variable reusing the counter's slot; and
`try`/`catch` or `synchronized` in the same position as the `try`/`finally`.
**The trigger is a statement after a `try`/`finally` inside the loop body**, so
this is not the generic for-step rule -- it is that rule meeting the finally
handler's duplicated code, which puts a second copy of the body's tail into the
scope arithmetic.

The recompiler cannot accommodate it: both forms already compile to the same
thing, so there is nothing for it to choose between. The fix is in
`MergeHelper`, and it has to be gated on the `rt` and `rtg` sweeps, because
CLAUDE.md's own record of this rule says the radius is the first signal that a
loop change went wide -- inverting it once blew the radius from 41 classes to
211 and was wrong against ground truth.

## Cloiure's locals-clearing idiom defeats the dup family (2026-09-02)

**24 classes of `alliin.cloiure` round-trip to different instructions, and 95%
of the diff volume is one idiom.** Cloiure's `RestFn` and friends write

```java
doInvoke(ArraySeq.create(new Object[]{Util.ret1(arg1, arg1 = null), ...}))
```

so that each argument local is cleared as it is passed and the value can be
collected. The class file says `anewarray; dup; iconst_0; ...; aastore` -- one
expression, an inline array initializer. The decompiler emits a named local for
the array plus indexed stores, because an element assigns to a variable a
sibling element reads, and the array-initializer rule refuses that. `RestFn`
alone is 58548 lines of `javap`.

`cloiure/asm/MethodWriter` and `ClassReader` are the same failure on a different
shape: `(x = ...).flags |= 2` emits `dup; getfield; iconst_2; ior; putfield` and
comes back as an extra `astore`/`aload` pair per receiver.

**Nothing in the JDK corpus writes `f(ret1(a, a = null))`**, which is why this
has never surfaced on `rt` or `rtg` and why it is the largest single Cloiure
finding that is not in the Cloiure emitter at all -- it is in the Java one. The
recompiler cannot help: the two source forms are genuinely different programs to
javac. The remaining three families are anonymous-class renumbering (7 classes,
verified to be a permutation -- before-`Compiler$2` is byte-for-byte
after-`Compiler$1`), branch orientation (6, `ifne X; goto Y` coming back as
`ifeq Y; goto X`) and slot allocation (5, one more or one fewer local declared).

## The Cloiure placeholder tail after 2026-09-03 (4 of 85)

Four placeholders are left over once the four families being worked -- `unbound
var` and the missing `Reflector.invoke*` handler, `if branches merge on
different variables`, `expression AssignmentExprent`, `proxy form` -- are set
aside. All four are characterised here far enough to be picked up.

**`locking` is structured now (2026-09-03), and both refusals were real.**
`Statement.buildMonitorFlags` keyed `isMonitorEnter` on the block's *last*
instruction, which Cloiure's value-returning `monitor-enter` follows with
`aconst_null; pop`; and `DomHelper.buildSynchronized`'s `headOk` wants the
release inside the protected range, where Cloiure's exception table is
`12..25 -> 34 any` with the `monitorexit` at 28. Instrumented, both were false
in both states and neither alone moves anything. `doc/RULES.md` "The four wrong
answers" has the fix, the two follow-on changes it needed in
`SynchronizedStatement.initExprents` and `CloiureBody.live`, and the emitter's
`lockValue`.

**`variadic tail`, 1 site**, `cloiure.pprint$compile_raw_string`.

**`recur across try`, 1 site**, `cloiure.core.server$prepl`.

**And an instrument limit found on the way.** The single-class probe --
one class in a directory with the module passed as `-e=` -- **cannot reproduce a
failure that keys on whether the owning class is being decompiled**. A context
class supplied by `-e=` has no `<clinit>` read, so `CloiureBody.field`'s
initializer resolution never fired and `cloiure.core/special-symbol?` rendered
correctly in the probe while the whole-module decompile made it a placeholder.
The whole-module decompile with an env-gated print at the fail site is the
instrument for anything in that shape; it is three minutes rather than two
seconds.
**`lift-ns` returns `nil` from a trailing `(do <loop> nil)`
(`cloiure/core_print.clj:245`, 2026-09-03) -- FIXED the same day.** It was an
`ifCore` question after all, not a `seq`/`exprs` one: the trailing `nil` is a
`{Block}` holding one exprent, `var78 = null`, which the *then* arm has no edge
to and the else arm breaks into, so it is the false path's value and `var78` is
the merge. `armMerge` reads that asymmetry; see `doc/RULES.md`, "The tail
assignment that is one arm's value". `behave.sh` `differ=1 val=1` to
`differ=0 val=0`.
## Two rules the `proxy` reconstruction made visible (2026-09-03)

Both were unreachable while the enclosing body was a placeholder, and both stop
a namespace that would otherwise substitute. Neither is in the `proxy` rule.

**A `deftype` field with a dash comes back from the basis now (2026-09-03).**
`CloiureForms.basisNames` reads the type's own `getBasis()` and
`CloiureBody.field` consults it before `unit.names`. `cljsubst.sh` 40 of 45 to
41, `cloiure/reflect/java.clj` newly standing in for its original.

**A primitive local cannot carry a boxed hint. Closed 2026-09-03**, and neither
of the two doors named below was the one: see `doc/RULES.md` "The argument type
hint the descriptor already carries". The claim that the local is a `char` in
the class file was wrong -- the `^Character` on the init is what stops
`maybePrimitiveType` seeing a primitive, so the local is boxed and the missing
half is the tag on the binding, which `CloiureBody.boxTag` now reads off the
`Character.valueOf` the emitter had been erasing.

**The three `if with no arms` that are left are a break to a statement outside
the sibling list, and rendering it in place double-evaluates it
(2026-09-03).** The truthy-fold half of this family closed the same day (see
`doc/RULES.md`); what remains is the case `doc/DEAD-ENDS.md` predicted -- an arm
whose only edge is a `t4` break to a statement in an *enclosing* sequence. The
three, with the whole tree read from a `getenv`-gated dump at the fail site:

`cloiure/core$cond`, `is` is `IfStatement@38->43 id=17` with `ifstat=null
elsestat=null ifedge=t4->7`, and `id=7` is `BasicBlockStatement@52->68`, the
**last child of the root's own sequence**, `succ=t4->12` to the dummy exit. Its
siblings are `stats=[IfStatement@11->67 id=19, id=17, BasicBlockStatement@68->93
id=8]`. `id=19`'s `ifstat` is `BasicBlockStatement@52->67 id=28` -- the *same
code* at 52, duplicated by the structurer because one statement cannot be the
`ifstat` of two ifs, which is also why `falsyPair` declines the pair: `thenTarget`
gives `"s28"` for `id=19` and `"t4->7"` for `id=17`.

`cloiure/core/server$resolve_fn`, `is` is `IfStatement@86->105 id=27`, `skip=1`
so `falsyPair` did fire, `ifstat` is the empty `BasicBlockStatement@104->105
id=15` whose one successor is `t4->16`; `id=16` is `BasicBlockStatement@105->137`,
the last child of the root's sequence, `succ=t4->21` to the dummy exit. It is the
`(throw (Exception. ...))` of `(or (resolve valf) (when-let ...) (throw ...))`,
and the fall-through `stats[4]` is `o1`.

`cloiure/pprint$indent$fn__1` is the same shape as `resolve_fn` to the field:
`i=1 skip=1 n=5`, `ifstat` an empty `BasicBlockStatement@329->330`, `thenSucc=
t4->BasicBlockStatement@330->362`, outside `stats`.

**The obvious rule -- render the arm as `value(D)` where `D` is in tail position
of the body -- double-evaluates `D`.** In `cond`, `D` is `id=7` and the root
frame is `seq([id25, id7], 0, k, null)`, so `id=7` is *also* the continuation
`seq` appends after `id25`. Emitting it in the arm as well gives `(do <...id7...>
<id7>)` and runs it twice, unless the enclosing render reports
`inner.reached = false` -- which it does only when every path through `id25` is a
non-falling arm, and nothing here establishes that. Reaching this properly wants
the `curExitRest` mechanism generalised from "the loop's exit" to "any registered
break destination": a `Map<Statement, Rest>` populated in `seq` with
`stats[j] -> () -> seq(stats, j, k, after)` for every `j > i`, consumed in
`ifCore`, with the same save-and-restore `loopExit` already does. That is the
piece of work, and the hazard to measure it against is duplication rather than a
placeholder count -- `behave.sh` is the only instrument that would see it.
doing and the hint is `argument`'s. **The claim here that the local is a `char`
in the class file was wrong**: the `^Character` on the init is what stops
`maybePrimitiveType` seeing a primitive, so the local is a boxed `Character` and
the missing half is the tag on the *binding*. See "What the `locking` and
`reify` fixes made visible" at the end of this file. `cl_format.clj` fails the
substitution probe before and after, so nothing moved.

## What the `locking` and `reify` fixes made visible (2026-09-03)

**`cloiure.core.server/io-prepl`'s catch binds a name to nil.** The emitted
closure is `(catch java.lang.Throwable e__3 (let [ex nil] ... e__3 ...))` where
the source is `(catch Throwable ex ...)`: the locals clear on the catch
variable's slot survives as a `let` of the source's own name, and the body then
reads the invented `e__3`. It compiles and behaves identically -- `ex` is never
read -- so no measure sees it, and it is the same shape as the `clj__10000_0`
let in `cloiure/reflect/java.clj`. It was a placeholder until `locking` was
structured.

**`cloiure/pprint/cl_format.clj`'s `init-cap-writer` was the wall and it is
closed (2026-09-03).** Neither door named here was taken. **The
`LocalVariableTable` could not have supplied the tag**: `Compiler` writes a
`let` binding's entry as `Type.getDescriptor(primc)` when the local is
primitive and `Ljava/lang/Object;` otherwise, so no reference type ever reaches
it and the first door is not a door. The evidence is the `Character.valueOf`
that `interop`'s own `valueOf` rule erases -- `maybePrimitiveType` makes a `let`
local primitive exactly when nothing tags the init, so the box on the store is
proof of a tag -- and `CloiureBody.boxTag` puts `^java.lang.Character` back on
the init, 1 firing across the 45 namespaces. `cljsubst.sh` 41 of 45 to 42.
`cl_format` now loads in `behave.sh` and brings the two lines this entry
predicted: `pprint/cl-format-f` throwing `ClassCastException` where the
original returns `"3.14|    3.14|3.14E+2"`, and `execute-format`'s `:arglists`
in the wrong arity order.

## `gen-method` drops the two calls after its `if` (2026-09-03)

`cloiure/core_proxy.clj`, and it is what stops the AOT now that the stranded
`recur` in `generate-proxy` is fixed. The source is

```clj
(. gen (visitCode))
(if (> (count pclasses) 18)
  (else-gen gen m)
  (do ...))
(. gen (returnValue))
(. gen (endMethod))
```

and the class file says exactly that: `cloiure.core$generate_proxy$gen_method__1
.invokeStatic` has `156: ifle 182`, a then-arm at 159..177 ending `178: goto
567`, an else-arm at 182..566 falling through to 567, and `567: returnValue;
583: endMethod; 586: aconst_null; 587: areturn`. The emitter puts the shared tail
inside the **then** arm only -- `(if (> (count pclasses) 18) (do (do (else_gen
gen m) nil) (do (.returnValue gen) (.endMethod gen))) (do (.loadThis gen) ...
(.mark gen end_label) nil))` -- so for every proxy method of 18 parameters or
fewer neither call happens. `new GeneratorAdapter(access, m, nil, nil, cv)` has
already called `cv.visitMethod`, so the method reaches the class with no return
instruction and no computed maxs, and the first proxy built fails to load:
`VerifyError: Operand stack overflow ... cloiure/core/proxy$java/io
/Writer$ff19274a.equals(Ljava/lang/Object;)Z @0`, from `PrintWriter-on`'s
`proxy` macroexpanding at `cloiure/core_print.clj:571`.

**It is `ifCore`'s `elseFalls` and it has not been instrumented yet.** Both arms
reach the fall-through, so the `thenFalls && elseFalls` arm should have produced
`(do (if cond A B) (returnValue) (endMethod))`. Instead `elseFalls` came out
false -- `ce.merge == null && ce.reached` was not satisfied for the else arm --
and `joinArm(a, seq(stats, i + 1 + skip, ct, null))` appended the tail to `a`
alone. The else arm's tail sits inside the `dotimes` loop's own exit
continuation, which is where to look first: `loopValue`'s `uses == 1` arm returns
without touching `k.reached`, and the continuation that would have set it runs
under `outside()`. The dump to take is `cond`, `then != null`, `els != null`,
`thenFalls`, `elseFalls`, `ct.merge/reached`, `ce.merge/reached`, `fallTo` and
`split` at the point `ifCore` decides, keyed on `cond` being
`(> (count pclasses) 18)`.

**A related non-finding, so nobody prices it twice.** `gen-method`'s `(= (. rtype
(getSort)) (. Type VOID))` comes back as `(== ...)`. That is not a divergence
the class file can see: `Intrinsics.preds` maps both
`cloiure.lang.Util.equiv(long,long)` and `cloiure.lang.Numbers.equiv(long,long)`
to `{LCMP, IFEQ}`, so `=` and `==` on two primitive ints emit the identical two
instructions and `==` is as good an answer as `=`.

## The last placeholder is a break out of a loop inside a try (2026-09-03) -- CLOSED the same day

`cloiure/core/server$remote_prepl$fn__1` is the one body the enclosing-continuation
machinery does not reach, and the reason is visible in one dump line:
`ARMTAIL at=2 other=(6,0) fallRest=false failed=true`.

`is` is `IfStatement@99->216 id=79`, the second of two siblings in
`SequenceStatement@0->215 id=86`, which is the body of `DoStatement@0->215
id=83` inside `CatchAllStatement@0->240 id=84`. Its then arm
`BasicBlockStatement@214->216 id=24` assigns var6 and breaks `t4` to
`BasicBlockStatement@244->247 id=27`, the last child of `SequenceStatement@0->246
id=85` -- **outside both the loop and the try**. Its else arm
`SequenceStatement@138->209 id=88` ends at `BasicBlockStatement@205->211 id=23`
with `succ=t8->id=83`, a continue.

Two things have to hold at once and neither does. `fallRest` is null there
because the frames between `id85` and the fail site are the loop's own -- the
`DoStatement` goes through `loopValue`/`outside`, not through `nested`, so the
registration `seq` makes never happens on that path, and `curExitRest` carries
the loop's exit instead. And `failed` is already true on entry, from an earlier
refusal in the same body, so `armTail`'s `this.failed` gate returns the plain
render before the retry is even considered. Reaching it wants the registration
to survive a loop and a try boundary the way `loopExit` already saves and
restores `curLoop`/`curExit`, and the earlier refusal found first.

**Two facts measured on 2026-09-03, from a `getenv`-gated print in `fail` that
prints the reason, `this.failed` on entry and the stack.** `fn__1` records
exactly two failures: `if branches merge on different variables` with
`already=false`, and `binding read outside the statement that binds it` with
`already=true`. So the merge mismatch is the *first* refusal in that body, and
it is the **second** of `ifCore`'s two `fail("if branches merge on different
variables")` sites -- the fall-through where one of `ct.merge`/`ce.merge` is set
and the other arm reached without one. The stack is `fold` -> `seq` ->
`tryStat` -> `value` -> `seq` -> `nested` -> `bind` -> `seq` -> `ifStat` ->
`ifHead` (five `oneExprent` frames) -> `ifCore` -> `ifCore`: the try is entered
from `seq`'s `tryStat` arm, which renders its body with `this.value(body, cb)`
and a fresh `Cont`, no `after` and no `breakRests` registration at all, so
nothing after the try can be a continuation for anything inside it.

**It was none of that in the end, and the reason string named the last of three
faults rather than the first.** `value` had no `DoStatement` case, so `tryStat`'s
`this.value(body, cb)` walked the loop's children with no loop context at all --
`curLoop=null curExit=null` at the fail site, and no `loopValue` frame in the
stack. With that fixed the refusal became `recur across try`, because
`analyseLoop` requires `head != 0` before recording an empty binding list and
this `(loop [])` starts at 0; a recursion point reached from inside a `try`
cannot be the fn's own, since Clojure refuses `recur` across one. With that
fixed it became `unbound var var6`, because `loopValue` bound the body's merge
around an empty continuation instead of handing it to `k`. See `doc/RULES.md`,
"The last placeholder, and the three things behind it". Census 1 to 0.

The reading below is kept because it is what the code says and it is still true
of `armRest` and `thenJump`; it was simply not what stopped this body.

And the arm cannot reach the loop exit by either of the two paths that carry
one. `thenJump` is `then != null ? 0 : this.loopJump(thenEdge)`, so an arm that
is not empty never asks `loopJump` whether its edge leaves the loop; and
`armRest` goes through `breakDest`, which requires
`this.live(arm.getExprents()).isEmpty()`. The arm here is
`BasicBlockStatement@214->216 id=24`, which **assigns var6 and then breaks**, so
it is neither empty nor edge-tested. Whatever the fix is, it has to let an arm
that both assigns and breaks out of the loop render its exprents and continue
into `loopExit`.

## A forward-declaration stub replaces the metadata `RT` gave the var (2026-09-04)

**`behave.sh`'s last 20 differing lines are one fact and it costs no value.**
`CloiureWriter`'s stub pass writes a `(def name)` for every var the namespace
declares or interns, and Clojure's `DefExpr` attaches the reader's
`:line`/`:column`/`:file` map to *any* `def` and then calls `Var.setMeta`, which
**replaces** rather than merges. So `(def in-ns)` at the head of the emitted
`cloiure/core.clj` throws away the `:doc` and `:arglists ([name])` that
`RT.java`'s static block set at line 2413 -- and `(def load-file)` the pair at
2424 -- while `(def ^{:dynamic true} *out*)` and its 17 siblings replace `RT`'s
metadata with a map whose only entry is the earmuff guess. The original
`core.clj` has no declaration for any of these: `RT` interns them and `core.clj`
only ever `alter-meta!`s them.

It was invisible until 2026-09-04, because `cloiure/core.clj` was the one file
`cljsubst.sh` could not substitute and `behave.sh` reported as `LOAD ... did not
run`. With the AOT closed it is `differ=20 ph=0 meta=20 val=0`, all 20 in
`cloiure/core.clj` and 44 of 45 namespaces still at `differ=0`.

The obvious shape of a fix is to skip the stub for a var that already exists
before the namespace loads, which for `cloiure.core` is the set `RT`'s static
block interns. Deleting the earmuff guess instead is measured and recorded in
`doc/DEAD-ENDS.md`: it costs `cljsubst.sh` 45 of 45 to 44.

### `RT.booleanCast` and `RT.charCast` are `(boolean x)` and `(char x)`, and nothing else emits them (2026-09-04)

**The compiler never emits either.** `Compiler.HostExpr.emitUnboxArg` converts an
`Object` to a `boolean` with `checkcast java/lang/Boolean; Boolean.booleanValue()`
and to a `char` with `checkcast java/lang/Character; Character.charValue()`; only
the numeric primitives go through `RT.intCast(Object)` and its six siblings,
which is why those are the ones `CloiureConstants.inlined` maps to `""`. So every
`RT.booleanCast` and `RT.charCast` in an emitted Cloiure class is source-written
-- `(boolean x)` and `(char x)`, whose `:inline` is exactly that call -- and
mapping them in `inlined` costs a var registration the round is currently
missing. `cloiure/core$is_runtime_annotation_QMARK_` is the visible case:
`const__2` in the reference against `const__1` in the round, and the whole
difference is `(boolean (and ...))` rendered `(cloiure.lang.RT/booleanCast (and
...))`.

**Scored against the sources and not measured by a round.** The 45 originals
write `(boolean ` **23** times and name `booleanCast` **2**, both inside
`boolean`'s own `defn` at `core.clj:1610` and `:1612` where `defined` blocks the
sugar anyway; `(char ` **15** against `charCast` **2**, both inside `char`'s own
`defn` at `:3522` and `:3524`. The emitted tree has 26 `booleanCast` and 11
`charCast` and one `(boolean `. So the rule is 0 counterexamples on this corpus.
It was written, reverted unmeasured and left here rather than landed, because a
second full gate was not available in the round it was found in; it is two lines
in `CloiureConstants.inlined` under `case "RT"`.

### What is left of the `desc-both` tier, after three placement rules (2026-09-04)

At `class=2720 differing=676` the 676 partition, over identical `Code`, into
**304** with a `CODE` difference, **88** whose `LineNumberTable` is identical
and only another attribute differs, **98** `SHIFT` where every entry moves by
one delta, **11** `entrydiff` and **175** `desc-both` -- 105 where one delta
lands on a proper subset of the entries and 70 with mixed deltas. **The
`desc-both` tier grew from 113 to 175 rather than shrinking**, because
`doseq`/`with-open` resugaring moved the 59 `desc-ref` classes into it: a form
that now resugars stops being "not reconstructed at all" and becomes "attributed
one line off". 29 of the original 148 closed and none of the 175 is a class the
three rules touched.

**There is no dominant fact left in the single-delta half.** The largest group
is 17 classes with one entry at `-1`, then 12 with two entries at `-1` and 11
with two at `+1`; below that it is a tail. The namespaces are `cloiure/core` 69,
`cloiure/pprint` 47, then 7 each in `cloiure/core/server`, `cloiure/main` and
`cloiure/java/io`. Where the `pprint` share was one fact -- the keyword-lookup
site -- and is now spread, the next candidate wants the same method that found
it: instrument `CloiureWriter.Fn.cuts` behind a `getenv`, run the 3-second
one-namespace repro, and read whether the placement is missing, `-1`, or present
and filtered. A missing `PL` line is an emitter site that never calls `place`;
a `-1` is two placements of one string disagreeing; a present placement with no
`CUT` is `cuttable`, the `firm` walk or one of the two backward filters.

**11 `entrydiff` are left and each is a different fact.**
`cloiure/core$PrintWriter_on`, `$promise`, `$partition_all$fn__1`,
`cloiure/java/io$fn__33`, `cloiure/core/ArrayChunk` and
`cloiure/pprint$capitalize_word_writer$fn__3$fn__1` emit one entry the reference
has not; `cloiure/core$expand_method_impl_cache$fn__2`,
`$seq_to_map_for_destructuring`, `cloiure/core/server$io_prepl` and
`cloiure/java/process$start` are the other way; `cloiure/pprint$capitalize_string`
emits two. None is the `(int i)` shape the `.nth` rule closed, so each needs its
own repro.

**42 classes sit below the reference and are unreachable by placement** -- the count is an earlier round's and was not re-derived here, the mechanism was.
`Lines.to()` only pads forward, so a cut whose target line is at or behind
`out.line` is skipped in `emit`; a class whose form is emitted *later* than the
reference has it cannot be pulled back. Those want a more compact emission --
fewer characters before the form, not a different placement -- and no rule in
`cuts` can reach them.

### `cloiure.pprint`'s `deftype` is one top-level form and we write four (2026-09-04)

**10 classes of `cloiure/pprint/pretty_writer.clj`, and they are the half of the
`SDE`-only tier that padding cannot reach**, because our previous form ends
*later* than the reference's and `Lines.to()` only pads forward.
`(deftype buffer-blob :data :trailing-white-space :start-pos :end-pos)` at
`pretty_writer.clj:92` is one call to `cloiure.pprint`'s own `deftype` macro --
not `core`'s -- and it expands to four sub-forms: `(def buffer-blob
(create-struct ...))`, `(alter-meta! ...)`, `(defn make-buffer-blob ...)` and
`(defn buffer-blob? ...)`. We emit them as four *top-level* forms, the first
joined onto line 89 and the rest on 92, so the fn classes record
`89 -> 92` as `92 -> 92`: their previous form is our own `alter-meta!` rather
than `buffer-length`, which is what really precedes the `deftype` call.

**The evidence for the grouping is in the class files and is unambiguous**: all
four sub-forms' classes carry the *same* span, `(89, 92)`. Any set of tops whose
classes share one span is one top-level form. The 10 are `make_buffer_blob`,
`buffer_blob_QMARK_`, `make_nl_t`, `nl_t_QMARK_`, `make_start_block_t`,
`start_block_t_QMARK_`, `make_end_block_t`, `end_block_t_QMARK_`,
`make_indent_t` and `indent_t_QMARK_`, at +2 and +3.

**What it would take, and why it was not done here.** Wrapping the run in one
`(do ...)` at the span's end line reproduces the boundary exactly and costs no
class name -- `compile1` recurses into a `do`'s sub-forms rather than evaluating
it. But it moves the first sub-form from line 89 to line 92, which is a
*placement* change: `pprint__init`'s own `LineNumberTable` moves with it, and
the round already has three other agents' rules in the line-placement paths.
Resugaring the call back to `(deftype buffer-blob ...)` is the other shape and
is strictly harder, because the macro is defined in `cloiure/pprint/utilities.clj`
and nothing in the emitter resugars a namespace-local macro.

### `cloiure/java/basis/impl$fn__3`, the top with no line at all (2026-09-04)

**One class, and it stops at `CloiureNs.itemLine`.** `(def init-basis (delay
(read-basis ...)))` at `impl.clj:41` reaches `writeClass` as a `Top` whose
`line` is -1 -- `itemLine` finds no `LineNumberTable` entry for that item's
bytecode range in `impl__init.load()` -- and with `def.bound` null there is no
`Fn` to supply a start either. `topLine` returns -1, so the form is placed where
the cursor happens to be, line 39, and the `Delay`'s own fn class records
`39 -> 46` where the reference records `42 -> 46`.

The end is knowable: `formStart(unit, 46)` is 42, from `impl$fn__3`'s own
`span[0]`. What is not reachable from the closing-paren side is the *start*: the
form has to move from 39 to 41 before its close at 42 means anything, and that
is `itemLine`'s answer, not the writer's.

### The line half of the clj round, partitioned by cause rather than by shape (2026-09-04)

**Measured at `class=2720 differing=676` by instrumenting the placement pipeline
once and scoring offline**, which is what turned a long tail of shapes into six
causes. Three `getenv`-gated prints did it: every entry of the placements map
`Fn.cuts` receives, with its position, uniqueness, exactness and whether a cut
was built for it; every cut the filters kept; and every `emit` decision with the
cursor's line beside the cut's. A fourth print in `place`/`pin` logged every
call before merging. One decompile each, then arithmetic; the emitted tree was
`diff`-identical to the round's, so the join is sound.

Over the 175 `desc-both` classes -- 329 distinct (class, reference line, our
line) rows -- the causes are:

| rows | cause |
| ---: | --- |
| 142 | the same text is placed at two lines and `agree` voids both |
| 54 | a cut at that line was applied and the class's line is still wrong |
| 41 | the cut was skipped because the output was already at or past the line |
| 34 | the placement key is absent from the body text, or not unique in it |
| 27 | a cut was built and one of the filters dropped it |
| 20 | `place` was called but the key never reached the cuts map |
| 9 | the position is not cuttable |
| 2 | no `place` call at that line at all |

**The 142 is now half-closed** -- see `doc/RULES.md`, "One text placed at two
lines is two occurrences, not a conflict" -- and what is left of it is three or
more occurrences of one text, which the two-slot scheme cannot address.

**The 41 are the classes that sit below the reference and are unreachable by
placement**, confirming the count carried forward from an earlier round: `emit`
only fires a cut whose target is beyond `out.line`, so a form emitted later than
the reference has it cannot be pulled back. They want a more compact emission.

**The 34 are sugar.** `CloiureSugar.arity` rewrites the body after `fold` has
recorded the placements, and `rekey` remaps only what it recognises; a key the
rewrite touched -- `with-open`'s binding, `when-let`'s test, a type hint moved
onto a parameter -- no longer occurs in the text `cuts` searches. Widening
`rekey` is the shape of that fix.

**The 27 are the filters, and the hoist is the first suspect.** A firm cut is
walked outward to the outermost cuttable position on its path and then
`found.merge(p, line, min)` keeps the smaller line, so two firm placements that
hoist to the same open paren lose one of their lines. That interacts with the
`SHIFT` and `SDE` agents' rules and should be read against them before it is
touched.

**The 54 "cut applied, line still wrong" are the least diagnosed.** The join is
by file and line, so a cut at the wanted line may belong to a different form in
the same file; the bucket needs the cut's position matched against the class's
own text range before it means anything.

**The 105 single-delta classes are not 105 facts, and they are not one fact
either.** The largest group after the duplicate rule is 17 classes with one
entry at `-1`, then 12 with two at `-1`. The namespaces are `cloiure/core` 69,
`cloiure/pprint` 47, then 7 each in `cloiure/core/server`, `cloiure/main` and
`cloiure/java/io`.
## What is left of `SLOTS` after the hoist (2026-09-04)

**22 of the 41, and they are three causes rather than one.** The hoist closed
the ours-lower 19 as a slot family; what is left binds *more* live locals than
the original, or permutes two of them, or has no counterpart load at all.

**15 bind more, and two of them are read.** `cloiure/pprint$write` is `condp`:
its expansion `(let [pred__ = expr__ optval] (cond ...))` belongs inside
`base-writer`'s initialiser, where the counter restores after it and
`base-writer` takes `pred__`'s slot 5; the round puts all four in one vector and
`base-writer` lands at 7. The sink that would fix it is in `doc/DEAD-ENDS.md`
with what it cost. `cloiure/stacktrace$print_trace_element` is a **different**
fact and is probably the cheaper one: the `defn` body is *two* top-level forms,
`(let [class ... method ...] (let [match ...] (if ...)))` and a `(printf ...)`
**beside** it, so `or__1__auto__` inside that `printf` is registered with the
counter back at 1 and takes `class`'s slot; the round wraps the whole body in
the `let` and gives it 4. Its `LocalVariableTable` says so outright --
`class` runs `[8,126]` and `or__1__auto__` starts at 142 on the same slot 1.
**`oneExprent` always wraps the entire continuation**, so nothing here can close
a `let` at its last read, and that is the shape to attack: the evidence is a
later binding whose slot is at or below a live one. The other 13 are
`core$generate_proxy` (18 -> 30, much the largest), `core/server$accept_connection`,
`main$renumbering_read`, `main$repl$read_eval_print__1$fn__1`, `pprint$emit_nl`,
`pprint$fn__5`, `pprint$fn__5$fn__1`, `pprint$fn__6`,
`pprint$pprint_ns_reference$fn__1$fn__3`, `pprint$start_block$fn__1`,
`stacktrace$print_stack_trace`, `test$fn__7` and `test$run_test`, none of them
read past the delta.

**2 are a swap rather than a shift** -- `pprint$pprint_defn$fn__1` and
`pprint$pprint_let$fn__1`, both `2 <-> 1` -- so two bindings come out in the
other order, which is a different question from how deep they are nested. The
hoist fires inside both and widens the delta without settling it.

**5 have a load with no counterpart on one side**, so they are not a slot
question at all and were only swept into `SLOTS` because loads and stores are
all that survives their delta: `core$Throwable__GT_map$base__1`,
`core$vector_of`, `pprint$compile_directive`, `pprint$pprint` and
`pprint$unzip_map`.

**And 6 of the 19 the hoist fixed still differ**, with a `Code` delta that
carries no slot: `main$stack_element_str`, `repl$stack_element_str`,
`pprint$init_cap_writer$fn__3`, `iterate_list_of_sublists`,
`iterate_main_sublists` and `single_defn`. They belong to whatever family that
residue is, not to this one.

## The open half of `SLOTS` is one fact: the emitted `let` outlives the source's (2026-09-04)

**16 of the 17 classes left have at least one binding whose
`LocalVariableTable` scope is *longer* in the round than in the reference, and
not one has a binding that is shorter.** That is the whole ours-higher row and
the swap pair together, and it retires the reading of the previous entry, which
had them as two causes plus an order question. Measured at `814803ef` by
comparing the two `LocalVariableTable`s entry for entry, keyed on start offset
and name:

| class | binding | ref | round |
| --- | --- | ---: | ---: |
| `pprint$start_block$fn__1` | `temp__2__auto__1` | 36 | 274 |
| `test$fn__7` | `temp__2__auto__1` | 38 | 210 |
| `pprint$fn__5$fn__1` | `temp__2__auto__1` | 87 | 242 |
| `pprint$fn__5` | `temp__2__auto__1` | 36 | 99 |
| `stacktrace$print_stack_trace` | `temp__1__auto__1` | 45 | 337 |
| `pprint$write` | `pred__1` | 81 | 275 |
| `pprint$pprint_ns_reference$fn__1$fn__3` | `format_in__2__auto__1` | 54 | 190 |
| `stacktrace$print_trace_element` | `class` | 118 | 180 |
| `pprint$pprint_let$fn__1` | `cf__2__auto__1` | 10 | 77 |
| `core/server$accept_connection` | `lockee__1__auto__1` | 31 | 76 |
| `core$generate_proxy` | `m` | 95 | 203 |
| `main$repl$read_eval_print__1$fn__1` | `e` | 16 | 19 |
| `main$renumbering_read` | `G__1` | 103 | 116 |

`pprint$emit_nl`, `pprint$fn__6` and `pprint$pprint_defn$fn__1` are the other
three. **`test$run_test` is the one that is not readable this way**: its two
extra slots carry no `LocalVariableTable` entry at all, because
`Compiler.TryExpr.parse` takes two anonymous slots for its `retLocal` and
`finallyLocal`, so the class file names nothing to compare and its `+2` is two
extra `try`/`finally`s rather than a scope.

**`Compiler.LetExpr.emit` writes the end label at the end of its body**, so the
`LocalVariableTable` end is the `let`'s *lexical* end and not the last read --
which is what makes this a measurement rather than an inference.
`stacktrace$print_trace_element` is the shape in one line: the `defn` body is
**two** top-level forms, a `let` and a `(printf ...)` beside it, so the
reference ends `class` at 126 and gives `or__1__auto__` inside that `printf`
slot 1 back; `CloiureBody.oneExprent` wraps the entire continuation in the
`let`, runs `class` to 188 and puts `or__1__auto__` at 4. `pprint$write` is the
same fact one level in: `condp` expands to a `let` the source scopes to
`base-writer`'s initialiser, and the round leaves `pred__` and `expr__` open to
the end of the method.

**Across the front the fact is 92 classes**, not 16: over the 592 the
decompile-and-AOT harness reports at this commit -- `iterate.sh` says 595, and
the three it does not see are the harness building against the reference
runtime rather than the round's -- 92 have a binding whose scope is longer and
none shorter, 91 have the mirror, 8 have both, and 401 have identical scopes. The 91 mirror classes are what is left of
the direction `hoisted` closed. So this is the largest single readable fact on
the clj half, and `doc/DEAD-ENDS.md` has the five implementations of "close the
`let` where the scope ends" that were built and reverted, with what each cost.

**The clearing store is a second, independent witness to the same thing.**
Cloiure clears a local at its last read and never clears a primitive, so an
`aconst_null; astore` pair marks where a binding stops being live, which is the
fact a slot index witnesses from the other side. Counted over the 2717 classes
both builds name:

```sh
python3 test/classify/clears.py build/modules/alliin.cloiure <round>/build/modules/alliin.cloiure
```

the reference emits **14627** and the round **14662**, a standing **+35** --
the same two numbers from `build/rounds/1` and from the harness, so this witness
does not care which of the two built the classes.
`hoisted` moves it by **0** -- 14662 with the rule and 14662 with it gated off,
while `differing` goes 600 -> 592 -- which is the cross-check that rule
otherwise lacked: it changed the nesting without inventing or losing a single
point at which a local stops being live. Run it before and after any rule in
this family, because these are `CODE`-tier classes that already differ and a
regression inside one is absorbed invisibly.

## What the continuation seam reaches, and what it does not (2026-09-04)

`doc/RULES.md`, "The continuation is a named string", records the seam: `ifCore`
keeps `armTail`'s text in `cut` before `joinArm` folds it into the arm. The first
rule on it restores an `assert-args` guard to statement position at 26 sites and
moves `differing=` by 0. Three things are now within reach of it and were not
before, and none is done.

**The second guard of the same form.** `core$when_let` comes back as
`(do (if (vector? bindings) nil (throw ...)) (if (== 2 (count bindings)) BODY
(throw ...)))` where the source has both guards in statement position. The outer
one is cut; the inner is not, because after the cut the inner `if` is the *tail*
of the `do` and has no continuation to be equal to. Reaching it wants the rule to
run on the tail as well, which is a second application of the same seam rather
than new evidence.

**`BOUND-NOT-POPPED`'s 6.** `core_deftype/extend`, `-cache-protocol-fn` and
`fn`'s `psig` are the same `when-not`-before-a-body shape inside a `doseq` or a
`let`, and the reference's `pop` against our `astore` is the local the folded
continuation needs. They should fall to the same rule once it reaches a guard
that is not the outermost.

**The corrected `DEAD` guard's 17.** 75 sites have both arms ending in the
identical `(recur ...)` and the hoist is declined for arithmetic recorded in
`doc/DEAD-ENDS.md` -- it costs one `if-let` because `CloiureSugar` matches
`(let [temp] (if temp (let [x temp] A) B))` as a whole form. With `cut` named,
the hoist can be written as "the falling arm is `cut` and the exiting arm ends in
`cut`", which is the same seam; what it still needs is the `if-let` matcher
seeing through a trailing `do`.

**The measurement note that governs all three.** Every class these rules reach
differs for more than one reason, so each is worth 0 on `differing=` until the
last of its reasons is closed. Read the emitted text against
`src/alliin.cloiure/share/classes/` and `grep -c 'Caused by'
build/rounds/1/build/aot.log`; the second is the only number that saw the
inverted slot assignment, which compiled and ran the body before throwing.

### The line half re-derived at 605, and what each cause wants (2026-09-04)

Same method as at 676 -- four `getenv`-gated prints through the placement
pipeline, one decompile, then arithmetic, with the emitted tree `diff`-identical
to the round's so the join is sound. At `class=2720 differing=605` the 605
partition into **304** `CODE`, **163** `desc-both`, **98** `SHIFT`, **29** whose
`LineNumberTable` is identical, and **11** differing in the entry count; the
`desc-both` 163 carry 284 distinct (class, reference line, our line) rows:

| rows | cause | what it wants |
| ---: | --- | --- |
| 96 | one text placed at three or more lines | closed this round for compound forms |
| 52 | a cut at that line applied, class line still wrong | a sharper join before a fix |
| 43 | cut skipped, output already past the line | a more compact emission; out of scope |
| 38 | a cut was built and the filters arbitrated it away | contended, see below |
| 17 | key absent from the body text | widen `CloiureSugar.rekey` |
| 16 | key not unique and no second line to pair it with | the same text at one line, twice |
| 20 | `place` never called at that line | per-site |
| 2 | placed, key never reached the map | per-site |

**The 38 are contended rather than defective, which is why the earlier reading
of them as "the `firm` hoist" was wrong.** Instrumented, the cut is built, the
landed position *is* cuttable, and it is dropped by one of the two backward
passes -- the overlap filter or the `floor` filter -- because a later cut in the
same body wants an earlier line. `cloiure/core$ctor_sigs$iter__1__1$fn__1` wants
61 and 62 at positions 773 and 500 while a hard cut after them wants 60. Both
cannot be honoured: emitting the soft one puts the cursor past the hard one,
which `emit` then skips. **Fixing these means changing the order the forms are
emitted in, not the placement**, so they belong with the 43 rather than with the
placement bugs.

**The 52 need a sharper join first.** The join is by file and line, so a cut at
the wanted line may belong to a different form in the same file. Logging the
generated class at `CloiureBody.place(StructClass, String)` -- which is the one
site that knows both the class and the text -- would key each row to its own
placement instead, and is the next instrument to write.


### `cloiure.pprint`'s `directive-table` is written with no cuts at all (2026-09-04)

**Nine of the 266 line disagreements at `class=2720 differing=550` are one top-level
form**, `cl_format.clj`'s `(defdirectives ...)`, whose expansion is a single
`(def directive-table (hash-map ...))` spanning lines 1327 to about 1600 in the
source and **one line, 1327, in the emission**. Every generated fn inside it --
`pprint$fn__27$fn__1`, `$fn__36$fn__1`, `$fn__37$fn__1`, `$fn__39$fn__1` and `$fn__2`,
`$fn__40$fn__1` and `$fn__2`, `$fn__51$fn__1` and `$fn__2` -- records 1327 where the
reference records 1377 through 1591.

**The placements exist and never reach `cuts`.** Instrumented over the whole
module: `place` is called 3450 times for `cl_format.clj` above line 1330, with
entries at 1370, 1371, 1378, 1379, 1381, 1387 and on; the `hits` loop inside
`cuts` sees placements at 1301, 1302, 1303 and then nothing until 1618. The whole
`defdirectives` region is emitted by a writer path that either is not handed
`top.places` or is not the `closed` path at all.

**One candidate was built, measured and called inert, and that reading was
wrong.** `CloiureWriter`'s `def` branch -- the one that writes a `def` whose
value is not a fn -- appends `def.value` with `out.append(" ").append(value)` and
no `cuts` call, which is a real gap. Running the value through `Fn.cuts` and
`emit` there compiles, passes `shape.sh` and changes 0 files, and the conclusion
drawn from that -- that `directive-table` does not take the branch -- was not
what the measurement said. It takes it; it changes nothing *without the other
half*, because `CloiureNs.record` creates the `Def` at the `Var.setMeta` item
while the value is rendered at the `Var.bindRoot` item, so `settle` snapshots an
**empty** placement map onto the `Top`. With `replace(out, def)` added the same
change reads a 127-class regression. That empty snapshot is also the mechanism
behind the instrumentation below: `place` called 3450 times above line 1330
while `hits` sees nothing between 1303 and 1618 is the map arriving empty, not
the placements being lost. **A change that measures as a no-op has two readings
-- the rule does not fire, or it fires into something that is empty -- and only
an instrument at the consuming end tells them apart.** The next step is to find which of the three top writer paths it does
take -- `closed`, the `Fn.write` path, or the `def` branch -- and why
`top.places` is null or empty there; `CloiureNs.settle` assigns `places` only to
tops whose `places` is still null, and `CloiureForms` sets it on some tops
earlier, which is the first thing to check.

### The line half at `class=2720 differing=550` (2026-09-04)

Re-derived with the same four prints. The 550 partition into **289** `CODE`,
**156** `desc-both`, **61** `SHIFT`, **32** whose `LineNumberTable` is identical
and **12** differing in the entry count; the `desc-both` carry 266 rows:

| rows | cause |
| ---: | --- |
| 77 | one text placed at three or more lines, or a bare-symbol key the compound-form guard excludes |
| 46 | a cut at that line applied, class line still wrong |
| 44 | cut skipped, output already past the line |
| 41 | a cut built and the two backward filters arbitrated it away |
| 35 | key absent from the body text, or not unique with no second line |
| 23 | a placement that never happened |

The 23 are **9** `directive-table`, **6** the `(fn [&form &env ...])` body of a
`defmacro` in an `__init` class, and **8** singletons.
## The guard cut is saturated at 53 sites, and the rest are a different shape (2026-09-04)

**Measured at `dfe666ab`, `class=2720 differing=550`.** One `getenv`-gated print
at the seam, over a single module decompile, gives the four conditions of the
`assert-args` cut at every site that reaches them: **7941 candidates** where
exactly one arm falls and neither merges.

| n | `iscut` | `nilPop > 0` | kept is a bare `throw` | cut is a bare `throw` |
| ---: | --- | --- | --- | --- |
| 6854 | yes | no | no | no |
| 488 | yes | no | **yes** | no |
| 295 | yes | **yes** | no | no |
| 130 | no | **yes** | no | no |
| 121 | yes | no | no | **yes** |
| **53** | yes | **yes** | no | **yes** |

**The rule fires at all 53, in 17 classes, and every other candidate is declined
by evidence rather than by a gap.** The 488 with the kept arm a bare throw all
read `nilPop = 0`: the class file carries no `aconst_null` immediately followed by
`pop`, so the source did **not** write the guard in statement position and the
nested form is right. `cloiure/core$extend` shows both verdicts in one class --
one site fires, one is declined at `nilPop = 0`, one at neither arm being a
throw -- which is what `BOUND-NOT-POPPED`'s remaining difference is.

**The second guard of a two-guard form already fires.** `cloiure/core$let` fires
three times: twice on the outer guard and once on the inner, where the kept arm
is `(seq (concat (list 'let*) ...))` and the cut is the throw. The note that the
inner guard "becomes the `do`'s tail and has no continuation to equal" was wrong
-- the inner `if` is rendered by its own `ifCore` frame, before the outer decision,
and reaches the seam there.

**The 295 and the 130 are not this family.** All 425 have neither arm a bare
throw, so no extension of the discriminator reaches them, and **256 of the 295
are one function**, `cloiure/core$generate_class`; their cuts are `(recur ...)`
or a map literal, which is the `DEAD` hoist's shape rather than a guard. The 130
would additionally need a *suffix* cut rather than an equality, since the falling
arm has content of its own.

**So the seam's first rule is saturated and the next one needs a second
discriminator, not a wider guard.** Dropping `bareThrow` is what inverted
`when-let` and stopped the AOT; `nilPop` is what keeps the 488 out. Any further
cut wants new evidence about which side of a two-armed `if` the source wrote as a
statement, and this dump is the population to score it against:
`.tmp/cut.log`, 7941 lines, one per candidate.

**The `DEAD` prediction holds.** The 17 classes whose two arms end in the
identical `(recur ...)` were measured at 0 gained and 0 lost before, and the
`differing=` movement since -- 617 to 550 across five rounds of other people's
rules -- has not closed any of them, so the hoist is still worth 0 and still
costs one `if-let`.


### The sharper join: 27 of the 266 line rows are a class's own placement (2026-09-04)

**The file-and-line join was attributing inner-expression disagreements to the
class that contains them, and the sharp join says so.** `CloiureBody.place
(StructClass, String)` is the one site that knows both the generated class and
the text placed for it; logging `class, formLine, text` there and joining the
266 `desc-both` rows on the class rather than on the file and line re-attributes
the whole tier:

| | classes | rows |
| --- | ---: | ---: |
| the class's own line is right; the rows are inner expressions | 116 | 239 |
| the class's own line is wrong | 27 | 27 |
| no `place(StructClass)` at all -- a top-level fn or a `reify` | 13 | -- |

Per bucket, the count of rows that are a class's *own* line: `nothing placed` 13
of 20, `hoisted or filtered` 3 of 5, `skipped, output past the line` 3 of 44,
`not unique` 2 of 16, `cut applied still wrong` **2 of 46**, and 0 of the 19
`key absent`, the 36 `not cuttable` and the 3 `key never reached the map`.
**So the 46 that were the least diagnosed are almost entirely inner
expressions**, and no rule about where a class is placed can reach them; the
placement causes still hold, but they are causes about the expressions inside a
correctly placed body.

**The 27 whose own line is wrong break down as 3 whose text is absent from the
body, 2 whose text is not unique, 1 skipped because the output was already past
the line, and 21 whose key could not be matched at all.** Of those 21, 18 were
pinned once and never re-placed, so the placement was made and the key in the
map is not the text `place` was called with -- `CloiureSugar.rekey` renames a
key when a fold rewrites the text, and the join by the pre-sugar text cannot
follow it. **The join is sharp for the class and still soft for the key**, which
is the next thing to fix in the instrument: log the key after `rekey` as well as
before.

### The 35 ambiguous keys, characterised (2026-09-04)

12 are **absent** and every one is a macro fold's own expansion:
`(if temp__2__auto__ (let [s temp__2__auto__] ...) nil)` for `if-let` and
`when-let`, `(.close ^java.io.Reader r)` for `with-open`, `(nth vec__2 1 nil)`
for destructuring. The fold replaces the node, the placement key is the text the
node had before, and `rekey` only remaps a node that still carries its `src`,
`start` and `end`. **The named fix is that a fold which builds a replacement node
must carry the span of the node it replaces**, and it is one edit per folder in
`CloiureSugar`.

17 are **not unique and compound** -- `(.sym p)` and `(println "Warning:
protocol" ...)` twice in one body, at one line each, so there is no second line
to pair the second occurrence with.

6 are **not unique and a bare symbol** -- `out`, `in`, `bout` in
`cloiure/java/io.clj` and `cloiure/java/shell.clj`. The compound-form guard
excludes these deliberately and correctly: a symbol's occurrences are substring
matches rather than the sites the lines came from. With one recorded line they
are unplaceable by any rule keyed on text, and they belong with the rows that
need a different emission rather than a different placement.
## The clearing store's standing +35, named (2026-09-04)

**It is 79 classes, 129 clearing stores we emit that the reference does not and
94 the reference emits that we do not, and the largest single cause is a `recur`
we write once per branch where the source writes one after the branch.**
`test/classify/cdelta.py` is the partition, measured at `c262bb9d` over the 2717
classes both builds name; each class is grouped by the marker its `javap` delta
carries, and every class is in exactly one group.

| group | classes | net | extra | missing |
| --- | ---: | ---: | ---: | ---: |
| `RECURDUP` -- ours writes a recur the reference shares | 15 | **+78** | 78 | 0 |
| `STMTIF` -- `+astore_0 -aconst_null -pop` | 12 | +14 | 14 | 0 |
| `OTHER` | 17 | +7 | 16 | 9 |
| `DISCARD` -- a `nil` the reference binds and clears | 18 | -5 | 14 | 19 |
| `RECURSHARE` -- the reference writes a recur we share | 4 | -8 | 0 | 8 |
| `RECURDUP+PRIM` | 3 | -21 | 0 | 21 |
| `PRIM` -- the counter is `int` on one side and `long` on the other | 10 | -30 | 7 | 37 |

**`nop nop athrow` is ASM's mark for a basic block nothing reaches**, and that is
what identifies `RECURDUP`. `MethodWriter.computeAllFrames` fills an unreachable
block with zeroes and terminates it with `-65`, which is `ATHROW`
(`cloiure/asm/MethodWriter.java:946`), so the sequence cannot be written by
`Compiler` and can only mean our emitted source produced code nothing reaches.
`cloiure/core$refer` is the worked case: **1 `loop` and 5 `recur` sites** in the
emitted `.clj`, three of them rendering as `goto 451; nop; nop; athrow` at the
same label where the reference reaches that label by falling through once.
Cloiure clears a loop local read in tail position feeding a `recur`, so **each
duplicate carries its own clearing stores** -- `core$add_annotations` is +13 and
re-emits `astore_3; astore 4; lstore 5; lstore 7` per arm where the reference has
a single shared `goto`.

**`RECURDUP` is the arm-continuation seam again, seen from a third side.** It is
the same fact as `STMTIF`, as the lengthening cut in `doc/DEAD-ENDS.md` and as
`core$filter$fn__2`, whose emitted `(loop [i 0] (if (< i n) ... (chunk-cons
(chunk b) ...)))` puts the loop's exit continuation *inside* the loop -- where
`Compiler`'s clear-path analysis then refuses to clear `b`, `s` and the `^:once`
closure field, because a read inside a loop can be re-entered. It is not a
separate target; it is a fourth witness that the seam is where the work is.

**`PRIM` is 13 classes and -51 between its two groups, and it is a `dotimes`
counter typed `int` where the reference types it `long`.** `i2l; lstore 18`
against `istore 18` in `core$generate_class$emit_forwarding_method__1`. Cloiure
never clears a primitive, so the type of the counter moves the count without any
scope moving at all; `core$generate_class` alone is -18.

**`^:once` is intact and is not part of the gap.** The closure-field clear
`aconst_null; putfield` is gated purely by the `:once` metadata on the `fn*`,
and it counts **298** in the reference against **299** in the round -- so every
one of the 79 is local clearing, and the missing `aload_0; aconst_null;
putfield pred` inside `core$filter$fn__2` is the clear-path analysis refusing,
not a lost annotation.

## `test$run_test`'s two extra slots, and the 8 that move both ways

**`test$run_test` is a `try` nested where the reference puts it beside.** Both
sides have the same two exception-table regions, `42-70` and `178-201`, and
`LocalVariableTable`s that agree entry for entry, so nothing named moved. The
`+2` is `Compiler.TryExpr.parse`'s two anonymous slots -- it takes a `retLocal`
and a `finallyLocal` with `getAndIncLocalNum()` and gives neither a
`LocalBinding`, so no debug entry records them. The reference gives the second
`try` slots 4 and 5, reusing the first's after `NEXT_LOCAL_NUM` is restored; the
round gives it 6 and 7, which is what nesting the second inside the first costs.

**Of the 8 classes with both a longer and a shorter scope, 7 are one relocation
read from both ends.** `core$filter$fn__2`, `keep$fn__2` and
`keep_indexed$keepi__1$fn__1` are `ours-longer=1 ours-shorter=6` with the one
longer being the chunk element (`v` 41->57, `x` 26->35): moving the loop's exit
continuation into the loop lengthens the body and shortens everything the body
displaced. `pprint$pprint_condp$fn__1`, `pprint_defn$fn__1` and `pprint_ns$fn__1`
are the same shape with `cf__2__auto__1` at `10->330`, `10->90` and a couple of
`format_in` entries shrinking, and `pprint$write_tokens` has a `doseq`'s
`seq_1`/`chunk_1`/`count_1` all +186 against three shorter. **`cloiure/core/Vec`
is the one that is not resolved**: 4 longer and 4 shorter of comparable size with
no single dominant relocation, and it was not read further.
## Where a `let` opens and closes, which is `ATTR`'s `RANGE` and more (2026-09-04)

**The `ATTR` tier's `RANGE` 16 is the `LocalVariableTable` view of one decision
the emitter makes badly, and the same decision is visible in three other
attributes.** A Cloiure `let`'s scope end is a syntactic fact -- `LetExpr`
marks `end` after the body and before it visits its bindings -- so a `let`
closed in the wrong place moves the entry's length and nothing else when the
code either side is unchanged. That is `RANGE`. When the move crosses an
argument boundary it also moves an evaluation, which is `ORDER`'s 15 body
relocations in the `CODE` tier; when it moves the last read it also moves
Clojure's clearing store, which is `residue`'s LOST-CLEAR 20 and EXTRA-CLEAR 17.
All four carry the same both-signs signature: `RANGE` is 10 ours-longer against
6 shorter.

**Both directions come from `CloiureBody.oneExprent` and neither has a cheap
fix.** Too late is its own line -- `"(let [" + name + " " + init + "] " + out +
")"` puts the entire continuation in the body, so `core$print_tagged_object`'s
`c@36+58` becomes `36+138`. Too early is the emitter placing the `let` at the
narrowest expression that contains every use, so `genclass$the_class`'s
`(let [strx (str x)] (RT/classForName ...))` becomes `(RT/classForName (let
[strx ...] ...))` and closes six bytes early.

**The evidence for both is exact -- the reference's own `start` and `end`.**
What stops a rule is that the continuation reaches `oneExprent` as one string
from `rest.get()`: closing the `let` early means splitting that string at a
bytecode offset, and re-opening it late means the reverse. `doc/DEAD-ENDS.md`,
"The mirror of the `let` hoist does not sink", is what reaching into
`rest.get()`'s result has already cost -- 7 classes opened, none closed, because
nobody enumerated the shapes a continuation can take. A rule here wants the
split made where the continuation is still a list of statements, not after it
has been printed.

**And it needs a counter that sees what it breaks.** A scope end that moves
changes which local Clojure clears, and every one of those 57 `residue` classes
already differs, so the verdict-per-class is blind to it. Count `aconst_null`
followed by a store on both sides, before and after, the way `verify.sh` counts
the reflective call sites.

## The four `ORDER` classes the top-form merge does not reach (2026-09-04)

`instant$fn__2` is a `def` whose value is `((fn [] (let [dim-norm ...] (let
[dim-leap ...] ...))))`, so `CloiureWriter` renders it through the `Def`
branch's two-argument `sugared` -- no `Top`, no `places`, no `SPLITS`, and so no
`merged`. The `Top` is in scope at that call site and carries all four, so this
is one argument away; what stops it being free is that the four-argument `top`
also runs `rekey`, which no `def` value has ever run, and that is a change of
unknown radius rather than a merge.

`core/server$start_server$fn__2$fn__1` moves `G__2` from the innermost group to
the fifth position, and `pprint$fn__27$fn__1` and `$fn__40$fn__2` interleave two
groups rather than nesting them -- `merged` flattens adjacent pairs and none of
these three is an adjacent pair.

## Resugaring `defn`, and why it is the largest thing on the board (2026-09-05)

**79.5% of the clj half's instruction mass is one construct, and only a `defn`
resugar reaches it.** `doc/FRONT.md`, "The front by instruction mass", has the
measurement and the two lines of `Compiler` and `LispReader` that make it exact.
The short form: our `def` writes `:arglists '([x] [x y])` in the text, the
reader attaches `{:line :column}` to that list, and `emitValue` then pays a
constant map and an `IObj.withMeta` for it; `defn` builds the same list with
`(sigs fdecl)` at macroexpansion time, and a list the reader never saw has no
metadata to emit.

**What a resugar has to fold.** `(def ^{:arglists '(...) :doc "..." :added
"..."} name (fn* ([a] ...) ([a b] ...)))` back into `(defn name "..." {:added
"..."} ([a] ...) ([a b] ...))`, dropping exactly the keys `defn` regenerates --
`:arglists` always, `:doc` into the docstring position, `:line`/`:column`/`:file`
never present in the text -- and keeping every key it does not. The `(. (var
name) (setMacro))` suffix pairs with `defmacro` the same way, and `defn-` is
`defn` with `:private true`.

**Four hazards, each of which has bitten something else here already.** It
changes every `def` in every file, so the **line placement** map moves under it
and the `SHIFT`/`desc-both` families move with it. `defn` and `defmacro` consume
reader gensyms the expanded `def` does not, so **generated class names** move --
that is the fn-class-name family of 2026-09-02, and `Compiler.genName` makes it
positional rather than global, which should absorb it, but it has to be
measured. `defn` **asserts** on its arguments, so a `def` shape it would reject
must stay a `def`. And the first ~130 lines of `cloiure/core.clj` are
hand-written `def` forms that predate `defn` and must come back as `def`: the
reference's own 37 quoted lists and 692 `withMeta` calls are largely those, so a
resugar that fires there makes the file *worse*.

**Do not attempt it as a patch.** It is worth more than everything else on the
front combined and it is a multi-round change with its own gate; the honest
sequencing is to land it against `mass.py` and `dsize.py` rather than against
`differing=`, which will move in both directions while it settles.


### The fold-span fix is already in the tree, and it cannot reach the absent keys (2026-09-05)

**`CloiureSugar.carry(was, now)` already copies `src`, `start` and `end` from the
replaced node onto the replacement**, and `rewrite` calls it at all seven fold
sites -- `destructure`, `ifLet`, `withOpen`, `andOr`, `cond`, `doseq` and
`closure`. It fires: instrumented over the module at `class=2720 differing=538`,
`rekey` renames **2696** keys, 21 of them from a `(let [temp__2__auto__ ...] (if
temp__2__auto__ ...))` to a `(when-let ...)`. So the rule "a fold that builds a
replacement node has to carry the span of the node it replaces" is not a missing
rule; it is a rule that has been there and does its job.

**Not one of the absent keys is renamed by it, and the reason is structural.**
Logging every `rekey` rename alongside every placement the cutter looks up, all
86 absent-key rows read `not renamed`, and they fall into two shapes neither of
which `carry` can address:

- **The key is on a node the fold dissolves rather than replaces.** `ifLet`
  replaces the outer `let`; the placement is on the inner `(if temp__2__auto__
  (let [t temp__2__auto__] (impl t)) nil)`, which after the fold is not a node at
  all. `carry` gives the new `when-let` the *let's* span, which is right and
  already happens; the `if`'s span has nowhere to go. Remapping it onto the same
  replacement would collide with the root's own placement and `agree` would void
  both, which is worse than losing one. 13 rows, plus 9 more `(if ...)` of the
  same shape.
- **The key is on text the fold deletes.** `(.close ^java.io.Reader r)` for
  `with-open` (8), `(nth vec__2 1 nil)` for destructuring (5), `(chunk-rest
  seq_1)` and `(first seq_1)` for `doseq`/`for` (6), `or__1__auto__` and
  `and__1__auto__` for `andOr` (7). The macro's expansion writes them and the
  macro's source does not; there is no node to carry a span to.

The remainder are singletons: a var-quote key such as `#'cloiure.core/=` that
direct-linking resugars away (11 across 11 classes), and about 30 one-offs.

**So the family is closed as unreachable by this route.** What it would take
instead is a placement keyed on position rather than on text, which was priced in
"One text placed at two lines" and declined for a reason that has not changed:
the sentinel leaks into `CloiureBody`'s own several hundred string predicates,
not merely into `CloiureSugar` and `CloiureNs`.

### `differing=` and instruction mass rank this front in opposite orders (2026-09-05)

`test/classify/mass.py` over the 538 differing classes at `ca474d9d`:

```
classes=538 total-delta=29078
 23041  79.2%   18 classes  META      a list constant our text writes carries reader line/column
  2643   9.1%   22 classes  RECURDUP  ours writes a recur the reference shares
  2231   7.7%  454 classes  OTHER
   836   2.9%   24 classes  SLOTS     loads and stores only
   225   0.8%   16 classes  SYNTAXQUOTE  one extra Symbol constant
   102   0.4%    4 classes  RECURSHARE
```

`cloiure/core__init` alone is **20586 of the 29078**, 70.8% of the whole delta in
one class. The line half this thread has been working -- 156 `desc-both` classes
carrying 266 rows -- lives almost entirely inside the 454-class `OTHER` band that
holds 7.7% of the mass. Both numbers are real and they answer different
questions: `differing=` is how many classes are not byte-identical, mass is how
far from identical they are. **Report both, and do not let a rule that closes 12
classes of the tail be compared against one that closes one class of the head.**
### `defdirectives` is not invertible, and the criterion that says which macros are (2026-09-05)

**`cl_format__init`'s COUNT `+72` is not the `(defdirectives ...)` expansion.**
It is exactly the 72 class literals in that file's directive table rendered as
`RT.classForName` calls -- 49 `java.lang.Integer` and 23 `java.lang.Character`
-- and removing them takes the class's `LineNumberTable` from 153 to **81, the
reference's count**. `doc/DEAD-ENDS.md`, "The class literal is right output and
costs 12 classes", has the rule and what it costs. So one of the three things a
`defdirectives` resugaring was expected to collapse was never its.

**The resugaring itself is out of reach, and the reason is the macro's
template.** `defdirectives` is
`` `(def ^{:private true} directive-table (hash-map ~@(mapcat
process-directive-table-element directives))) ``. The class files record the
*expansion*; the only trace that a macro ran at all is that a generated form
carries the macro call's line while its arguments keep their own --
`pprint$fn__26` is `[1327, 1367..1371]` where 1327 is the `(defdirectives` line
and 1367 the argument's. That says a macro was used. It does not say **which**,
and to emit the call back you must invert `mapcat
process-directive-table-element` -- an arbitrary user function run at
macroexpansion time, whose output is all the class file keeps. No evidence in
the class file distinguishes it from any other function with the same image.

**The general criterion, which is the useful half.** A macro is invertible from
its expansion when its template is a syntax quote whose unquotes name
**only its own parameters** -- `~x`, `~@body` -- so the template can be matched
against the expansion and the parameters read out of the match. Every macro the
emitter already inverts is of that shape: `and`, `or`, `doseq`, `with-open`,
`if-let`, `when-let`, `#()` and the syntax quote itself. `defn` is too, which is
why a `def` + `fn*` fold is reachable. `defdirectives` is not, because `~@(mapcat
f directives)` splices the result of a **call**, and a call is a one-way
function on this evidence. **This was first written as an equivalence -- "exactly
when" -- and the "only if" half is wrong**: `loop` unquotes three calls and is
invertible, because each of them only rearranges elements that reach the
expansion verbatim. The entry dated 2026-09-06 below has the corrected form,
which asks about the elements rather than about the `~`.
The criterion is mechanical and it can be read off
the macro's own emitted body, which the unit already carries -- `pprint
$defdirectives` renders at `cl_format.clj:1321` -- so a future rule could decide
per macro rather than per name.

**The second reason not to build the specific one.** Every macro inverse in the
emitter today is for a `cloiure.core` macro, which is part of the language a
Cloiure decompiler has to know. A rule matching `(def ^{:private true}
directive-table (hash-map ...))` with `:directive`, `:params`, `:flags`,
`:bracket-info` and `:generator-fn` keys would be keyed on **one user program's
identifiers**, in one file, and would fire nowhere else in the corpus. The
family it would close is 27 classes; `doc/DEAD-ENDS.md` prices every other route
to them at unreachable.
## The seam's 425 near-misses, scored and partitioned (2026-09-05)

**The 130 are closed and the 295 were never a defect.** The previous entry left
"the 295 and the 130 need a second discriminator" as the open question and
supplied the population to score one against. Re-dumped with every candidate
predicate computed at the seam rather than reconstructed from a truncated column,
the answer is that the two tiers have nothing in common.

**The 130 are two sites, and both were dropping a statement.** They are
`cloiure/core$generate_class$emit_forwarding_method__1` (128 rows) and
`cloiure/pprint$end_block$fn__1` (2), the row counts being `attempt`'s retries
rather than distinct sites. In both, `ifCore` judged the kept arm not to fall and
appended the continuation to the arm that does, so the continuation ended up
inside one arm of an `if` whose other arm reaches it in the graph:
`(. gen (returnValue))`/`(. gen (endMethod))` in one,
`(setf :logical-blocks (:parent lb))` in the other. `reaches(kept, fallTo)` is
the discriminator, it selects those 130 rows and **nothing else in the 7941**,
and the rule is in `doc/RULES.md`.

**The 295 are 13 distinct sites in 7 classes and most of them are already
right.** 256 rows are one site in `cloiure/core$generate_class`, whose
`(if init A (if (= pclasses super-pclasses) B (throw ...)))` is the source's own
shape; 16 are the `DEAD` hoist, priced at 0; the rest were read one by one in
`doc/DEAD-ENDS.md`. **No text-shaped discriminator reaches any of them without
admitting hundreds of correct declines**, and the three that were scored are
recorded there with their numbers.

**What is still open here.** Nothing in this family. The seam's remaining
customers are the ones the previous entry named -- `BOUND-NOT-POPPED`'s 6, the
`DEAD` hoist's 17 and the second guard of a two-guard form -- and every one of
them is an arithmetic question rather than an evidence question: the classes they
reach differ for other reasons too, so each is worth 0 on `differing=` until the
last of those reasons is closed. This rule is worth 0 on `differing=` for exactly
that reason and was landed anyway, because both sites were emitting source that
drops a statement and no measure in the project could see it.

**And mass does not rescue it, which is worth knowing before ranking this front
by mass alone.** `differing=` and instruction mass rank the clj half in nearly
opposite orders, so a continuation hoisted out of an arm looked like a candidate
for being worth far more than its class count. Measured with
`test/classify/mass.py` over the same 538 classes it is **29078 to 29077**, a
single instruction: `pprint$end_block$fn__1` goes 2 to 0 and reaches
instruction identity, and `core$generate_class$emit_forwarding_method__1` goes
45 to 46 inside a delta dominated by 27 `aconst_null` and 26 `astore` in the
reference against 12 and 13 in ours. **The mass in that class is a different
defect** -- the reference binds locals our emission does not -- and it is the
one to attack there, not the continuation.

**The `ce.reached` question the rule works around, and what a real fix would
need.** The 130 exist because `ifCore` computes `elseFalls = ce.merge == null &&
ce.reached` and `ce.reached` is false for an arm the class file says falls
through -- `CUTB` instrumentation over `cloiure/core$generate_class`'s 20-class
group gives `elsnull=false hop=false rest=false jump=0 cereached=false
cemerge=null ef=false tf=true` at the site. Where `reached` loses the fall is not
established; the render-time rule above corrects the emission without touching
it. If a later round wants the underlying answer, that CUTB print plus the same
20-class group is seconds per iteration and is the instrument to start from.

## `emit_forwarding_method`'s 13 missing clears are the loop's continuation (2026-09-05)

**It is neither the clearing rule misapplied nor a duplicated continuation, and
the class file says which in one line.** `cloiure/core$generate_class$emit_forwarding_method__1`
carries **17** `aconst_null; astore` pairs in the reference and **4** in the
round, and the 4 are exactly the ones before offset **218** -- every clear after
that offset is gone. 218 is where the `dotimes` loop begins.

**The emitted `(loop [i 0] ...)` is 2145 characters and swallows the rest of the
function.** `(.visitCode gen)`, the whole `(if (> (count pclasses) 18) ...)` and
the `(. gen (returnValue))`/`(. gen (endMethod))` pair all sit in the loop's exit
arm, where the source writes the `dotimes` as a statement and continues after it.

**Cloiure then cannot clear any of them, by construction.** `LetExpr` with
`isLoop` pushes a fresh `CLEAR_ROOT` (`Compiler.java:7331` and `:7356`), and
`LocalBindingExpr`'s constructor sets `shouldClear` only when
`this.clearRoot == b.clearPathRoot` (`Compiler.java:6854`). A local bound outside
a `loop` and read inside it therefore never gets a clearing store. Putting the
continuation inside the loop suppresses **every** clear from that point to the
end of the method -- 13 of them here, which is `cdelta.py`'s whole entry for this
class and the largest single row in its `OTHER` bucket.

**The fix already exists in the tree and is reached today only by accident.**
`loopValue(d, stats, i, k, after, hold, strand)` has a `hold` mode whose exit
returns `"nil"` and which emits `"(do " + discarded(form) + " " + seq(...) + ")"`
-- the continuation *after* the loop, which is the source's shape. It is used
only when the unheld attempt strands a `recur`. Trying it first, prototyped and
probed on the 20-class `core$generate_class` group, takes that loop form from
**2145 characters to 112** and puts `(.visitCode gen)` and everything after it
outside the loop, exactly as the original has it.

**What is not measured, and it is the whole of what is left.** The prototype is
in `.tmp/patch-clearing.patch` and has been run on one isolated group
only. Preferring `hold` for every loop is a wide change -- it reshapes every
`loop` in the clj half that has a continuation -- and it needs a round for
`differing=`, `clears.py` for the front-wide 129-extra/94-missing gap,
`cljsubst.sh` and `behave.sh`. It is also too blunt as written: `hold` should be
preferred only where the unheld render put the continuation *inside* (`uses == 1`),
and the current prototype tries it for every loop including those that open no
`(loop [` wrapper at all. Threading a `uses` out-param through the inner
`loopValue` is the shape that wants building before the round is spent.
## The 453 `defn`s `core.clj` cannot have, and what stands in the way (2026-09-05)

**One unrecoverable four-character body holds back 83% of the `defn` resugar.**
`cloiure/core.clj:221` binds `assert-valid-fdecl` to `(fn [fdecl])` and
`:7712` rebinds it to the real validator; the AOT writes one
`cloiure/core$assert_valid_fdecl.class` and the second write wins, so
`core__init.load()` reaches the same class from offset 704 and offset 27254 and
nothing in the build records what the first one was. The round emits the real
validator at both sites, and `defn`'s macroexpansion calls it, so a `defn` can
only be written once `empty?` (`:6383`), `remove`, `seq?`, `map`, `str`, `seq`
and `vector?` are all bound. That is the last 23% of the file: **91 defs pass,
453 do not**.

**Three routes, and none of them is free.** *Invent the stub* -- emit `(fn [&
_])` for the first of two same-named defs bound to one class -- which is a
placeholder in the sense `CLAUDE.md` forbids, and would be wrong for any
duplicated def whose first body is not a no-op. *Recover it* -- the AOT could
be made to name the second class `core$assert_valid_fdecl__1`, which changes the
reference build and so changes the question rather than answering it. Or *emit
the file so the stub is not needed*, by teaching `writeBootstrap` to hold a
resugared `defn` back only when its own macroexpansion would touch an unbound
var, which is what the current gate does and is already at its limit.

**The honest reading is that this is a boundary of the round-trip rather than a
bug.** Two `def`s of one name in one file, compiled ahead of time, leave one
class; the first body is gone from the artifact the decompiler reads. Every
other consequence of that loss has been invisible because nothing called the
var; `defn` is the first construct that does.

## The `META` residue outside `core.clj`

**`repl__init` carries 21 more `IObj.withMeta` calls than the reference and
none of them is a quoted list.** The emitted `cloiure/repl.clj` has one `'(`
against the original's zero and one surviving `:arglists`, so the `defn`
resugar is already doing its work there; what is left is constants that are
`IObj`s with metadata for some other reason. The sites seen are type-hinted
symbols -- `Symbol.intern "el"` then `RT.keyword "tag"` then `Symbol.intern
"StackTraceElement"` -- which `LispReader.MetaReader` gives `{:tag ...}` and,
because it adds line and column only `if (o instanceof ISeq)`, nothing else. So
both sides should pay the same and the asymmetry is unexplained; it was not
chased further. `cl_format__init` 235, `main__init` 235 and `core/server__init`
126 are the other three worth reading first.

## The loop-continuation hoist, finished but unmeasured (2026-09-05)

**The scope clause is in and the rule is `shape ok`; what has not run is the
round.** `loopValue` now threads a `boolean[] inside` out of the inner render,
set when `uses == 1 && vector != null` -- the unheld render put the continuation
inside a `(loop [` this call opened -- and prefers `hold` only then. The `held`
branch renders the continuation first and **refuses when it mentions one of the
loop's own binding names**, which is the clause `(seq ret)` forced: a
continuation that reads a loop binding *is* the exit arm, and hoisting it puts
the symbol out of scope. `mentions` is a whole-symbol match against the existing
`symbolChar`, and the names are collected where `vector` is built.

**It is the same predicate `test/classify/loopscope.py` implements**, which is
why it can be validated from an emitted tree without an AOT: run the scan over a
decompile and it should report **0** continuations that mention a loop binding,
against 98 of 159 before. Two adoptions were needed to reach `shape ok` -- the
decompiler wraps `loopValue`'s tail in an `else` and renders `mentions`'s
`while` as a `for` -- and both are in the patch.

**Order of evidence when it runs**, and the reason for the order:
`grep -c 'Caused by' build/rounds/1/build/aot.log` first, because that is the
only number that saw the last version fail while 45 emitted files read
correctly; then `test/classify/clears.py` **front-wide** against a baseline from
a *finished* round, because the `CLEAR_ROOT` mechanism predicts clears recovered
in classes the rule did not target and that is the strongest confirmation
available; then `mass.py`; then `differing=`, which may not move.

**The baseline is `fb93e040`'s and master has moved**: `clears.py` 14627
reference / 14647 round over 2717 classes, `cdelta.py` 68 classes with extra 114
and missing 94, `emit_forwarding_method__1` at 17 clears against 4. A `defn`
resugar took 8.9% off the front's instruction mass in the same window, so
re-derive on the current master rather than assuming these carry.

The patch is `.tmp/patch-holdfirst.patch`.
## A quoted constant that carries reader metadata comes back as code (2026-09-05)

**The rest of the non-`core` `META` family is one shape: a collection constant
whose members carry `{:line :column}` is rebuilt at load time instead of being
written as a quoted literal.** `cloiure/repl.clj:73` is the whole of
`repl__init`'s remaining 797 instructions of delta. The original is

```
(def ^:private special-doc-map
  '{monitor-exit {:forms [(monitor-exit x)] :doc "..."}
    ...})
```

one quoted map, which `emitValue` writes as a single registered constant, paying
one `withMeta` per inner list for the `{:line :column}` the reader gave it -- 19
of them in `repl__init`. The round emits

```
(def ^{:private true} special-doc-map {'monitor-exit {:forms [(.withMeta ^cloiure.lang.IObj (list 'monitor-exit 'x) {:line 43 :column 27})] ...}})
```

which is *correct*: the constant really does carry `{:line 43 :column 27}`, read
out of the reference's own constant, and `(list 'monitor-exit 'x)` really does
build that list. But it is **code** rather than a constant, so `load()` runs it,
and the whole map is a runtime `RT.mapUniqueKeys` instead of a `getstatic`.

**Emitting `'(monitor-exit x)` instead would make it a constant and would change
its value.** The reader attaches line and column from *our* file's position, and
while the placement machinery already tries to put a form on its original line,
nothing controls the column -- `{:line 43 :column 27}` would become `{:line 43
:column <wherever the emitter put it>}`. So the choice is between a constant
with the wrong column and code with the right one, and the second is what the
emitter picked. Which is cheaper is a measurement nobody has taken: the
constant form is about two instructions per site against about twenty.

**The way to have both is to emit the quote and pin the column**, which the
placement pipeline does not currently model -- it places lines, not columns.
That is the shape of the fix and it is not small. `cl_format__init` 235,
`main__init` 235 and `core/server__init` 126 are the next three to read; each is
a `def` of a quoted table in the same style.


## No discriminator at the seam separates the 295, and `reaches` extends to none of them (2026-09-05)

**Closed on 2026-09-07, and the closing argument is about the class files rather
than about the probe.** The population re-derived at `af487576` is 1621 sites in
588 classes, and 1441 of them (88.9%) live in classes whose instruction
multiset already matches the reference -- 487 classes byte-identical outright.
A cut at this seam adds an `aconst_null; pop` pair, so at those it can only be a
loss. At 1415 of the 1621 the falling arm is the one-byte `pop` of Clojure's
`ifnull` path and **no `goto` in the method targets the offset past it**, which
in `IfExpr.doEmit`'s shape means the continuation is the source `if`'s own else
arm and `(if cond CUT KEPT)` is already what was written. `doc/NOTES.md`,
"The 1621-site wall at `ifCore`'s continuation seam is the source form", and
`doc/tables/2026-09-07-seam-wall-1621.md`.


**Scored from one instrumented decompile on `8636b8b6`: 7888 sites reach the
seam's decision point, 151 fire and 7737 are untouched.** The probe records
every signal the site carries -- whether the falling arm *is* the cut,
`nilPop(then)` and `nilPop(els)` separately, the two subtree sizes,
`bareThrow` on each side, `reaches(kept, fallTo)`, and whether both arms end in
the same `(recur ...)`.

**`reaches(kept, fallTo)` is false at every one of the 7737, and at all 4928
`cloiure/core$generate_class` sites.** It selects master's 130 exactly -- all of
them `iscut=false` -- and extends to nothing. The answer to "does it reach the
`generate_class` population" is **0 of 4928**, by count rather than by argument.

**Of the 7737 untouched, 7442 are declined by positive evidence.** 609 have
exactly one side a bare `throw` but `nilPop = 0`, so the class file carries no
discarded `nil` and the source really did write the nested form -- those are the
16 classes an earlier attempt regressed by firing anyway. 6833 have neither side
a throw and `nilPop = 0`. Both clauses of the guard rule therefore do work:
`bareThrow` alone would fire on the 609 and be wrong, and `nilPop` alone cannot
say which side the guard is on.

**The remaining 295 carry no site-local evidence at all, and the split `nilPop`
proves it.** All 295 read `nilPop(then) > 0` and `nilPop(els) = 0` -- **295 of
295, with no exception in either direction** -- and their median subtree sizes
are **22 statements for `then` against 1 for `els`**. The discarded `nil` is not
this `if`'s; it belongs to one of the nested `if`s inside a large `then` subtree.
If it were evidence about this site it would land on the empty side sometimes,
and it never does. Every one of the 295 is identical on `iscut`, `bareThrow` both
ways, `reaches` and the shared-`recur` test, and **256 of them are
`generate_class`**, with `refer` 12 and four classes at 8 or 2.

**So the front is closed at the seam.** Three rules run there -- the guard cut,
master's suffix cut and the shared-`recur` hoist -- and between them they take
every site where the input distinguishes the two source shapes. What the 295
would need is not another predicate over these signals but a *site-local* fact:
whether the `aconst_null; pop` lies inside this `if`'s own bytecode range rather
than inside its subtree. That is the `IfHelper.recordJumpOffsets` move --
`CLAUDE.md`, "Key a recorded fact on a bytecode offset, not on a statement" --
and it would also make `nilPop` itself exact, which the numbers above say it is
not: it is right at the sites where `els` is empty and a subtree artefact
everywhere else.
## What `classLiteral` collides with, and where the fix belongs (2026-09-05)

**It is not `merged`'s keys.** `SPLITS` and `MERGES` are pairs of
`LocalVariableTable` names and `Form.mark` is the reader-macro prefix; none of
the three is a function of rendered text or of its length. What depends on our
output is **which two `let`s end up textually adjacent**, because `merged`
flattens every adjacent pair `SPLITS` does not name. Removing an intervening
form makes a pair adjacent that `SPLITS` was never asked about, and the answer
for an unasked pair is "merge".

**The sign of `io$fn__48`'s swap says the collision is upstream of `merged`.**
`buffer` and `in` are bindings of one source `let` and share an `end`, so
`recordSplits` puts them in one run and names no split between them; `merged`
therefore merges them in whatever nesting `CloiureBody` emitted, and a swap
means `CloiureBody` emitted the two in the opposite order, not that `merged`
refused. **The decision that has to become structural is which of two
same-`end` bindings nests outside**, and the evidence for it is already read --
`recordSplits` has both starts in hand and throws them away after computing the
run boundaries.

Two ways to spend that, neither built:

- Order the merged binding list by LVT `start` inside `merged`. Structural by
  construction, and **unsafe as stated**: our emitted initialisers may reference
  each other in our order, so reordering can capture. It wants a dependency
  check first.
- Make `CloiureBody` emit same-`end` bindings in LVT `start` order at the point
  it builds the chain, which is where the capture question is still answerable
  against the exprent tree rather than against text.

Flipping `merged` to require positive `MERGES` evidence was tried and is in
`doc/DEAD-ENDS.md`: `differing=538 -> 552`, 0 closed and 14 opened, because
`CloiureSugar` invents `let`s while resugaring -- `vec__`, `seq__`, `first__`,
`and__1__auto__`, `temp__` -- that no table pair can name.

## `cljround.sh`'s byte line moved 114 to 113 and it is not the noise floor (2026-09-05)

**`clojure/string$replace_first_by` is the class and `peeled` is the cause. The
first reading of this thread named `string$escape` and was wrong; the
correction is below.**
`cljround.sh` read `byte identical 114, differing 3` and `byte baseline 41: 38
now match` through the round that landed the shared-`recur` hoist; it now reads
**113, differing 4** and **37 now match**, with the control clean at `117 byte
differ=2 instruction differ=0` and `0 newly differ` on both baselines -- the four
differing classes are `string$escape`, `string$replace_first`,
`string$replace_first_by` and `zip$up`, all four inside the recorded baseline of
41, so nothing regressed against the file.

**It reproduces and it is not mine.** Two consecutive runs give the same 113/4,
so it is not the one-in-six flake `CLAUDE.md` records. Reverting the
`nilBetween` clause alone, rebuilding and re-running gives **113/4 and 37 now
match unchanged**, so the move came in with the three rules that landed in the
same window and took the front's mass from 29078 to 25041.

**Attributed on 2026-09-05 by bisection, and the first reading was wrong.**
Making each of the window's four rules inert in turn, with the control floor read
as `117 classes, control byte differ=2 instruction differ=0` in every run:
`peeled` disabled gives **114 / 3 / 38**, and disabling `quotedList`, `metable`
or `splitRecur` gives 113 / 4 / 37 unchanged. **`string$replace_first_by` is the
only class that moves**; `escape`, `replace_first` and `zip$up` are differing in
all five builds.

**`string$escape` was never made byte-identical by the shared-`recur` hoist**,
and the paragraph that said so is retracted. It is byte- *and*
instruction-differing with `splitRecur` disabled as well as enabled, because its
test is `if-let`'s `temp__NNNN__auto__` and the hoist's `!cond.contains
("__auto__")` guard declines it by construction. The window's whole `cljround.sh`
cost was `replace_first_by`.

**And the peel read `end` as a boolean.** Its gate is `lv.getEnd() < last`; `rep`
is `61:105` against a `last` of 112, so it passes, and the peel then closes the
scope at 82. 82 is not 105. The whole `javap -p -c -constants -l` diff is `rep`'s
scope, `61 21` against the reference's `61 44`, plus the pool indices the
reordered `LocalVariableTable` shifts -- the instructions are identical and the
class is not in `differing.u`. So the table the peel exists to satisfy is the one
thing it got wrong, which is why this was worse rather than merely different.

**Closed by `shorterInTail`**: refuse a peel step when the tail it would strip
mentions any local whose recorded scope ends no later than this one's. `buffer`
is `38:105` and `.appendTail m buffer` is in the tail. `pprint$absolute_
tabulation`'s tail is `navigator`, a parameter at `0:265` past its `colnum`'s
262, so the peel's right answers are untouched.
### The `getstatic` four are `PersistentArrayMap/EMPTY` written as `{}` (2026-09-05)

**Measured on master `cb2c2850` and reverted: `class=2720 differing=523 -> 519`,
5 gained and 1 lost, and `cljround.sh` 114 byte identical -> 104.** The mechanism
below is right, the rule is one condition, and the emitted source is more
faithful with it -- and it cannot land, because lengthening a text is not free
when a whole form is written on one line. `doc/DEAD-ENDS.md`, "The class literal
of `{}` costs ten of `cljround.sh`", has the numbers and the cause.



**All four of the COUNT tier's ref-only-`getstatic` classes are one fact, and
the discriminator is already in `CloiureBody`.** `core$array_map` pc 0,
`seq_to_map_for_destructuring` pc 54, `server$io_prepl` pc 79 and
`process$start` pc 165 are every one a `getstatic
cloiure/lang/PersistentArrayMap.EMPTY` that the reference gives a
`LineNumberTable` entry and we do not. The source writes the **field read** --
`core.clj:4391` is `([] (. cloiure.lang.PersistentArrayMap EMPTY))` and
`:4440` is `cloiure.lang.PersistentArrayMap/EMPTY` -- and `CloiureBody`'s field
path renders any `cloiure/lang/*.EMPTY` as the empty *literal*, `{}`, `#{}`,
`[]` or `()`. **The instructions are identical**: `EmptyExpr.emit` and
`StaticFieldExpr.emit` both emit that one `getstatic`, and only the second calls
`visitLineNumber`. So the presence of an entry at the field's own pc is exactly
the evidence, and `this.exactOf(f)` -- which already exists and is already used
twice -- is the test.

**Measured: `class=2720 differing=525 -> 519`, 7 gained and 1 lost.** The seven
are `seq_to_map_for_destructuring`, `server$io_prepl`, `process$start`,
`core$throw_if`, `core$validate_generate_class_options`, `repl/deps$sync_deps`
and `string$replace_first_by`; `core$array_map` is not among them, so it differs
for a second reason as well. **Not landed**, for the one loss and one open
question below.

**The firing count looks alarming and is not.** The rule fires 51 times across
the emitted tree where the shipped `.clj` write `Persistent*/EMPTY` five times
plus one `(. ... EMPTY)`, which reads as 45 wrong until you look at them: the
`PersistentArrayMap/EMPTY` sites are overwhelmingly copies of *one* expansion,
`seq-to-map-for-destructuring`'s own body at `core.clj:4440`, which every
`{:keys [...]}` destructuring inlines. The expansion contains the field read, so
emitting it is right. **Scoring a rule against the source's *text* is the wrong
denominator wherever a macro is expanded**; the denominator is the expansions.

**The one loss is `cloiure/repl/deps__init` and it is not explained.**
`repl/deps$sync_deps` becomes byte-identical and its `__init` stops being so:
the var-metadata array for `sync-deps` comes out three entries shorter around pc
630. `deps.clj` has four firings, three of them the destructuring expansion in
fn bodies and one on the `(defn sync-deps ...)` line itself. Whether that fourth
is inside the metadata map -- where a `{}` really is a literal and the rule
would be inverting a correct emission -- is the next thing to check, and it is
one `javap` of `deps__init.load()` against the emitted line 85. If it is, the
rule wants a guard for the `__init` load method and is then 7 gained, 0 lost.
262, so the peel's right answers are untouched.## `ORDER`, 22 classes with an identical instruction multiset (2026-09-05)

**The `Code` attribute differs, the multiset of opcodes does not, and the delta
mass is zero by construction, so no mass-ranked measure can see this family.**
It appears in the re-partition at `4340bc5f` as its own tier for the first time;
before, the classes were spread across `residue` and `CONSTONLY`.

`cloiure/test/tap$print_diagnostics` is the shape in one hunk. The reference
pushes `ldc "  actual: "; iconst_1; anewarray Object; dup; iconst_0` and *then*
builds the nested `new StringWriter` expression; we build the `StringWriter`
first and the constant and its array after. The source writes the nested form in
an argument of a `str` call and we hoist it in front. That is the same question
the ATTR tier's `RANGE` sub-family asks -- "where does the emitter close a `let`
against where the source did" -- surfacing in the instructions rather than in
the `LocalVariableTable`, because the hoist moves an evaluation across a
constant push.

The 22 are 12 `SAME` on the line table, 6 `PC`, 3 `MIXED` and 1 `COUNT`, so most
of them carry no line evidence at all. Two of them --
`cloiure/core$generate_class$to_types__1` and `$generate_proxy$to_types__1` --
are a `lconst_0; invokestatic; putstatic` triple moved, which is a different
fact from the argument hoist and should be read before the family is treated as
one.

**`cloiure/core/reducers$monoid$m__1` is a named `fn` we emit anonymous**, and
it is the whole of the `ABSENT` tier's round-only/reference-only asymmetry apart
from the priced `assert_valid_fdecl` pair: the reference class is
`reducers$monoid$m__1` and ours is `reducers$monoid$fn__1`, so the enclosing
`reducers$monoid` differs in two `new`/`invokespecial` operands and nothing
else. The stem of the generated class name is the evidence and it is already
read -- `Compiler.genName(basename, stem)` builds `stem + "__" + digits` -- so
what is missing is `CloiureBody` emitting `(fn m [...] ...)` when the stem is
neither `fn` nor one of the macro-generated stems (`iter__`, `m__` from
`monoid`'s own `(fn m ...)`, `loading__auto__`). It is worth one class here and
would want the whole stem population enumerated before it is written, because
`iter__`, `fill__`, `emit__` and `asig__` are all stems the expansions produce
rather than names the source wrote.
## What the `MIXED` partition leaves open, and what each would need (2026-09-05)

**`doc/FRONT.md`, "`MIXED` in the LINES tier", has the counts; this is what each
open cause wants.** The three that are already closed -- `(defdirectives …)` 17,
the `__inliner__` bodies 7, and the position-keyed placement that has been
declined three times -- are not repeated here.

**`a cut fired at that line and the entry still differs`, 32 classes, is the
largest open cause and it needs evidence this project does not currently
collect.** The cut is not filtered, not behind the cursor and not mis-lined: it
fires at the reference's line. What is wrong is *where in the text* it fires.
`cloiure/core$add_annotation` places two keys on line 5599 --
`(add-annotation avec "value" vval)` at position 121 and `"value"` at 142 -- and
nine entries that want 5599 read 5598, so the code they belong to comes from
text before 121. Deciding that needs a map from a `LineNumberTable` pc to the
characters of the emitted text that produced it, which is exactly what
`TextBuffer`'s bytecode line mapping is for on the Java side and which the
Cloiure writer does not build. Until that exists the cause is diagnosable and
not fixable, and a rule that guesses "cut at the earliest hit for a line" was
not measured because the two hits above are the same line and the earlier one is
already chosen.

**`the cut was behind the cursor`, 29 classes, is the ordering question, and it
has now been scored -- see `doc/FRONT.md`, "The cut ordering scored against the
sources".** The paragraph that stood here said 12438 of 15683 cuts die to
ordering and that nobody had scored the pairs; both halves are now settled and
the first was wrong. **10308 of the 12438 want the line the cursor is already
on** and are correct no-ops; **2130 are genuinely lost**; and over the 127
conflicts the source decides, always preferring the earlier cut is **81.9%
right** with no discriminator beating it. This cause stays open as 29 classes of
the tier and is closed as a *lever*: a perfect arbitrator is worth 23 of 127
decisions build-wide.

**`the key does not occur in the emitted text`, 17 classes as a first cause and
10974 placements globally, 31.1% of all evidence.** `cloiure/core$add_annotation`
shows what it looks like: `(chunk-rest seq_1)`, `(recur seq_1 chunk_1 count_1
(unchecked-inc i_1))`, `c__1__auto__` and `temp__2__auto__` are all placed and
all gone, because the `doseq` resugar replaced the chunked-seq expansion they
name. `CloiureSugar.carry`/`rekey` already carry keys across the seven fold
sites and rename 2696 of them; these are the ones a fold *dissolves* rather than
moves, and `doc/DEAD-ENDS.md` records that as priced. What is new here is the
size: a third of the placement evidence is discarded before any filter runs.

**`the key occurs more than once`, 5727 placements globally and 3 classes as a
first cause.** `hits()` takes a key only when `at == text.lastIndexOf(key)`, or
when `SECOND` holds a set of lines whose size equals the number of occurrences.
A key placed at one line that occurs twice in the text has no `SECOND` entry and
is dropped entirely. Placing a cut at the first occurrence is the obvious
candidate and it is a guess; it wants scoring against
`test/corpus/.roundtrip-cache/origsrc` before it is built, not a round.

**`the landing position is not cuttable`, 6 classes and 1113 positions.**
`cuttable` requires the character before the position to be one of `" ([{"` and
the position to be outside a string literal. Every one of the six lands at
position 0 -- the head of the whole form -- which is never cuttable by
construction, so these are placements whose landing walked all the way up.
## The pc-to-characters map, priced -- and the 32 does not need it (2026-09-05)

**The map is buildable and it is not the sentinel design, but the 32 it was
wanted for is a `CloiureSugar` key-transfer defect and would not be decided by
it.** Both halves are measured below.

**What the 32 actually is: 25 of 32 have a macro head with no placement.**
Comparing the first token of the original's line L against the first token of
our emitted line L, for the reference line each class's first wrong entry wants:
**31 of the 32 open with a different form**, and the original's head is a macro
call or reader macro in 25 of them -- `when-let` 5, `#()` 4, `doseq` 3,
`dotimes` 2, `if-let` 2, `with-open` 2, and one each of `cond`, `when`, `or`,
`condp`, `reify`, `fn`, `with-lock` -- with 3 host interop forms and 4 other.

`cloiure/pprint$end_block$fn__1` is the shape and it is exact. The original's
line 466 is `(when-let [cb (getf :logical-block-callback)] (cb :end)))`. Ours
ends line 465 with `… (when-let [cb ` and opens 466 with
`(:logical-block-callback (deref (deref this)))] (cb :end))))`. The cut for 466
fired -- on `(:logical-block-callback …)`, the surviving piece of the `getf`
expansion that still carries the key -- while the `(when-let` head, which
`CloiureSugar` constructed, carries no placement at all.
`cloiure/core$add_annotation` is the same: the original's 5599 is
`(doseq [vval v]`, our `doseq` head sits at the end of 5598 and the cut for
5599 landed on the body call `(add-annotation avec "value" vval)` instead.

**So the missing evidence is not "which characters produced this pc". It is a
placement for text `CloiureSugar` built.** `carry` and `rekey` move a key when a
fold preserves the node that had it; when a fold *replaces the head*, the new
head text has no key, and the cut for that line falls to whichever expansion
piece kept one -- always later in the text, always inside the form. The fix
wants the constructed head to inherit the placement of the **earliest piece the
fold consumed**, which is computable today: `CloiureSugar.Form` already carries
`src`/`start`/`end` spans into the pre-sugar text, so `min(start)` over the
consumed forms is in hand at every fold site. That is a bounded change at the
seven fold sites and it needs no map.

**The pc map itself, priced, in case it is wanted for something else.** Half of
it already exists at each end. `CloiureBody.lineOf(e)` is
`e.bytecode.nextSetBit(0)` into `lineAt(offset)`, so exprent -> bytecode ->
reference line is wired, and there are only **19** `place`/`pin` call sites, all
of which have both the exprent and its rendered text in hand. `CloiureSugar
.Form.src/start/end` is a span map from every output form back into the text
`CloiureBody` produced. **The missing link is text position -> exprent inside
`CloiureBody`, and position is a property of assembly.** Assembly there is
**107 `String`-returning methods, 132 concatenation sites and 31
`StringBuilder`s**, consumed by **502 string operations** in that file alone and
1067 across the five files of `main/cloiure/`. Carrying spans means replacing
`String` with a span-bearing type through all of it -- a change of the file's
type discipline, not an addition -- and then re-threading the spans through
`CloiureSugar`'s rewrites, which dissolve and delete nodes and are the reason
`carry`/`rekey` exists at all.

**It is not the position-keyed sentinel wearing a different hat, and the
distinction is worth keeping.** The sentinel was declined because a marker *in*
the text is read by those 502 string operations, and `CLAUDE.md` records that
even a stripped control-character marker moved 14 classes' lines. A span map
lives *beside* the text and no predicate can see it. The objection to it is
cost, not correctness -- which is a different verdict, and a weaker one.

## `ORDER`, all 22 classes with a count and a cause (2026-09-05)

**The family is two facts, not one: 18 classes are a `let` or a statement placed
on the wrong side of an argument boundary, and 4 are `(pos? x)` and `(neg? x)`
emitted as `(> x 0)` and `(< x 0)`.** The `Code` attribute differs, the
normalised opcode multiset does not, so the delta mass is zero by construction
and `test/classify/mass.py` cannot see any of it -- `differing=` is the only
measure that counts this family. The classifier is `javap -v -p -c -constants`
with `#N` and `const__N` normalised and jump operands collapsed; it reproduces
the 22 exactly, on this build and on master's, so the family is stable.

**Two of the 22 closed on 2026-09-05** -- `pprint$two_forms` and
`pprint$print_table$fmt_row__1`, by the sink rule in `doc/RULES.md` -- and the
count below is the state before it.

| class | cause |
| --- | --- |
| `core$build_positional_factory` | the `for` expansion's `iter__1__auto__` let, ref@229 -> rnd@130 |
| `core$emit_defrecord$ilookup__1` | a `with-meta` let, ref@422 -> rnd@27; the `<init>` field order `base_fields`/`tagname` follows it |
| `core$generate_class$to_types__1` | `(pos? (count cs))` emitted `(> (count cs) 0)` |
| `core$generate_proxy$to_types__1` | the same fn, the same source line |
| `core$iteration` | effect: the `reify`'s captured locals 9 and 10 swap |
| `core$iteration$reify__1$next__1` | `when-some`'s `temp__4__auto__` hoisted in front of `(vf ret)`, so the closure fields come out `kf`,`vf` -- **closed** by the stack-depth arm of the sink, 2026-09-05 |
| `core$load_all$fn__1` | `(binding [*loaded-libs* ...] ...)` hoisted out of `commute`'s third argument |
| `core$maybe_min_hash` | the `for` expansion's let, ref@9 -> rnd@3 |
| `core$rsubseq` | the `(mk-bound-fn ...)` argument, ref@30 -> rnd@16 |
| `core$send_via` | `(binding [*agent* a] ...)` hoisted out of `.dispatch`'s second argument, so the receiver's `checkcast Agent` moves with it |
| `core$subseq` | as `rsubseq` |
| `pprint$column_writer$fn__3` | effect: `(neg? nl)` as `(< nl 0)` renumbers every `const__N` of the `column-writer` top-level form |
| `pprint$fn__7` | a `getRawRoot` let, ref@61 -> rnd@23 |
| `pprint$inc_s` | `(neg? i)` emitted `(< i 0)` |
| `pprint$init_cap_writer` | effect: the closure's two captured locals swap |
| `pprint$map_params` | `(check-flags def flags)` sunk into the next call's argument, ref@127 -> rnd@134 |
| `pprint$print_table$fmt_row__1` | the `for` expansion's let -- **closed** |
| `pprint$tuple_map` | the `for` expansion's let, ref@3 -> rnd@10 |
| `pprint$two_forms` | the `for` expansion's let -- **closed** |
| `reflect/AsmReflector$fn__6` | an `(update result ...)` argument block, ref@21 -> rnd@81 |
| `test/junit$message_el` | `(indent)` sunk into `start-element`'s third argument, ref@3 -> rnd@9 |
| `test/tap$print_diagnostics` | `with-out-str`'s let hoisted out of `(str "  actual:" ...)`, so the `str` array is built after it |

**The placement half is `oneExprent`'s `out = rest.get()`, and it moves in both
directions.** The `let` branch hands the *whole* continuation to the let body, so
a `let` the source nested in an argument comes out in front of every argument
evaluated before it -- 13 of the 18. The `(do s after)` branch does the mirror:
`junit$message_el`'s four body statements come back as
`(do (element-content (do (start-element tag false (do (indent) ...)) ...)) ...)`,
each statement sunk into the last argument of the call that follows it. The
remaining 4 -- `iteration`, `iteration$reify__1$next__1`, `init_cap_writer`,
`emit_defrecord$ilookup__1` -- are the same hoist read through `ObjExpr.closes`,
which follows the analysis encounter order of the closed-over locals, so a moved
evaluation reorders the closure's constructor arguments and its fields.

**`(pos? x)` and `(> x 0)` compile to the same instructions and are separated
only by a constant id.** `Intrinsics` maps `Numbers.isPos(long)` to `LCONST_0,
LCMP` with pred `IFLE` and `Numbers.gt(long,long)` to `LCMP` with the same pred,
and `(> x 0)`'s literal is emitted unboxed, so the bytecode is
`<x>; lconst_0; lcmp; ifle` either way. What differs is that `NumberExpr`'s
constructor calls `registerConstant` whether or not the constant is ever emitted,
so `(> x 0)` consumes an id at the test and `(pos? x)` consumes none. In
`core$generate_class$to_types__1` the reference registers `cloiure.asm.Type` as
`const__5` and `0L` as `const__6`, both from the `(make-array Type 0)` in the
*else* branch; ours registers `0L` as `const__2` from the test. That id ordering
is the only evidence there is, and it exists only where the literal is *also*
boxed somewhere in the class -- which is exactly the four classes here, since a
class where it is not gets an extra `<clinit>` block instead and lands in `CODE`.

**A blanket resugar is right 19 and wrong 9 and is not a rule.** Over the emitted
tree, 32 forms compare something against a literal `0`: 4 are `>=`/`<=`, which
`pos?`/`neg?` cannot replace and which are all correct; of the 28 `<`/`>` the
shipped sources write 9 the same way -- `gvec.clj:464`, `cl_format.clj:455`,
`:494`, `:895`, `:915`, `:941`, `:962`, `junit.clj:85` and `gvec.clj:294`'s
`(> (.count this) 0)` -- and 19 as `pos?` or `neg?`. Restricting to sites where
the id evidence exists would be sound and would reach 4 classes, but it needs the
decompiler to model Clojure's constant-id allocation across a whole top-level
form: ids are dense in `CONSTANTS` and sparse in the emitted `const__N` fields,
because `usedConstants` gates emission and an unboxed literal never reaches
`emitConstant`. Nobody has priced that. Note also that `(pos? x)` is one
character longer than `(> x 0)`, so it pays the column tax as well.

## What is left of `SLOTS` and `RECURDUP` after the last-read peel (2026-09-05)

**`SLOTS` is 682 over 17 classes and 452 of it is `core$generate_proxy` alone.**
The last-read peel closes the four sibling `(let [m … gen …] …)` forms of
`generate-proxy` that the reference gives slots 18 and 19 to and we gave 18, 19,
30, 31, 42, 43; what it does not close is the same function's `doseq` bodies,
where the continuation the `let` swallows is an `if` arm rather than a sibling
statement. That is the second `notdo` shape and it is not a peel question:
there is nothing to cut before, because the statement the `let` should close in
front of was folded into the arm by `armRest`.

**Three of the 17 are a different question and should not be counted against
the peel.** `core$vector_of`, `core/server$accept_connection` and
`pprint$fn__5` have `am__1__auto__1` against `am`, `lockee__1__auto__1` against
`accept_fn` and `temp__2__auto__1` against `lb` as their first differing entry
-- a load with no counterpart to pair against, which is the "5 have a load with
no counterpart" row the ours-higher note already carried. `test$run_test` has
**no `LocalVariableTable` difference at all**: its 8 instructions are
`Compiler.TryExpr.parse`'s two anonymous slots, priced already.

**`RECURDUP` is 1894 over 19 and unmoved, and 79% of it is loads and stores.**
The dead block that names the family is 99 instructions of the 1894. Ranked by
what a fix would have to do:

- **`core$generate_class` 992.** 2304 arm sites, every one with the two arms
  ending in different recurs, so `splitRecur` has no shared text. The delta is
  935 loads and stores on 8 extra `nop`, so the cost is the extra live local per
  duplication and not the duplication's own instructions. It wants the
  continuation rendered once, which is the `armRest`/`fallInto` path and not the
  `cut` block.
- **`core$refer` 153 and the `or`-expansion siblings.** The sink, priced in
  `doc/DEAD-ENDS.md`.
- **The remaining 17 classes carry 749 between them**, none above 101, and every
  one of them is majority loads and stores.

**The one new fact worth carrying forward is negative.** The `ifCore` branch
that both landed continuation rules operate on -- `String cut = null` after both
`thenFalls` and `elseFalls` are computed -- is **never entered with both arms
falling**: 0 sites across a whole-module decompile with a print at that point.
`breakDest` requires an arm to be empty, so `armRest` gives the empty arm the
continuation through `fallInto` and clears its `falls` flag before the block is
reached.

**The inference drawn from that -- that a rule wanting one rendering of a shared
continuation has to be written where `armRest` decides -- was wrong, and it was
measured on 2026-09-05.** `armRest` decides at **four sites** in the whole
module, three of them in classes already byte-identical, and every one of the
four has one empty arm and one `nil` arm: it never has two renderings of one
continuation to collapse. Neither `core$generate_class` nor `core$generate_proxy`
appears among them, so the two entries above that send their duplication to the
`armRest`/`fallInto` path are sending it somewhere it does not go. The emitted
`.clj` carries no duplicated continuation at all -- 10 of 1712 `(if ` forms share
an arm tail and all 10 are `(recur …)`, which `splitRecur` already hoists.
`doc/DEAD-ENDS.md`, "`armRest` is four sites", has the dump and the per-class
prices.
## The argument-boundary family after the second gate: 10 left, and which decision each is (2026-09-05)

**8 of the 18 are closed; the 10 left are not one problem, and the dump says
which rendering decision each of them goes through.** One instrumented decompile
prints every `oneExprent` let site with the class, the assignment's first
bytecode offset, the continuation's, and every earlier exprent's offset and the
position of its inlined text in `out` -- 5333 distinct sites. Reading the target
classes out of it:

| class | let sites | where the decision is |
| --- | ---: | --- |
| `core$send_via` | **0** | the `(do s after)` branch: `binding`'s `push-thread-bindings` |
| `core$load_all$fn__1` | **0** | the same |
| `test/junit$message_el` | 4 | the `(do s after)` branch, sign reversed: `(indent)` sunk into an argument the reference keeps it in front of |
| `test/tap$print_diagnostics` | 1 | a let, but the name occurs twice and the target is the whole `out` |
| `core$rsubseq` | 14 | no let: `(mk-bound-fn ...)` is inlined into the call and its evaluation position is gone |
| `core$subseq` | 14 | the same |
| `pprint$fn__7` | 3 | the same, a `getRawRoot` value |
| `reflect/AsmReflector$fn__6` | 2 | the same, an `(update result ...)` argument |
| `core$build_positional_factory` | 17 | a let the gate selects, whose target is `(list docstring)` -- not a call of its own name |
| `core$iteration$reify__1$next__1` | 3 | a let the gate selects, whose target is an `(if ...)` -- the same |
| `core$emit_defrecord$ilookup__1` | 4 | effect of a hoist elsewhere in the class |
| `core$iteration` | 25 | effect: the `reify`'s captured locals follow `next__1` |
| `pprint$init_cap_writer` | 1 | effect: the closure's captured locals |

**The two zero-site classes are the sharpest thing here.** `send_via` and
`load_all$fn__1` prove the family is not one seam: their hoisted material is a
void statement and reaches the `(do s after)` branch, which has no placement
decision at all -- it emits `(do s after)` unconditionally, so a `binding` the
source nested in an argument always comes out in front of the call. The mirror,
`junit$message_el`, sinks a statement into an argument the reference keeps it out
of, so the branch is wrong in both directions and for the same missing test. The
evidence is the same bytecode offsets `sunk` already reads: `firstOffset(s)`
against the offsets of the call's own earlier arguments. What stops it being the
same rule is that `after` is a string by the time the branch runs, and the call
it must sink into is inside it rather than around it.

**The four "no let" classes are unreachable from a rendering rule.** The moved
value has `reads <= 1` and no `LocalVariableTable` name, so `oneExprent` inlines
it -- `this.env.put(key, rhs)` -- and the position it was evaluated at is not
represented anywhere in the emitted text. Recovering it means not inlining, which
costs a `let` the source does not have.

## The peel runs before the sugar, which is why `generate_class` refuses (2026-09-05)

**`peeled` is asked its question against the pre-sugar text, and for
`cloiure/core$generate_class` the continuation at that moment is not a `do`
chain.** An `ALLIIN_PEEL`-gated print at every exit of `peeled`, over a whole
`alliin.cloiure` decompile at `c1efafac` -- 107 seconds, 60178 records -- says
the static-initialiser `gen` refuses as

```
PEEL cloiure/core$generate_class invokeStatic gen lv=1605+535 why=readsname steps=1
     head=(do (.visitCode ^cloiure.asm.MethodVisitor gen) (loop [chunk_7 (seq va…
```

One step, and then the walk's `at.startsWith("(do ")` is false: the tail is the
raw chunked-seq `loop` of the `(doseq [v var-fields] …)` in the static
initialiser, which has swallowed the rest of the method into its exit
continuation. **`CloiureSugar.doseq` splits that loop back apart later** -- it
matches the `if-let`'s else arm as `after` and returns `(do (doseq …) after)` --
so the *emitted* file has `(.visitCode gen)`, the `doseq`, `(if load-impl-ns …)`,
`(.returnValue gen)`, `(.endMethod gen)` and the constructor `doseq` as a proper
`do` chain that the peel would cut on sight. It never sees it.

**The whole refusal census, and where the walk stops.** 60178 `let` emissions:
`notdo` 37286, `atlast` 15406, **`PEELED` 2743**, `readsname` 2190, `strands`
1816, `shorter` 703, `nolvt` 34. Over the 41761 that are neither `atlast` nor
peeled, the form the walk stopped on is `(let ` 20868, `(if ` 14933, `(recur `
2970, a bare call 1899 and **`(loop [` 889**.

**The loop tail is small and concentrated.** 23 classes hit it and
`cloiure/core$generate_class` with `…$emit_forwarding_method__1` account for
**768 of the 889 records**; the rest is `core$print_throwable` 64,
`core$print_sequential` 16, `pprint$format_roman` 8 and singles. So it is one
class's defect rather than a family, and it is worth 138 of that class's 992 (see
`doc/FRONT.md`).

**What a fix has to do, and why the obvious route does not work.** The tail must
be lifted *out* of the loop, so the emitted head needs the loop with its exit
continuation replaced by `nil` -- a splice, not a cut, because the material sits
in an else arm rather than after a sibling. Two routes were considered and
neither is a session's work:

- **Sugar the continuation early and peel the result.** `CloiureSugar.doseq`
  only matches after `ifLet` has rewritten the raw
  `(let [temp__2__auto__ …] (if …))`, and `ifLet` in turn wants `destructure`,
  so a "doseq-only" pass is really three rewrites. Worse, the tail found in the
  sugared text is then no longer a verbatim substring of `out`, so there is
  nothing to splice `nil` into.
- **Peel after the whole sugar pass**, from `CloiureWriter`'s `arity` call. The
  shape is right there and the `LocalVariableTable` is not: the peel's licence to
  move a statement is `lv.getEnd()` and `shorterInTail`, and a post-sugar pass
  can only key on the emitted name -- `gen` occurs eleven times in this one
  method. Carrying the scope facts across that boundary is the design question
  nobody has answered.

**Do not read this as the `armRest` seam again.** It is the same duplication
seen from a fourth side, but the *emitted file* is already correct here: the
`doseq` closes where the source closes it. Only the enclosing `let`'s bracket is
in the wrong place, and only because the rule that would move it ran too early.

## The unused `let` binding splits in two, and the half that costs instructions is the unreachable one (2026-09-05)

**82 expansions, 50 classes, and the census is of the reference and not of a
defect.** `Compiler.LetExpr.doEmit` writes `gen.pop()` instead of a store when
`!bi.binding.used`, and `visitLocalVariable` still runs when the `let` closes, so
the signature is an LVT entry whose slot no instruction touches *inside its own
range* -- the range test matters, because ASM's `LocalVariablesSorter` reuses a
slot across sibling scopes and a whole-method test misses every entry that shares
one. Over `build/modules/alliin.cloiure` that is **82 entries in 50 classes**,
`cloiure.core` 50, `cloiure.main` 12, `cloiure.pprint` 10, `cloiure.zip` 3 and
six singles -- spread, not one macro body copied.

**29 of the 50 classes already carry as many `pop`s as the reference**, so the
emitter gets a good share of them right today. `cloiure.zip$replace` is the
worked case: the source is `(let [[_ path] loc] …)`, the reference pops position
0, and `CloiureSugar.destructure` reconstructs `[_ path]` because a *vector*
destructuring can synthesise the missing position from its index. The class is
byte-identical.

**Split by what the popped value is, the family is two families.**

| the instruction before the `pop` | sites | reachable at the rendering site |
| --- | ---: | --- |
| `invokestatic` / `invokeinterface` | 37 | **yes** -- the call is already emitted as a statement |
| `aconst_null` | 7 | yes |
| `astore` (a cleared local read) | 33 | **no** |
| `aload` (a bare local read) | 5 | **no** |

**The reachable half costs no instructions.** `(totype java.lang.Class)` emitted
as a bare statement in a `do` compiles to the same call and the same `pop` the
reference has; what is lost is the binding's name and its `NEXT_LOCAL_NUM`, which
is only visible in the slot numbering. An `ALLIIN_UNUSED`-gated print at
`oneExprent`'s statement branch confirms the evidence is there and lines up
exactly -- `cloiure/zip$replace`, `lastOffset=10` against the entry's `start=12`,
one byte of `pop` between them.

**The unreachable half is where the instructions are: 38 sites in 22 classes, and
all 22 differ.** `aload N; aconst_null; astore N; pop` is `pkg-name name` in
`generate-class` and `:as path` in `cloiure.zip/up`; the value is a bare local
read, so `SimplifyExprentsHelper` removes it long before anything renders and the
probe finds no exprent at all. Recovering it means recording the `pop` and the
LVT entry that opens after it at parse time, which is `IfHelper.recordJumpOffsets`
again -- a fact about the input, stored on the `RootStatement`, asked for at
render time.

**One end-to-end hand patch, and it is the cleanest measurement available on this
family.** `cloiure.zip` is 34 classes with exactly **one** differing,
`cloiure/zip$up`, and its whole delta is the missing `:as path`: 1 `pop` and 1
`aload 4`. Restoring nine characters of `:as path` to the emitted `zip.clj` and
recompiling the library takes that class from `delta 2` to **`delta 0`** and
leaves the namespace at `same=33 differ=1` -- unchanged, so **the column tax for
those nine characters is zero here**. The class is still not byte-identical, and
the reason is a different family: `pnode`'s LVT length is 111 against our 102,
because the source writes `(let [pnode …] (with-meta …))` and we write
`(with-meta (let [pnode …] …) …)`.

**So the ordering for whoever takes this.** The reachable half is a rendering
change worth no instructions and a slot index, and it pays a column tax at 44
sites; the unreachable half is worth 38 instructions across 22 differing classes
and needs a parse-time record first. Neither closes a class on its own --
`zip$up` is the proof, and it is the most favourable case in the population.

**The reachable half was built on 2026-09-07 and the last sentence was wrong.**
`CloiureBody.poppedBinds` is the rule and `doc/RULES.md` has it. What changed is
what a slot index is worth: `doc/tables/2026-09-07-pool-tier-12.md` established
that a class reaching instruction identity and `LocalVariableTable` identity
reaches byte identity, and `core$emit_method_builder` was on that table with
exactly one missing `Utf8`. **164 -> 163, one gained and none lost**, and the
class it closes is that one. The column tax is **zero**: the radius is three
emitted files, all in `cloiure/core`, and the other nineteen namespace groups
come back byte-identical under both builds. Refusing the 15 destructuring sites
is what keeps it there -- the 44-site count above is of the reference, not of
what a rule may take. `core$emit_defrecord` goes 366 -> 4 and
`core$generate_proxy` 64 -> 4 on the `javap` delta without closing, which is the
"worth no instructions and a slot index" reading measured rather than
estimated.
## The `if` in argument position, priced on `core$cond` (2026-09-05)

**`core$cond` is `delta 15 plus 15 minus 0` and the 15 are one duplicated test
and one duplicated throw.** The reference tests `(next clauses)` once, at pc 34,
and throws at pc 67, both **inside** the `anewarray`/`aastore` chain that builds
`(list 'if (first clauses) (if (next clauses) (second clauses) (throw …)) (cons
…))`. The `if` is an argument, so the throw leaves a half-built array on the
stack and Java has no expression form to receive it -- the statement tree hands
`CloiureBody` an `IfStatement`, and the render comes back
`(if (next clauses) (if (next clauses) (list …) (throw …)) (throw …))`: the list
construction is emitted once, the test and the throw twice.

**This is what `core$cond`'s 15 are, and it is not the `armRest` seam.**
`armRest` does fire in this method, at @38, and it fires for the outer
`(when clauses)` test whose empty arm breaks to the `nil`; refusing it would not
touch the 15. What the site wants is the `if` rendered where it was written, in
the third argument of `list`.

**What is not known.** How many classes carry the shape. The signature in the
input is a conditional branch taken at a non-empty operand stack -- here an
`anewarray` result under a `dup`/`aastore` chain -- and nothing in the project
counts those today. `InstructionImpact` already computes the stack effect per
opcode, so a census is a walk of every method's instruction sequence asking the
stack depth at each `if*`/`goto` target, and it would say in one run whether this
is one class or a tier.
### The two writer paths that compute no cuts (2026-09-05)

**`CloiureWriter` has four top-level emission paths and two of them never call
`Fn.cuts`.** `closed()` cuts a non-`def` form with `top.places`; `Fn.write` cuts
each arity of a `def` bound to a fn with that arity's own map; the plain
`(def name value)` branch appends `sugared(unit, def.value)` with no cuts at
all, and `writeBootstrap`'s `top.def == null` branch appends
`bootstrapped(unit, top.form, avail)` the same way. Over one module decompile
that is 320 placed forms and 1605 placed arity bodies against **60** unplaced
bootstrap forms and every plain `def`. **55 of the 107 classes whose own
`LineNumberTable` entry is wrong sit inside a plain `(def name value)`** and 6
in a bootstrap form; `doc/FRONT.md` has the partition.

**The `def` half landed on 2026-09-05 at `500 -> 496`, 4 gains and 0 losses**,
and the rule is in `doc/RULES.md`. Three bounds alone ran 636 -> 574 -> 518 and
never below, always 5 gains against the same 19 `cl_format` directive closures;
what closed it is refusing a cut list that does not rise, which is the
arithmetic `emit` does rather than a threshold. 7 of the 44 `def`s that produce
cuts do not rise, `directive-table` at 62 backward steps of 92.

**The `writeBootstrap` half landed on 2026-09-05 at `494 -> 488`, 6 gains and 0
losses**, and the rule is in `doc/RULES.md`. Two of the three parts transferred
-- the forward scan and `rising` -- and the `Def`-carrying half was not needed,
because these are `top.form` tops that `settle` fills in the ordinary way. What
follows is the shape it was written against and it still holds for the 22 forms
`rising` refuses. The
form is rendered into its own `TextBuffer` and pushed into `rendered` as one
block, `owns` carrying `top.line`; `out.block(text)` counts the newlines a
pre-cut text would contain, so running the body through `Fn.cuts` and `emit`
into a private `Lines` seeded at `top.line` before it is stored would place it
without disturbing the outer cursor arithmetic. `top.places` is non-empty for
these -- 4 to 21 entries -- because they come through `settle` in the ordinary
way. `cloiure/core.clj`'s `(defonce tap-loop (delay (doto (Thread. #(let …)))))`
is the shape: four generated classes wanting 8130, 8131, 8133 and 8137, all four
reading 8130.

**One question is open in both halves: where a placement gets a line from a
different form of the same file.** In the `def` experiment a cut inside
`old-roman-table`'s value carried 1327. A cut can only carry a line that was in
the map, and a `CloiureUnit` is per `.clj` file -- `CloiureNames.unitPath` keys
on the class's own `SourceFile` -- so it is not cross-file leakage. The
hypothesis to check is where a plain `def`'s value comes from: it is usually a
*constant*, built once in the `__init`'s constant-construction method and read
back in `load()`, and that method is not laid out in source order, so
`place(int line, String text)` taking its line from `lineOf(e)` pins a constant
at whichever line its construction sits on. Printing `def.places` for that one
`def` settles it.
## The `if` in argument position is 10 sites and not a tier (2026-09-05)

**The census is in and it refutes the tier: 1072 sites, and the round already
reproduces 1062 of them.** `test/classify/ifarg.py` reads the operand-stack
depth at every branch target out of the `StackMapTable`, which the compiler
already wrote and the verifier already reads, so nothing had to be simulated and
`InstructionImpact` was not needed after all. A conditional branch whose target
frame carries a non-empty stack is an `if` being built onto a stack the
enclosing expression owns. Clojure's `IfExpr` emits `dup; ifnull T; getstatic
FALSE; if_acmpeq T+1` with a `pop` at `T`, so one source `if` reaches two
targets and the site is counted once, at the target that is not the `pop`.

Over `build/modules/alliin.cloiure`'s clj half the reference carries **1072
sites in 387 of 2734 classes**, and the round carries 1067. Compared per method
-- per class hides it, `cloiure/test$do_report` being +1 in one arity and -1 in
another -- **10 sites are lost across 9 classes and 5 are gained across 5**, 10
distinct classes in all, and every one of the 10 already differs. Their combined
instruction mass is **341 of the front's 24273, 1.4%**.

| class | ref | round | mass | what it is |
| --- | ---: | ---: | ---: | --- |
| `cloiure/pprint$compile_directive` | 6 | 3 | 4 | the `let` hoisted out of a vector literal |
| `cloiure/reflect/AsmReflector$fn__6` | 4 | 1 | 0 | the whole `if` chain hoisted before the `anewarray` |
| `cloiure/core$cond` | 1 | 0 | 15 | the worked case, one duplicated test and throw |
| `cloiure/pprint$justify_clauses` | 26 | 25 | 16 | RECURDUP carries the class |
| `cloiure/core/server$remote_prepl$fn__1` | 1 | 0 | 5 | the one remaining placeholder |
| `cloiure/test$do_report` | 3 + 1 sw | 4 + 0 sw | 17 | a `case*` in an argument rendered as an `if` |
| `cloiure/pprint$exponential_float` | 27 | 28 | 106 | gained; the class's mass is elsewhere |
| `cloiure/core$assert_valid_fdecl$fn__3` | 0 | 1 | 68 | gained |
| `cloiure/core$destmap_STAR_$fn__4$fn__1` | 3 | 4 | 81 | gained; RECURDUP |
| `cloiure/pprint$fn__50$fn__1` | 8 | 9 | 29 | gained |

**The gate against a rule is 503 against 10.** Of the 387 site-carrying classes
**207 are byte-identical to the reference and carry 503 of the 1072 sites**. Any
render-time rule that changes where an argument-position `if` is emitted is
scored against those 503 first, to gain 10 sites in 9 classes carrying 1.4% of
the mass between them -- and of that 1.4%, `justify_clauses` and
`destmap*$fn__4$fn__1` are RECURDUP and `remote_prepl$fn__1` is the placeholder,
so the argument-position `if` is the whole delta of exactly one class,
`core$cond`, plus the pool ordering of `AsmReflector$fn__6`.

**What the census surfaced instead is the hoist, and it is 16 classes.** The two
largest losses are not an `if` rendered as a statement, they are a
**sub-expression lifted out of the collection being built**.
`compile_directive`'s source is `[(struct …) (let [remainder … trim? …]
[remainder offset])]` and the round emits `(let [remainder …] (let [trim? …]
[(struct …) [remainder offset]]))` -- the `let` opened outside the vector rather
than inside its second element, taking its three `if`s to depth 0 with it.
`AsmReflector$fn__6` is the same move with the opcodes unchanged: the reference
runs `anewarray` at 49 and the `if` chain at 70..142 inside it, the round runs
the chain at 39..111 and the `anewarray` at 182, and the class's whole byte
delta is the `const__N` field numbering that follows emission order. Over the
500 differing classes, **288 have a normalised instruction sequence identical to
the reference, 16 are a pure reordering -- same multiset, different order -- and
196 differ in the multiset**. The 16 are the ceiling on the hoist family in its
opcode-neutral form:

```
core$emit_defrecord$ilookup__1   core$generate_class$to_types__1
core$generate_proxy$to_types__1  core$iteration$reify__1$next__1
core$iteration                   core$load_all$fn__1
core$rsubseq                     core$send_via
core$subseq                      pprint$column_writer$fn__3
pprint$fn__7                     pprint$inc_s
pprint$init_cap_writer           reflect/AsmReflector$fn__6
test/junit$message_el            test/tap$print_diagnostics
```

**`core$cond`'s 15 are two defects and only one of them is positional.** Ours is
`(if (next clauses) (if (next clauses) (list 'if (first clauses) (second
clauses) (cons …)) (throw …)) (throw …))` against the reference's `(list 'if
(first clauses) (if (next clauses) (second clauses) (throw …)) (cons …))`. The
inner `if` alone is a legal rendering with one test and one throw -- semantically
the same, since the throw propagates out of the `list` either way -- so the outer
wrapper is a redundant duplication of the arm continuation, which is the seam
already measured closed at 0 usable discriminators over 4928 sites. Only once
that wrapper is gone does the positional question arise, and answering it needs
the depth fact recorded at parse time, `IfHelper.recordJumpOffsets`-style. Two
rules, for one class.

**So the thread is priced and it is not worth a rule.** What is worth keeping is
the instrument. `ifarg.py` is the first thing in the project that counts where an
expression sits on the operand stack, and the same walk sizes any future question
of the form "did we emit this inside the thing that was being built".

## The hoist: 16 classes, 8 of them one fix from closing (2026-09-05)

**A sub-expression the decompiler had to materialise into a statement is
rendered as a preceding `let` rather than put back in the argument slot it came
from, and that is the whole of the 16 pure-reorder classes.** The instructions
are the reference's own, in a different order, so the delta reaches the class
file as the `const__N` field numbering and the pool. Where the 16 come from, and
the split that decides what a rule is worth, is in `doc/FRONT.md`, "The 500 split
by whether the instructions moved or only their order".

**Four of the 16 first diverge in `<clinit>` and twelve in a body**, which are
two different defects: a `<clinit>` divergence is the order the emitted source
first mentions each constant, a body divergence is the hoist. `generate_class$
to_types__1` and `generate_proxy$to_types__1` are `<clinit>` -- `ldc; invokestatic;
putstatic; lconst_0` against `lconst_0; invokestatic; putstatic; ldc` -- and so
are `pprint$column_writer$fn__3` and `pprint$inc_s`.

**Eight of the 16 have a `LineNumberTable` identical to the reference's**, so
for those the reordering is the whole remaining delta and one fix closes them:
`core$emit_defrecord$ilookup__1`, `core$generate_class$to_types__1`,
`core$generate_proxy$to_types__1`, `core$load_all$fn__1`, `core$send_via`,
`pprint$init_cap_writer`, `test/junit$message_el` and
`test/tap$print_diagnostics`. The other eight need a line fix as well.

**The hand patch is verified end to end on `AsmReflector$fn__6` and it is
exact.** The source is

```clojure
(swap! result update :members (fnil conj #{})
       (let [{:keys [parameter-types return-type]} (parse-method-descriptor desc)
             flags (parse-flags access :method)]
         (if constructor? (Constructor. …) (Method. …))))
```

and the round emits the `let` *outside* the `swap!`. Moving those two bindings
back into the last argument of `swap!` -- a pure move, the same six closing
parens in the same order, the file the same length -- and recompiling with
`cljone.sh` reproduces the reference's instruction offsets exactly, `anewarray`
at 49 with the `if` chain at 70..142 inside it against 39..111 with the
`anewarray` at 182, and `javap -p -c -constants` is then **identical**. The
namespace stays at `same=70 differ=15` either way, so the move costs **no
collateral and no `:column` tax** here.

**It still does not close the class, and that is the `zip$up` shape again.**
What is left is one `LineNumberTable` entry, `line 217: 0` against `line 211: 0`
-- and the unpatched build has the same 211, so the line was already wrong and
the hoist fix is necessary rather than sufficient. That is why the eight with an
identical line table are the population worth quoting and the sixteen are not.

**`sunk` is the right rule and it refuses for two different reasons.** A gated
print at its decision point, over `-only=` decompiles of `cloiure/reflect` and
`cloiure/test/tap`, gives both:

- **`AsmReflector$fn__6` has one row and there is nothing to descend into.**
  `name=map__1 mine=59 earlier=64 start=0 outlen=150 head=if` -- the `out` the
  binding sees is the `(if constructor? …)` **alone**; the enclosing `swap!` is
  not in it, so `covering` has no argument slot to find. The consumer is composed
  at a level above the binding, and `sunk` works inside one `out` by text. Until
  the binding and the call that consumes it are in the same string, no descent
  rule can reach this.
- **`tap$print_diagnostics` passes the offset gate and the descent has nowhere
  to go.** `name=s__1__auto__ mine=343 earlier=335 start=0 outlen=377 head=do` --
  `earlier < mine` holds, so the gate would fire, and `covering` returns null
  because `with-out-str`'s `s#` occurs in **both** siblings of the `do`, the
  `binding` vector and the closing `(str s#)`. The smallest form containing every
  occurrence is the whole `do`, which is where the `let` already is.

**So the ordering for whoever takes this.** The `<clinit>` four are a different
question and want the constant-mention order, not a descent. Of the twelve body
cases, `sunk`'s text-level descent can only reach those where the consuming call
is already inside the binding's own `out`; the two probed are not, for two
unrelated reasons. It is worth **8 classes** at most until the line front moves
underneath it.

**That design question was answered on the same day and the answer is no, not
with the offsets `sunk` has.** `AsmReflector$fn__6`'s consumer *is* in `out` for
the `flags` binding -- `out` is `(do (swap! …) nil)`, 373 characters -- so the
earlier reading that the call is never in the string was too strong and is
corrected here. What blocks it is the gate rather than the text: `flags` is the
**last exprent of its block**, so `earlier` is `Integer.MAX_VALUE` and
`earlier < mine` can never hold. Over `cloiure/pprint` that is **215 of 973
`sunk` entries, 22.1%**, and the gate fires **6 times in 973**. Two widenings
were built and both are inert -- `contAt.get(out)` returns the *following*
statement's offset, 288 where the deciding number is 23, and relaxing `UNSUNK`
for `do` is refused by the offset gate anyway. `doc/DEAD-ENDS.md`, "The hoist
cannot be inverted with the offsets `sunk` has", carries both measurements, the
head census that says 96% of descents are refused at step one, and the gate that
would work: **the operand-stack depth at the binding's `astore`**, which needs
the `InstructionImpact` walk recorded at parse time, because a store is not a
branch target and the `StackMapTable` does not carry it.

**One instrument caveat found on the way.** `cljone.sh` prints the two-way
**opcode multiset** delta, so it reports `delta 0 plus 0 minus 0` for a pure
reordering both before and after a fix -- it is blind to this whole family by
construction. Compare the compiled class in its work directory with `cmp` and
`javap -p -c -constants` instead of reading its verdict.

### The invertibility criterion is sufficient and not necessary, and `loop` is the counterexample (2026-09-06)

**"A macro is invertible from its expansion exactly when its template is a
syntax quote whose unquotes name only its own parameters" is a sufficient
condition stated as an equivalence, and the "only if" half is wrong.**
`cloiure.core/loop`'s destructuring branch is

```clojure
`(let ~bfs (loop* ~(vec (interleave gs gs)) (let ~(vec (interleave bs gs)) ~@body)))
```

-- three of its four unquotes are **calls**, and it is nonetheless invertible;
`CloiureSugar.loopBind` inverts it at 7 sites, `doc/RULES.md` has the rule.

**What separates it from `defdirectives` is what the calls do to the
elements.** `take-nth`, `map` over `(fn [b] (if (symbol? b) b (gensym)))`,
`interleave`, `vec` and a `reduce1` whose body is nothing but `conj` are
**rearrangements**: every element of `bindings` reaches the expansion unchanged,
and only its *position* is computed. `defdirectives`'s `~@(mapcat
process-directive-table-element directives)` replaces each element with the image
of an arbitrary call, and the image is all the class file keeps.

**So the criterion to apply is about the elements rather than the unquote
forms.** A macro is invertible when every parameter element appears verbatim in
the expansion at a position the template determines; an unquote may be a call
provided that call only moves elements around. A `gensym` in such a call is
admissible, because a fresh symbol matches as a wildcard and is read back out of
the position it occupies -- which is exactly how `loopBind` recovers `gs`. The
criterion is still mechanical and still readable off the macro's own emitted
body; it just has to be read one level down, at the elements, and not at the
`~`.

**The practical difference is one family.** Under the criterion as written,
`loop` would have been refused and the four classes left where they were.

## The nil arm that ends in a `goto` leaves no trace in the statement tree (2026-09-06)

**`nilAtJoin` reaches the guard whose `aconst_null; pop` merged into the fall-to
block and not the one that got its own block.** Clojure emits
`(if c nil (throw ...))` as head, then-block, else-block; when the then-block is
the `nil` it is `aconst_null; pop; goto <join>`, and after `pop` removes the
constant it has no exprents, so `removeGotos` and the block cleanup delete it
from the statement tree outright. `nilOffsets` walks the tree, so the pair is
invisible even though `javap` shows it: `cloiure/core$_cache_protocol_fn` has
`63: aconst_null; 64: pop; 65: goto 194` and the instrumented dump reports
`npT=0 npE=0 npTail=0 nb=false btw=[]` at every candidate site in the class.

**Reaching it means reading the raw instruction sequence rather than the tree.**
`StructMethod.expandData(cl)` is already re-parsed per body for
`CloiureBody.copyStores` and `StackDepths`, so the pair and its `goto` target
are available; the ownership test would be that the pair's `goto` lands on the
statement the if falls to. It was not attempted, and the reason to be careful is
`bareThrow` alone: it fires at 609 sites whose `nilPop` is 0 and 16 classes were
regressed by trusting it, so any widening has to be scored against the whole
7813-site population and not against the classes it means to fix.

**The deletion is also why `nilBetween` measured sound**, and that reading is
worth holding before widening anything. Its window contains two kinds of pair --
the arm's own, when the arm got its own `goto` block, and a nested form's -- and
the tree only ever shows it the second kind, because the first has been deleted
by the time anything renders. So `0 of 53` at the firing sites and `295 of 295`
at the near-misses says `nilBetween` is a good filter *for what survives*, not
that a pair in that interval is never the arm's own.

**Two of the eight classes an earlier trace attributed to `keptThrows` are this
cause and not the two conditions.** `cloiure/core$_cache_protocol_fn`'s
`(when-not f (throw ...))` is `63: aconst_null; 64: pop; 65: goto 194` with the
candidate site reporting `hdEnd=57 flStart=75`, and `cloiure/core$derive`'s
two-arity is `14: aconst_null; 15: pop` at `hdEnd=8 flStart=20` and `125` at
`hdEnd=119 flStart=131`. All three pairs are strictly inside `nilBetween`'s
window and none of them reaches `nilOffsets`. `derive`'s *three*-arity keeps its
pairs at 452 and 530, fires, and comes back with its two `assert`s as statements,
which is what the same source looks like when the block survives.

## The `assert` family closes on a column, and the column is in the class file (2026-09-06)

**Closed on 2026-09-06, 333 -> 325 on `cljhalf.sh`, eight gained and none
lost** -- `doc/NOTES.md`, "The `assert` family, and the first column the
emitter has ever placed". The recipe below is what was built, with three
things it did not foresee: `reflect`'s two are `{:pre [x]}` and not
`(assert x)`, `with-local-vars`, `load-lib` and `pprint`'s are reader-quoted
lists in argument position with no assert at all, and the arity vector has to
move up a line because it is placed at the assert's own row. Left in the nine:
`derive`, 9 javap hunks of the `when-not`/`when` arm continuation, and
`load-lib`, twelve `LineNumberTable` rows at 6044 for 6047 with the
instructions identical.


**Nine of the 36 `OTHER` classes between 9 and 178 of mass are one shape**:
`cond->` 23, `cond->>` 23, `derive` 178, `with-local-vars` 21, `load-lib` 23,
`template/apply-template` 29, `reflect/field-descriptor->class-symbol` 13,
`reflect/internal-name->class-symbol` 13 and
`pprint/process-directive-table-element` 11. The source wrote `(assert x)`;
the emitted text is the expansion, `(if x BODY (throw (java.lang.AssertionError.
(str "Assert failed: " (pr-str (.withMeta ^cloiure.lang.IObj (list ...) {:line L
:column C}))))))`, with the guard nested rather than left as a statement. The
reference lifts `'x` as one constant -- `PersistentList.create` plus
`IObj.withMeta` in `<clinit>` with `Integer` line and column -- and ours builds
the list at run time from separate symbol constants with `Long` line and
column. Emitted `(assert ` is absent from every emitted file; the reference has
11 across `core.clj`, `template.clj` and `reflect/java.clj`.

**The hand patch closes both `cond->` classes to byte identity, 402 -> 400.**
It put `(assert (even? (count clauses)))` back as a statement on line 7781 at
column 3 -- the arity vector moved up to 7780 and the `(let` down to 7782, both
where the source has them -- and dropped the `(throw ...)` arm. The reader then
attaches `{:line 7781 :column 11}` to `(even? (count clauses))` itself, which
is exactly the constant the reference lifts, Integer-typed and shared.
Restoring three of `derive`'s four asserts as statements *without* the column,
on the emitted line, took it 178 -> 77 and left the column operands, the
arm-continuation `nil` and the local clears.

So the rule is two parts. Recognise the expansion where `CloiureBody` renders
the `if` -- the else arm is a `throw` of `AssertionError` over `str "Assert
failed: "` and `pr-str` of a `withMeta`'d list whose map is `{:line :column}` --
and render `(assert x)` followed by the body as a statement sequence, with the
quoted list's items as the text of `x`. Then place it: the `:line` is a cut the
placement machinery already knows how to make, and the `:column` is the one
thing it has never been asked for -- the cut would have to pad the new line to
`C - 8` spaces before `(assert `. `CloiureBody.quotedList` already turns a
`withMeta` list with a `{:line` map into `'(...)` for the data-position case,
so the shape is half recognised. Nested `withMeta` maps on sub-forms follow for
free when the items are rendered with single spaces, as `cond->`'s `(count
clauses)` at column 18 did. The two things that can still stop a class are a
source assert expression that spans lines, whose sub-form columns do not
follow, and a body whose other cuts want the line the assert now occupies.

## `behave.sh`'s `warn` column rose 54 -> 89 with the `defn` shape, and the AOT reflective count did not (2026-09-06)

`core.clj` alone went 33 -> 68 `Reflection warning` lines when `behave.sh`
loads the emitted file with `*warn-on-reflection*` on, in the same gate where
the AOT's reflective call-site count stayed `reference=37 round=36` and
`behave.sh` itself read `differ=0 ph=0 meta=0 val=0`. The new warnings are of
the shape `call to static method aget on cloiure.lang.RT can't be resolved
(argument types: unknown, int)`, `call to method write on java.io.Writer ...
(argument types: unknown, long, java.lang.Number)`, `call to java.math.BigDecimal
ctor can't be resolved` -- calls whose receiver or argument is untyped inside an
`:inline` fn or a `definline` body. The probe is `behave.sh`'s own line:

```sh
java $CLJ_HASHFLAGS --limit-modules java.base -cp "$WORK/base:$WORK/cloiure_core.clj/one:$SRC" \
    cloiure.main -e "(binding [*warn-on-reflection* true] (load-file \"$DEC/cloiure/core.clj\"))" 2>&1 | grep 'Reflection warning'
```

with `WORK=.tmp/behave` after a `behave.sh` run. Two readings are open:
the `defn` shape makes `:inline` metadata live at *load* time in a way the
`(def ^{...} name (fn ...))` spelling did not, so later forms of the same file
inline a body whose hints the emission dropped; or the warnings were always
compiled reflectively and only now reach a form that `load-file` compiles
twice. The AOT count says the compiled classes carry no new reflective site,
which is the measure `CLAUDE.md` names; this column is the leading indicator
`behave.sh`'s header describes and it has moved. Diff the warning list against
the reference's own `load-file` of `core.clj` before reading it as a defect.

## `META` is 7 classes and one sentence: we write `:arglists` where `defn` computes it (2026-09-06)

**The write-off has a cause and a price now.** At `320a73dd`, `differing=290`,
`META` is **7 classes carrying 3182 of the front's 6428 instruction mass** --
`core__init` 2748, `core/server__init` 144, `repl__init` 106, `main__init` 72,
`genclass__init` 56, `tools/deps/interop__init` and `pprint/cl_format__init` 28
each. The signature is an `IObj.withMeta` block over a `{:line N :column M}`
map that the reference does not have, and it is **exactly those 7 and no other
class**: over all 290, `grep -c 'IObj.withMeta'` on our `javap` against the
reference's is greater in 7 classes and equal in 283, with **67 extra blocks in
all, 55 of them in `core__init`**.

**The cause, read off `core/server$validate_opts`.** Our emitted `server.clj`
line 51 column 83 is `'([{:keys [name port accept] :as opts}])`, the value of
an explicit `:arglists` in the attr-map, and the class carries
`{:line 51 :column 83}` on it. `LispReader.ListReader` attaches `:line` and
`:column` to **every list it reads** -- vectors, maps and sets get none -- so a
quoted list written in the text always carries them. The reference's value is
`(list 'quote (sigs fdecl))`, built by `defn` at macroexpansion out of the
parameter vectors with `loop`/`conj`, so it is a list no reader ever saw and it
carries no metadata. We write 133 `:arglists` across the emitted tree where the
reference sources write **43**; the other 90 are the macro's own.

**Dropping the key is not available, and this is the measured part.** Our
parameter vector is the *expanded* one -- `([p__1] (let [map__1 p__1 ...] ...))`
where the source wrote `[{:keys [name port accept] :as opts}]` -- so `sigs` over
our params computes `([p__1])` and the var's `:arglists` becomes wrong. Dropping
all four from the emitted `server.clj` and pricing with `cljone.sh` takes
`core/server__init` from **144 to 231, every instruction of it `minus`** -- the
reference has what we then lack. The explicit `:arglists` is the only place the
source's destructuring form survives our emission.

**So the rule is the destructuring resugar of a fn's parameters**, not a
metadata rule: restore `[{:keys [...] :as opts}]` as the parameter vector from
the `let` chain `CloiureSugar` already rebuilds for bindings, then omit
`:arglists` wherever `sigs` over the restored vectors reproduces it. Both halves
are needed and neither alone is worth anything. It is a **wide-radius text
change** -- every `defn` with a destructured parameter moves -- so it wants its
own round with nothing else in flight, and the column tax runs in its favour for
once, the restored form being shorter than the attr-map it removes.

`.tmp/dropargl.py` removes an `:arglists` entry from an emitted tree and
is what priced the dead end; note that a bare `{}` left behind is legal in
`defn` but an over-eager cleanup of it ate `(defonce ... servers {})`'s value
and produced a syntax error at `server.clj:28`.

**Half of it closed on 2026-09-06 and the residue is three named blockers.**
`CloiureSugar.map` and `lift` already rebuild a parameter destructuring; what
was missing was that `CloiureWriter.merged` threw the source's spelling away.
With `canon` canonicalising `{:keys [a b]}` against `{a :a b :b}` and `merged`
taking the want's token, `java/process__init` and `genclass__init` stopped
writing `:arglists` at all and `cl_format__init` lost the one it had to a
nested `^String`; `288 -> 285` with `instant__init`, `java/process__init` and
`core_print__init` byte identical and `reflect/java__init`,
`cl_format__init` and `genclass__init` at 0 instruction mass.
The five META classes left are blocked by three things `map()` cannot reach --
an `:or` default making `get` three-argument, an unread key binding sunk into
the body as a discarded `(get map__1 :k)` in a `do` chain, and a namespaced
`:cloiure.error/keys` -- and `doc/NOTES.md`, "The `__init` seam", has the
per-class table and the count behind each.

**The family was settled per site on 2026-09-06 and the destructuring was never
the mass.** Joining every `:arglists` our tree writes against every one the
reference source writes, on `(file, name)`, gives **ours 120, reference 37,
matched 37, extra 83, reference-only 0** -- and 68 of the 83 are `cloiure/core`
macros that never reached `defmacro`, 8 are the destructuring, and 8 are the
`def-aset` family the reference builds from a syntax quote. The first is closed,
worth **1876 of the front's 6044 instruction mass with 0 classes gained or
lost**; `doc/NOTES.md`, "`META` settled by a per-site join". What is left here is
the 8 destructuring sites, worth roughly 450 mass across `core__init`,
`core/server__init` 116, `repl__init` 106, `main__init` 72 and
`tools/deps/interop__init` 28, and the three blockers above are still exactly
what stands in front of them.

## The last `doseq` the resugarer declines is a `let`-extent asymmetry (2026-09-06)

`generate-class`'s `(doseq [[pclasses super-pclasses] ctor-sig-map] ...)` is the
one remaining `alike` bail in the module, and it is worth **27 rows in 4
classes** -- `core$generate_class$emit_forwarding_method__1` (21),
`$emit_get_var__1` (4), `$fn__5` and `$fn__6` -- plus whatever
`core$generate_class` itself carries on the instruction front.

The two copies of the body are character-identical for 1509 characters and then
diverge:

```
A  ... (do (let [n__2__auto__1 (long (count pclasses))] (loop [i 0] ...)) (do (.invokeInterface ...
B  ... (do (let [n__2__auto__4 (long (count pclasses))] (do (loop [i 0] ...) (do (.invokeInterface ...
```

The source is `(dotimes [i (count pclasses)] ...)` followed by
`(. gen (invokeInterface ...))`, so **A is right and B sinks the continuation
into the `dotimes` `let`**. The same bytecode, twice, read two different ways.
Relaxing `alike` to tolerate the `do` nesting is not the fix: `derecur` takes
its body from the *walk* arm, so the resugared `doseq` would carry B's wrong
scope. The question is why the second copy's `let` extends, and it is the
`sunk`/scope family rather than a placement one.

## A bare-symbol placement key cannot use `seconds`, and `indexOf` is why (2026-09-06)

`hits()` consults the `seconds` map only for a key opening with `(`, `[`, `{` or
`#`. A bare symbol is matched with `String.indexOf`, which is a substring match:
`p` matches inside `sp1`, `m` inside `meta`. So for every atom key the only
usable placement is the single-occurrence path, and `places` holds
`all.first()` -- the *least* of the lines recorded for it -- which means a row
wanting any later line has no hit at all. `core$some_fn$sp1__1` is the clean
case: `p` carries `[7681, 7682, 7683, 7684]` and occurs from position 5 to 125,
and both of the class's wrong rows want 7681.

The rule this licenses is a token-boundary match for atom keys rather than a
substring one, which would let `seconds` apply to them. **It was built and
measured on 2026-09-06 and it is not a rule**: the token match alone gains 0 and
loses 2, and admitting atom keys to `seconds` on top of it gains 3 and loses 12,
because an atom key's occurrences include its own binding sites and a binding
site carries no placement, so the pairing is shifted by one. `some_fn$sp1__1`
does not move under either -- `p` occurs many times as a token too. See
`doc/DEAD-ENDS.md`, "`hits()` and the `seconds` map: three ways to pair
placements with occurrences", and the full partition of the 24310 key
evaluations in `doc/tables/2026-09-06-hits-seconds.md`.

## `pr-with-base` calls itself: a direct link names a var we cannot see is dynamic (2026-09-06, CLOSED)

**Closed the same day.** The claim below that the target var's `:dynamic`
metadata "lives in *another* unit's `__init`" is wrong: `ObjExpr.emitVarValue`
emits `Var.get()` for a dynamic var and `Var.getRawRoot()` for one that is not,
so the alias def in the *calling* unit's own `__init` carries both halves of the
lookup. See `doc/RULES.md`, "A direct link to a dynamic var's function names the
alias, not the var", and the `doc/NOTES.md` entry of the same day. The rest of
this entry is kept as written, because its evidence is right and only its
pricing was wrong.


**`cloiure/pprint/pprint_base.clj` comes back wrong, not merely different, and
three probes now see it.** The source is

```clojure
(def ^{:private true} orig-pr pr)
(defn- pr-with-base [x]
  (if-let [s (format-simple-number x)] (print s) (orig-pr x)))
```

and the emitter writes `(pr x)`. `cloiure.core/pr` carries `{:dynamic true}`,
and `pprint` binds `#'pr` to `pr-with-base` itself whenever `*print-base*` is
not 10 or `*print-radix*` is set, so the emitted function recurses:

```
                    original          emitted
*print-base* 16     "ff"              !java.lang.StackOverflowError
*print-radix* true  "255."            !java.lang.StackOverflowError
plain               "255"             "255"
```

The reproduction is ten seconds: seed a work directory from
`build/modules/alliin.cloiure` with `build/alliin.cloiure.stage1`, put the one
emitted `pprint_base.clj` in front of `src/alliin.cloiure/share/classes` on the
classpath, and evaluate
`(binding [cloiure.pprint/*print-base* 16] (cloiure.pprint/write 255 :stream nil))`
-- the same `out:one:src` layout `cljsubst.sh` builds.
`test/battery/behave.clj` now carries
`pprint/write-base`, `pprint/write-radix` and `pprint/pprint-base`, and they are
the only thing in the project that sees it. `cljsubst.sh` compiles the file
happily, `cljround.sh` never reaches this namespace, and the class is one of the
68 `OTHER` at `differing=262` with an eight-instruction delta that reads like an
ordinary direct-linking difference.

**The evidence is in the class file and the emitter is reading it backwards.**
The reference emits `invokestatic cloiure/core$pr.invokeStatic`. Clojure
direct-links a var call only when the var is not `^:dynamic`; a source-written
`(pr x)` compiles to `getstatic const__N; Var.get(); checkcast IFn;
invokeinterface`, which is exactly what our round emits, and `Var.get()` rather
than `getRawRoot()` is itself the compiler saying the var is dynamic. So an
`invokestatic` to `<ns>$<name>.invokeStatic` whose var is dynamic **proves** the
source named some other, non-dynamic var whose root is that function.

Which one is a two-step lookup and neither step exists yet.
`CloiureNames.callName` returns the name from the fn class and the site is
`CloiureBody`'s `InvocationType.STATIC` arm. It would need (a) the target var's
`:dynamic` metadata, which lives in *another* unit's `__init` -- `CloiureWriter`
already reads `top.def.meta` for `:dynamic true`, but only for the namespace it
is writing -- and (b) a def in the calling namespace whose value is a read of
that var, which `CloiureNs`'s `Def` records already carry for the namespace
being written. Both are cross-unit or ordering-sensitive and neither was
attempted here.

A narrower rule that needs only (b) -- prefer a local alias whenever the
namespace defines one -- would misfire in any namespace that both aliases a
function and calls it directly, and was not scored.

## `core$refer` gained on its branch and did not gain on master -- CLOSED (2026-09-06)

**It was the first candidate and the resolution itself.** The merge kept
`nilGuard` conjoined in `ifCore`'s outer gate while adopting the branch's body,
so the branch's `nilGuard || nilAtArm` disjunct sat behind a gate that already
required `nilGuard` and could never fire. Deleting the conjunct restores both
rules composed: `class=2718 differing=247 -> 246`, `core$refer` gained, nothing
lost, and the decompile differs from master's in exactly the four `.clj` files
the rule's radius names. `doc/NOTES.md`, "The merge kept `nilGuard` in the outer
gate". The paragraphs below are the statement as it stood.


**Branch `recurdup-sink` measured `core$refer` byte identical; merged, it still
differs by 162 `javap -p -c -constants` lines.** Both of its rules are present
and the first one demonstrably fired -- the emitted `core.clj` now carries the
source's own `(let [ns (or (find-ns ns-sym) (throw ...)) fs ...] ...)` where
master previously wrote the hoisted `or__1__auto__` binding. What is missing is
the second half: the reference has **4 `aconst_null; pop` pairs we do not**, and
a slot-16 shift follows them, which is exactly what `rawNils`/`nilAtArm` was
built to supply.

**The merge resolved a real conflict in `ifCore`'s guard condition and that is
the first place to look.** Two agents changed the same `if` in the same round:
one relaxed the merge gate to require only the kept arm's merge to be null and
to return the falling arm's through `setMerge` (measured at 4059 gate visits, 70
qualifying, 0 passing before), the other kept the old both-null test and added
`nilAtArm` as a disjunct in the body. The body merged cleanly; the condition did
not, and it was resolved in favour of the relaxed gate, whose `fell` local the
merged body uses. On paper the relaxed gate is a superset -- when both merges
are null, `fell` is null and its extra `(fell == null || after == null)` clause
holds -- so it should not be able to refuse a site the stricter one accepted.
**That reasoning has not been checked against the running code**, and a
`getenv`-gated print at the two conditions over one `cloiure.core` decompile
would settle it in one run.

The other candidate is interaction rather than resolution: the branch was cut at
`e429fbea` and master has since merged the `doseq` walk-recur rule, the
statement-guard relaxation, the `#()` parameter rekey and the dynamic-var alias.
The `doseq` rule in particular changes what the tree looks like at a
continuation. Take a decompile at `e429fbea` plus the branch and one at master,
and diff `refer`'s emitted text between them; the two rules' own radius counts
(1 site for the sink, 12 sites in 4 files for the nils) make that cheap to read.

## `min-key` and `max-key` are wrong output, and `flatten` is why (2026-09-06)

`cloiure/core$min_key` and `core$max_key` emit their multi-arity loop body
without its `(if (<= kw kv) ...)` test, so `(min-key count "bbb" "cc" "a")` is
`"cc"` from our emission and `"a"` from the reference. `doc/NOTES.md` has the
probe and the cause: `CloiureBody.flatten` accepts an `IfStatement` in its
recursive case and concatenates both arms' stores, and `value`'s `recurBreak`
path and `recurForm` both build a `recur` out of the result.

**The radius is exactly three sites and it is measured.** Building the strict
`flatten` and decompiling the whole of `build/modules/alliin.cloiure` turns
every accepted branch into a placeholder, and there are three:
`core$min_key.invokeStatic`, `core$max_key.invokeStatic` and
`core/VecSeq.hashCode` -- 65 of the 170 instructions the nine remaining
scope-difference classes carry, and three of the four `RECURSHARE` members.
`VecSeq.hashCode` loses the `(nil? v)` arm, which a `Vec` of primitives can
never take, so it is wrong and unobservable. `doc/tables/2026-09-06-flatten-branch-3.md`
has the table.

**What is priced.** Refusing the branching statement is one line and yields a
placeholder rather than a fix; it is in `doc/DEAD-ENDS.md`. The rule that would
close it is for `value` and `recurForm`, given a continue destination that is an
`IfStatement`, to render `(if COND (recur ...) (recur ...))` -- the reference's
own shape, which is what puts the extra `nop; nop; athrow` dead block in the
reference and files all three classes as `RECURSHARE`.

**Neither class is in `test/battery/`.** Two probes -- `(min-key count "bbb"
"cc" "a")` and `(max-key count "a" "cc" "bbb")`, both three-or-more-argument
calls where the first two arguments do not already decide -- are what would have
caught it, and two arguments never can, since the two-argument arity is a
separate and correct body.

## Sink a `let` to its `LocalVariableTable` range, not to the covering form (closed 2026-09-07)

**Landed as `CloiureSugar.sunkScope`, not as a change to `CloiureBody.sunk`, and
worth `190 -> 189` with a radius of one emitted file.** The form specified below
is inert -- 482 `sunk` calls in `cloiure/core` with `start > 0`, the row's end
matching a descent level at 4 and the match being the innermost level at all 4 --
and `the_array_class` never reaches the descent, because the `or` expansion's own
binding is a sibling of `cn`'s. `doc/RULES.md` has the rule and
`doc/DEAD-ENDS.md` the three shapes that were measured. The rest of this section
is kept as it was written.


`CloiureBody.sunk` picks the depth to sink a binding to by walking `covering`
down to the innermost sub-form that holds every textual occurrence of the name.
That is one or two levels too deep wherever the source's `let` wraps a call
whose *operator* also reads the name. `cloiure/core$the_array_class` is the
worked case: the occurrences of `cn` all sit inside the `(if …)`, the reference
opens the `let` around `(buildArrayClassDescriptor …)` one level above it, and
the class file says so -- `cn`'s row is `5 86 1 cn`, ending at pc 91, before the
`invokestatic classForName` at 94.

**The rule wanted is the smallest sub-form whose emitted bytecode range covers
the local's `LocalVariableTable` row.** `CloiureBody` already re-parses the code
through `StructMethod.expandData` for `copyStores` and for the operand-stack
depth, so the range is available at render time. Priced: the hand patch makes
`the_array_class` byte-identical, closing nine shifted pool indices and one LVT
length at once (`doc/tables/2026-09-07-pool-tier-12.md`).

The population it could reach is at least `core$asm_type`, `core$drop_while
$fn__1$fn__1` and `core$the_array_class` -- three of the 12 pool-index classes
whose only difference is one scope length -- and an unknown share of the 106
`LineNumberTable`-only ATTR classes, since a scope that closes in the wrong
place also moves the lines below it. **Score it against the classes that already
match first**: CLAUDE.md records a widened sink gate reaching 94 classes of
which 21 were already byte-identical, and a reordering rule firing in a
byte-identical class can only lose it.

## `cloiure/pprint$compile_directive`: the sink cannot see past a shadowed name (2026-09-07)

**The whole six-binding `let` belongs inside the second element of a vector
whose first element the reference evaluates before it, and the reason no sink
reaches it is that the two `offset`s are spelled the same.** `cl_format.clj
:1719-1727` is

```clojure
[(struct compiled-directive ((:generator-fn def) params offset) def params offset)
 (let [remainder (subs rest 1) offset (inc offset) … ] [remainder offset])]
```

and we emit `(let [remainder … offset (+ offset trim_count)] [(struct …)
[remainder offset]])`. It is a **reordering**, not a placement: `javap` puts
`cloiure/core$struct.invokeStatic` at **383** and `remainder`'s
`LocalVariableTable` row at **399..607** in a method of 610 bytes, so the
reference computes the vector's first element first and we compute it last.
`cljone.sh` and `mass.py` are blind to it by construction.

Two blockers, both measured with a print at the emission site
(`LETDBG cloiure/pprint$compile_directive`, one line per binding):

- At the **outermost** binding, `remainder` slot 15, `out` is the rest of the
  chain, and `sunk`'s descent stops at the first `(let` because `let` is in
  `UNSUNK`. Correctly so -- sinking *into* a `let` body would change scope. The
  chain has to move as a unit, which no rule here does.
- At the **innermost** binding, `offset` slot 20, `out` **is** the vector, so
  there is no `UNSUNK` head in the way and the sink is one step. It still
  fails: `sunk` counts occurrences of the *name*, and `(struct compiled-directive
  … def params offset)` mentions the outer `offset` (slot 16, row 409..607) by
  the same spelling, so `lo`..`hi` spans both vector elements, `covering`
  returns null on the first descent, `start == 0` and the rule returns null.

So the population wants a **chain sink** keyed on the bindings' shared row end
-- all of `remainder`(399..607), `offset`(409..607), `trim?`(535..607),
`trim_count`(567..607), `remainder`(579..607) and `offset`(594..607) close at
607 where the method runs to 610 -- and a sink that resolves names rather than
counting them. Mass 4. Not priced further.

## `cloiure/pprint$pprint`: the lift is three edits, and `closesAt` is the first (2026-09-07)

`doc/DEAD-ENDS.md`, "`sunk` refusing a binding whose scope spans the method",
established that `sunk` did not put `with-pretty-writer`'s `base-writer#` inside
the `hash-map` argument. What would take it out is `hoistedOut`, and the exact
shape of the work is three coordinated edits rather than one:

1. `hoistedOut` reads `parts.get(1)` only. The `let` here is `parts.get(2)` of
   `(hash-map #'*out* (let [base_writer__1__auto__ writer new_writer__1__auto__
   (not (pretty-writer? base_writer__1__auto__))] (if new_writer__1__auto__ …)))`,
   so it wants a scan over parts with "every earlier part is a literal or a
   var-quote" as the guard.
2. `closesAt(pairs.get(i), after)` requires the row to close **exactly** at the
   invocation's bytecode end. `base_writer__1__auto__`'s row is `4..212` in a
   method of 212 bytes and the `hash-map` call ends near 46, so the guard
   refuses. Relaxing it to "closes at or after, and the end is the maximum in
   the table" is narrow, and it is what lets the lift chain outward through
   `push-thread-bindings` on the next `hoistedOut` call.
3. The lift then has to pass the **statement** boundary, and that is where the
   `binding` rule collides with it: `oneExprentAt`'s else arm wraps `(let [] …)`
   around the sequence when `s.startsWith("(push-thread-bindings (hash-map ")`,
   and after a successful lift `s` starts with `(let [`. Stopping at step 2
   gives the right instructions and a `LocalVariableTable` end at the statement
   rather than at 212 -- the reference is `(4,208,2,base_writer__1__auto__1)`.

Mass 8, one class. Not built.

### `ARMPOP`: an `if` arm's first exprent owns the truthy test's `pop` (2026-09-07)

**3 classes of the `cloiure/pprint` line front and the offset is named.** The
arm of a Clojure `if` begins, in the bytecode, with the `pop` that discards the
duplicated test value, and that `pop` lies under the *test's* `LineNumberTable`
row. `CloiureBody.lineAt` reads the row in force at the exprent's own first
offset, so an arm whose first statement starts there is placed one line above
where the source wrote it.

`pprint$single_defn` is the worked case and it is instrumented rather than
argued. Reference table:

```
258:0  260:14  261:30  261:47  261:53  261:76  261:79
262:92  262:109  262:115  262:138  262:141  263:150
```

The else arm starts at pc 88, which is the `pop`; pc 89 is `ldc " ~@_"`, a
constant that writes no row of its own; the first row of the arm's own code is
262 at pc 92. An instrumented `expr()` shows the arm's application placed
correctly --

```
EXPR line=262 exact=true bc=141 InvocationExprent |((fn [& args__2__auto__] ...
EXPR line=261 exact=false bc=89 ConstExprent |" ~@_"
```

-- and the sunk `format_in__2__auto__` binding taking 261 from pc 89. That 261
then wins the merged `let`'s span in `CloiureSugar.merged` and the whole
`formatter-out` expansion opens on 261, so the `((fn ...))` invoke at pc 138/141
writes 261 where the reference writes 262.

`pprint$pprint_cond$fn__1` and `pprint$write_initial_lines$fn__1` are the same
fact without a sunk binding: `(.write ^java.io.Writer *out* " ")` at
`dispatch.clj:333` and `(write-to-base prefix)` at `pretty_writer.clj:351` are
each the first statement of a `when` body and each lands on its test's line.

**Built and closed on 2026-09-07 at one class**: `doc/RULES.md`, "A row in
force at an `if` arm's discarding `pop` belongs to the test, not to the arm".
The gate the entry above did not name is that the replacement row must lie
inside the same arm -- without it the rule is the +2/-18 dead end arriving from
another direction and measures **+2 / -9**. Two of the three classes named here
were mis-attributed: `pprint$pprint_cond$fn__1` and
`pprint$write_initial_lines$fn__1` are the duplicate-text cause, `record`
keeping the minimum line for `(.write ^java.io.Writer *out* " ")` and
`(write-to-base prefix)`, each written three and four times in its own file, and
neither moves under any shape of the arm rule. `single_defn`'s placements are
all correct now and the class still differs: the merged `let`'s own text is
placed at -1 because `CloiureSugar.merged` rewrites the key `expr()` placed it
under, so the form opens wherever the cursor already is and the two remaining
rows are `261: 138` and `261: 141`. That is a `rekey` on the merge.

### A `formatter-out` resugar for `cloiure.pprint`, sized and not built (2026-09-07)

`cl_format.clj:1928`'s `formatter-out` expands to a 250-character
`(let [format-in# ... cf# (if (string? ...) ...)] (fn [& args#] ...))` and
**25 of them are emitted into `dispatch.clj`** against 30 uses in the source.
It is the same shape as the two families that did close in `pprint` --
`pprint-logical-block` for 7 and the `for` comprehension for 2 -- a private macro
whose expansion the writer emits verbatim, and the gate would be
`CloiureSugar.pprintNs()`, which already exists for `pprintBlock` and reads
`CloiureSugar.where(unit.namespace)` rather than the per-file `locals` set.

It is sized at **1 class**, `pprint$single_defn`, and refused on that. Its
placement defect is `ARMPOP` above rather than the expansion, so folding the
expansion does not by itself move the line; and the emission is 250 characters
shorter than what it replaces at every one of the 25 sites, which moves the
reader `:column` of every sub-form after it on the line and puts every currently
byte-identical class of `dispatch.clj` at risk for one class of gain. The
gensym arithmetic is the one part that is free: `format-in#`, `cf#`, `args#` and
`navigator#` are syntax-quote auto-gensyms baked into the macro body in
`cl_format.clj` and re-used unchanged at every expansion, so resugaring consumes
nothing.

Mass 8, one class. **Built and closed on 2026-09-07**, and all three edits were
needed: `doc/RULES.md`, "A binding that outlives the call it sits in was written
outside it". Step 3 turned out to be the `(let [] ...)` wrapper itself rather
than a collision with it -- `liftedPush` puts the continuation inside the lifted
binding vector where the empty one used to go. The class's `javap -p -c -l
-constants` delta is **128 -> 2** and the 2 are one `LineNumberTable` row that
was already wrong in the base decompile.

## `cloiure/core$emit_method_builder`: a source-written binding nothing reads (2026-09-07)

**The whole class is one missing `LocalVariableTable` row and the source says
plainly that the binding is there.** `core_deftype.clj:603` opens
`(let [methodk (keyword method) gthis ... ginterf ...] ...)` and `methodk` is
**never read** -- it occurs once in the file, at its own binding. Clojure emits
the store anyway and `LetExpr.emit` writes the row, so the reference carries
`5 534 7 methodk` and we carry nothing at slot 7; the class is `POOLIDX` and the
whole pool difference is that one `Utf8`.

We emit `(do (keyword method) (let [gthis (with-meta (gensym) {:tag
'cloiure.lang.AFunction}) ginterf (gensym)] ...))` -- the initialiser kept as a
statement and the binding dropped, which is what an unread store looks like
without the table. **The table is the discriminator and it is already read**:
a slot with a `LocalVariableTable` row whose name is not a compiler temp was
written by the source whether or not anything reads it. The risk is the reverse
direction -- an emitted `let` for a store the source did not write -- and that
population has to be counted before the rule is worth building, because every
`(do I rest)` the decompiler writes today for a 0-read store is a candidate.

Mass 0, one class, `javap -p -c -constants` delta is the pool alone. Not built.

## A leading exprent of an if-region rendered as a value belongs above the enclosing form (2026-09-07)

The region a `value()` call renders for an argument begins at the head block of
the `if`, and any exprent that block already carries goes into the argument with
it. Three classes of the instruction tier are that one fact.

- **`cloiure/test/junit$message_el`**, mass 0. Source `(indent)` /
  `(start-element tag false (if message {:message message} {}))` /
  `(element-content ...)`; ours `(element-content (do (start-element tag false
  (do (indent) (if message ...))) ...))`. The reference runs `indent; pop`
  before it loads `tag`.
- **`cloiure/test/tap$print_diagnostics`**, mass 0. The same shape with an `ldc
  "  actual:"` for the leading exprent.
- **`cloiure/pprint$exponential_float`**, mass 86, the binding form of it: the
  head exprent is `w_mantissa (if w (- w exp-width))`, so `letHead` puts a whole
  `let` inside `round-str`'s fourth argument. Priced with `cljone.sh` on a hand
  patch at **86 -> 2**, and the residual 2 is a clearing store on the exit path,
  so the ordering rule alone closes **no class** here.

The discriminator is available: the leading exprent's bytecode range ends before
the enclosing call's first argument is evaluated. What is missing is a seam --
`value()` has no way to emit anything above the form it is a value for, and
`hoisted`'s `above` is per binding rather than per region. `sunk` is not
involved and its gate declines all three correctly, which was checked by tagging
each of the six helpers that can produce a `let` at that site with an
`ALLIIN_SUNK`-gated print.

## The mass-0 rows are at least two causes

`cloiure/core$with_open` is mass 0 and differs only in which of two constants
was registered first -- `Long.valueOf(0)` before `Symbol.intern("do")` in the
reference, the other way in ours. That is the order the emitted text mentions
each constant, so it belongs to the pool tier. Any rule aimed at "the thirteen
reordering classes" has to be scored against the evaluation-order half alone.

## `repl$doc`'s `cond` opens one line late, and it is a placement question (2026-09-07)

**The source is right and the class still differs by four rows.** With `ifLet`
reading a `cond` in test position (`doc/RULES.md`, "`if-let` reads a `cond` in
test position and a `do` with a tail") `cloiure/repl.clj:136` comes back as
`(if-let [special_name ('{& fn catch try finally try} name)] THEN (cond ...))`,
which is `repl.clj:136-142` character for character in shape. `cloiure.repl$doc`
carries four `line 138` rows -- pcs 213, 420, 590 and 821, the four tests of the
`cond` chain, all at the line the `(cond` token sits on, because `cond` is a
macro and everything it expands to inherits its form's line.

The emitter writes `(cond` on **139**, and before this rule it wrote it on
**136**: the count is 4 rows either way. 136 is what no cut at all looks like --
the `cond` never existed at render time, so no `place` call names its text; 139
is the first clause's own value, `` `(#'print-doc (#'special-doc '~name)) ``,
whose cut fires because the whole `cond` is emitted on one line and the value's
key is the only one on it.

What it wants is a cut at 138 keyed on the made `cond` form. `CloiureSugar.cond`
builds it with `built('(', kids)`, which carries no `start`/`end`, so `rekey` has
nothing to transfer; the line is recoverable, being the line of the outermost
`if` of the chain the `cond` replaced, which `places` already holds under that
`if`'s own text. Not attempted -- it is `rekey`'s territory rather than a
matcher's, and the same shape may reach every `cond` in the module, so it wants
scoring against the classes that already match before anything is written.

## `cloiure/pprint$compile_directive` writes the wrong `offset` into its compiled directive (2026-09-08) -- CLOSED the same day

**A `let` hoisted out of a vector literal captures a name the moved form reads,
and every measure in this project calls it clean.** `cl_format.clj:1708` ends
with `[(struct compiled-directive ((:generator-fn def) params offset) def params
offset) (let [remainder … offset (inc offset) … offset (+ offset trim-count)]
[remainder offset])]`. We hoist the `let` above the vector and write the
`struct` call inside it, so `((:generator-fn def) params offset)` reads the
innermost `offset` rather than the function's own. The class file settles it
without argument: the reference loads slot 10 at that `IFn.invoke` and we load
slot 20, which is `(+ offset trim-count)`.

```clj
(require 'cloiure.pprint)
(let [f (ns-resolve 'cloiure.pprint 'compile-directive)
      r (f "\n   a" 5)]
  (println "offset-in-struct" (:offset (first r)) "rest" (second r)))
```

reads `offset-in-struct 5 rest [a 9]` against the reference build and
`offset-in-struct 9 rest [a 9]` against the emitted one. `cljsubst.sh` is 45 of
45, `behave.sh` is `differ=0 ph=0 meta=0 val=0`, the placeholder census is 1 and
all four sweeps are 0 -- `:offset` on a compiled directive is only consumed by
`format-error`, so nothing the battery calls looks at it.

**The probe is deliberately not in `behave.sh`.** Arming it would turn every
other agent's gate red for a defect none of them owns; arm it with the fix.

Two separable questions. The **hoist** is `sunk`'s family, the same one
`cloiure/reflect/AsmReflector$fn__6` shows without a capture -- a `let` in
argument position rendered above the enclosing form -- and it is order-only
there. The **capture** is its own rule and cheaper: the emitter names both slots
`offset` from their `LocalVariableTable` rows, so moving a form that reads the
outer slot inside a `let` that rebinds that name silently rebinds the read.
Refusing the hoist, or renaming, when the form being moved inside reads a slot
whose name the `let` rebinds is checkable from `letSlots` and the rows already
in hand. Neither is built. `doc/tables/2026-09-08-ifarg-two-gates.md` has the
bytecode and the probe.

**Closed on 2026-09-08, and neither named half was the separable one.** There is
nothing for a refusal to refuse -- the plain fall-through is what writes the
wrap -- and a rename after the fact is impossible, because the occurrences that
would have to move are spelled like the ones that must not. What closed it is
the sink learning whose read each occurrence is: `freeSpots` for `lo..hi`, and
the binding's own `LocalVariableTable` row against each child's `SPANS` entry
when the free occurrences straddle two children, with `letSunk` walking the
already-merged chain inward after it. `doc/RULES.md`, "A binding sinks to the
sub-form its own `LocalVariableTable` row covers, and the chain follows it":
`class=2718 differing=153` either way, 0 gained and 0 lost, radius two emitted
files, and the class's `javap -p -c -constants` delta against the reference
**346 -> 0**. The probe is armed in `test/battery/behave.clj`.

## `core$subseq` and `core$rsubseq` are the mirror of the `pprint$write` lift, in `sunk` rather than in `lifted` (2026-09-08) -- CLOSED the same day, and the diagnosis in it was wrong

**Same discriminator, opposite direction: a binding whose store runs on an empty
operand stack must not be sunk *into* a call's second or later argument.**
`core.clj:5266` is

```clj
([^cloiure.lang.Sorted sc start-test start-key end-test end-key]
 (when-let [[e :as s] (. sc seqFrom start-key true)]
   (take-while (mk-bound-fn sc end-test end-key)
               (if ((mk-bound-fn sc end-test end-key) e) s (next s)))))
```

and we emit

```clj
(let [temp__2__auto__ (.seqFrom ^cloiure.lang.Sorted sc start-key true)]
  (if temp__2__auto__
    (take-while (mk-bound-fn sc end-test end-key)
                (let [[e :as s] temp__2__auto__] (if ((mk-bound-fn …) e) s (next s))))
    nil))
```

The `[e :as s]` destructuring `let` is sunk into `take-while`'s **second**
argument, past `(mk-bound-fn sc end-test end-key)`, which also stops
`CloiureSugar` resugaring the `when-let`. In the reference the destructure is the
`when-let`'s own binding, so its stores run before `mk-bound-fn` is called and
the operand stack is empty at them; ours has `mk-bound-fn`'s value on the stack.

**What it wants is `opensEmpty` on `sunk`'s side.** `doc/RULES.md`, "A binding
whose store runs on an empty operand stack was written in front of the call",
added it to `lifted` and measured 0 gained, 0 lost, radius one file. The mirror
is: in `sunk`'s descent, when the chosen child is not the **first** part of its
enclosing form and the binding's `LocalVariableTable` row opens at depth 0,
refuse the sink. `sunk` has the row (`bound.getLVT()`) and the descent already
knows the child's range; what it does not yet have is the child's *index* among
the enclosing form's parts, which `topRanges` gives in one call.

**It is not the same as widening `stackAfter`.** `sunk`'s existing
`stackAfter(as) <= 0` sits inside the `earlier >= mine` arm, and hoisting that
whole arm's three guards to unconditional refusals measured **0 gained, 5 lost**
-- `doc/DEAD-ENDS.md`, "`sunk`'s three guards are bypassed by an earlier exprent
on purpose". The argument-index restriction is what the hoist was missing: the
five it lost are sinks into a *first* argument or into no argument at all, where
depth 0 proves nothing.

Not built. Both classes are still differing, and `cloiure/pprint$write`'s own
close leaves only pool indices and four line rows.

**Closed on 2026-09-08, and none of the paragraph above is right about where the
text comes from.** Instrumented, every binding of `cloiure/core$subseq` returns
through `letHead`; `sunk` never fires in the class. What leaves the destructure
inside `take-while`'s second argument is `lifted`'s `inert` scan refusing to
hoist past `(mk-bound-fn sc end-test end-key)`, and the fix is a second
condition beside `opensEmpty` rather than a mirror of it -- `doc/RULES.md`,
"An earlier argument that is a call, not a token, is liftable past when the
binding's stores run first". `class=2718 differing=137 -> 135`, both classes
byte identical from a `javap` delta of 52, 0 lost. The mirror rule as priced
would have refused nothing: over the whole clj half `sunk` fires at 18 sites in
12 classes and the depth is 1 or more at every one. `doc/DEAD-ENDS.md` has that
census.

## `pprint$exponential_float`'s `navigator` clear is not on `loopValue`'s exit seam (2026-09-08)

**The obvious seam does not reach it and the instrumented range says why.**
`loopValue` already has the shape wanted: `hold=true` makes `curExitRest` return
`"nil"` and the loop render as `(do (discarded form) REST)` with `REST` the
continuation after the loop. Setting `hold` on a `clearsAtExit` test -- the
`aload N; aconst_null; astore N` idiom at `stats.get(i + 1)`'s first offset --
produces nothing here, because **there is no `stats.get(i + 1)`**. A gated print
at the site reads

```
LOOP 101,1685 next=- nstats=2 i=1
```

The `DoStatement`'s own range is **101..1685**, which *includes* the exit block
at `[1680,1685]`, and the loop is the last of two statements. The `navigator`
read is a statement **inside** the loop's own subtree, reached as the fall-to of
the body's trailing `if` whose other arm is the `recur`. So `curExitRest` is
never what produces it; `armTail` inside that `if` is.

What the rule wants is therefore a **peel**: render the loop without its
trailing exit statement and append that statement after the `(loop …)` form.
The machinery for taking exit text back out of a rendered loop exists --
`marks`/`spliced`/`hoisted` do exactly that for the `curExitRest` case -- and it
is keyed on `curExitRest` being called, which it is not here.

**The wide form of the test costs a `doseq`.** Without the `areturn`, the idiom
`aload N; aconst_null; astore N` at the join matches the head of any `when-let`
chain: with it, `cloiure/pprint/print_table.clj`'s `doseq` came back as its raw
`loop`/`chunk` expansion, because the `held` rendering is no longer the shape
`CloiureSugar` matches. Narrowed to `aload N; aconst_null; astore N; areturn` --
"read a local, clear it, return it" -- the rule fires **nowhere in
`cloiure/pprint`**, `exponential_float` included, which is the measurement above.

Worth 86 of the 335 reachable mass and a `CODE -> LINESONLY` promotion rather
than a close: after both hand patches five `LineNumberTable` rows are left.

## `pprint$inc_s`'s last row: the first clause is never placed at all (2026-09-08)

After the `cond` line rule `inc_s` has **one** wrong row. The reference carries
**two rows at pc 15** -- `575` for the `cond`'s own `if`, written before the test,
and `576` for `(neg? i)`, whose `InvokeExpr` writes its row before the callee.
We emit `575` twice, because the emitted text is `(cond (neg? i) ` on 575 with
only the clause *body* cut to 576.

**It is not a duplicate key and not the `cond` family.** `(neg? i)` and
`(apply str "1" (repeat (inc len_1) "0"))` each occur exactly once in the emitted
`cl_format.clj`. Instrumenting `CloiureBody.record` and `note` over a per-unit
decompile of that file, filtered to any text under 60 characters containing
`neg?`, prints `(neg? position)` at 118, `(neg? arg)` at 261, 366, 371, 405 and
411 -- **and nothing whatever for `inc_s`**. So the first clause of that `cond`
is never placed: this is the "a placement that never happened" channel, 23 rows
of the 266 at 550, and it wants the reason `expr()` is not reached for that head
exprent inside a `loop` body.

`deref_as_map` gets the same break and `inc_s` does not, so the two differ in
whether the first clause is placed at all, not in how the `cond` is placed.

## The popped binding: the arms are fixed, the `:else` read is not (2026-09-08)

Third use of the stack-trace instrument and it named the site in one run again.
With the anchor in place, a `new Throwable(…).printStackTrace()` on the built
string `(do (bigdec val) nil)` gives

```
at CloiureBody.oneExprentAt(CloiureBody.java:2216)
at CloiureBody.oneExprent(1982)  <- exprs(1956) <- value(1671) <- ifCore(4934)
```

and line 2216 is

```java
String seq = "nil".equals(after) && voidCall(e) ? kept : "(do " + kept + " " + after + ")";
```

**The arm's own rendering appends the `nil` because `exprs` returns `"nil"` when
it runs off the end of the block**, and the `voidCall(e)` exception is the only
thing that drops it -- correctly, since an arm whose value is discarded must
yield `nil` in Clojure. When a popped binding names the value, it is not
discarded, so the exception should extend to that case.

**A `keepArm` flag set while `poppedTail(stats, null)` finds a name fixes the
arms.** `pprint$base_str` comes back

```clojure
(let [xlated_val (cond (float? val) (bigdec val)
                       (ratio? val) (let [r val] (/ (.numerator r) (.denominator r)))
                       :else nil)]
  (apply str …))
```

against the source's `:else val` -- **three of the four clauses now match**,
where before every arm read `(do X nil)`. Measured `90 -> 90`, 0 gained and 0
lost, radius one emitted file, so the change is neutral and not yet worth
landing on its own.

**What is left is the `:else` clause and it is a different path.** The `:else`
arm is `val`, a bare local read whose statement is `[80,98]` in
`stats=[13-35 35-80 80-98 98-99]`. It is not an arm of any `if` -- the second
`if` has no else and falls through to it -- so it is rendered by the statement
sequence rather than by `value`, which is where `clearedRead` would have
recovered it. `live()` filters the clearing read out and the sequence yields
`"nil"`. **That is the last piece**: the same `keepArm` decision has to reach the
sequence path, or `clearedRead` has to be consulted there.

The three pieces to re-apply in one step next round are the scan anchor, the
`keepArm` gate on `oneExprentAt`'s `seq`, and the `(let […] …)` return at the
statement-sequence join; all three are shape-clean and measured neutral together.

## `core$fn__82` is not a popped-binding class: it is `UNBOUND`'s lifetime (2026-09-08)

The bytes were printed first and they name the shape immediately:

```
125: aconst_null   126: invokestatic RT.nth   129: pop   130: bipush 8 …
```

so the popped value is a **destructuring `nth`**, not a `let` init.
`core.clj:7255` is `[_ major minor incremental qualifier snapshot]` and
`snapshot` -- index 5 -- is never read, so its `astore` is a `pop` and the row at
130 on slot 9 is all that is left of it. **None of the four popped-binding shapes
applies**; this is the family `poppedBind`'s `destructured(s)` refusal exists to
keep out, and `CloiureSugar` already has the right function for it:
`unread(f, gvec, n)` looks the position up in `CloiureBody.unbound()`.

The name is there to be found. Printing the LVT runs gives

```
RUNS [[version_stream, properties, version_string, vec__1, _, major, minor,
       incremental, qualifier, snapshot, cloiure-version]]
```

so `vec__1` is at index 3 and the key `vec__1 5` is `snapshot`.

**And `unread` is called with the map empty** -- traced
`UNREAD gvec=vec__1 n=5 name=null size=0 map={}`. `clearSplits()` empties
`UNBOUND` between the `fold` that fills it and the sugar that reads it. **The
asymmetry is visible in the call**: `CloiureSugar.arity` is handed `places`,
`CloiureBody.splits()` and `CloiureBody.merges()` **as arguments**, while
`unread` reaches for `CloiureBody.unbound()` **live** off the thread-local.

A second, never-cleared copy of the map is **inert** -- `87 -> 87`, radius 0 --
so the entry is not merely cleared: under that key it is either never written
while this unit is being sugared, or written and collapsed to `"_"` by the
conflict rule against another body's `vec__1`. **The next print goes at the fill
site**: whether `vec__1 5` is ever written for this unit, and what the conflict
branch does with it. One more print at the place the last one stopped.

## The fill happens; the clearing is the whole of it (2026-09-08)

The print went where the last one stopped and the answer is unambiguous:

```
FILL cloiure/core$fn__82 key=vec__1 5 val=snapshot was=null collapse=false
```

**The entry is written, for `fn__82`'s own body, with no conflict.** So of the
two candidate bugs it is the first: `UNBOUND` is filled correctly and
`clearSplits()` empties it before `CloiureSugar.unread` reads it. The
never-cleared copy failed for a different reason, and the same print shows it --
**`vec__1 5` is written by eight bodies in `core.clj` alone**
(`fn$psig__1`, `process_annotation`, `condp$emit__1`, `prep_hashes`,
`pmap$step__1`, `fn__82`, `with_redefs_fn$root_bind__1`), so a map that outlives
the body collapses the key to `"_"` by its own conflict rule. **A per-body map is
required; a global one cannot work.**

## And the asymmetry is three sites, not one

`clearSplits()` empties **`SPLITS`, `MERGES`, `UNBOUND`, `SPANS` and `ROWS`**.
Of those five, `splits` and `merges` are handed to `CloiureSugar.arity` **as
arguments**; `unbound()`, `spans()` and `rows()` are read **live** off the
thread-local from inside `CloiureSugar`, one site each. `clearPlacements()` has
the same shape: `placements` is passed, `seconds()` (4 sites) and `pinned()` (2)
are read live.

So this is not one function's oversight -- **three of the five maps one clearing
call empties are read live by the code that runs after it**, and only the two
that are passed are safe by construction. `unread` is the one where it has been
shown to cost a class; whether the other four are exposed is a question the same
print answers, at their own read sites.

**The fix is to hand `unbound` to the sugar the way `splits` and `merges` are
handed to it**, which is a parameter through `arity` -> the destructuring
resugar -> `vector` -> `unread`, and worth doing for `spans` and `rows` in the
same change.

## ATTR's `let`-merge: neither candidate fix is the fix (2026-09-09)

The print went to `joined`'s guard as specified and what it found is that
**neither of the two candidates was needed**. The code *above* `joined` already
merges a direct chain unconditionally:

```java
CloiureSugar.Form body = f.kids.get(2);
if (!bindings(body) || body.split || !body.mark.isEmpty()) {
    return joined(f, body, places);
}
```

so `(let [A] (let [B] …))` becomes one vector whenever `bindings(body)` holds and
neither flag is set. Traced, that is exactly what happens for the whole of
`core$destmap_STAR_`'s chain -- `MERGE bindings=true split=false mark=|| f=(let
[gmap …]` -- until the `_`:

```
MERGE split=true mark=|| f=|(let [defaults_as (:defaults b)] …| body=|(let [_ (if (and …|
MERGE split=true mark=|| f=|(let [dm (if defaults …]        …| body=|(let [_ (and new_or_code …|
```

**`body.split` is the blocker, and it is not derived from the evidence.**
Simulating `SPLITS` over the reference table the way `CloiureBody` builds it --
run boundaries plus the strictly-enclosing-scope loop, with its
`order.get(i - 1).getEnd() == in.getEnd()` skip -- gives **15 pairs and not one
of them mentions `_`**; `"defaults_as _"` is absent. `MERGES` has it. So the two
sets agree and the flag disagrees with both.

**It is carried.** A stack trace at `carry`'s `if (was.split)` gives

```
carry(CloiureSugar.java:3037) <- folded(2988) <- rewrite(1086) <- rewrite(1025)
```

-- `folded(was, now)` rebuilds the `let` and carries `split` from a form that had
it onto **a different binding**, the `_` the popped-binding rule introduced. By
the orphaning-rewrite discriminator this is the rebuilt-vs-consumed question
again: the span belongs to the rebuilt node and `split` -- a scope fact about
*which binding* it was -- does not.

**So the fix is smaller than either candidate**: stop carrying `split` where the
bound symbol changes, or do not carry it from `folded` at all. Neither the
popped-binding sites nor `joined` needs to move. The next round should try the
narrower of those two and measure; the three classes are
`core$destmap_STAR_`, `pprint$compile_directive` and `pprint$fixed_float`, all
with their instruction streams already matching.

## `fixed_float`: `trailing` walks past the `let` it is looking for (2026-09-09)

The print went to `joined`'s guard as instructed and names the blocker in one
line:

```
JOINED stats=1 atIsBody=false join=false bindings=false split=false mark=|| pre=|| at=|navigator|
```

**`at` is `navigator`, not a `let`.** `joined` walks the body with
`for (; isDo(at); at = at.kids.get(at.kids.size() - 1))`, collecting the middle
forms as `stats` and following the **last** kid. `cl_format.clj:669-711` writes a
`let` whose body is two forms -- the `(if …)` and then `navigator` -- so the
emitted body is `(do (let [fixed_repr …] …) navigator)`, the `let` to be merged
is a **middle** statement, and the walk goes past it to the trailing symbol.
Every one of the six sub-conditions then reads false for the wrong node.

So `fixed_float` is not refused by `split` -- traced `split=false` at both the
outer guard and here -- and it is not the `rebound` question. **It is that a
`let`'s value form after the statements hides the `let` from the merge walk.**

The fix is in the walk rather than in the guard: `joined` should consider the
`do`'s statement forms as merge candidates, not only its last kid, or should
walk to the last *`let`* rather than the last form. Both are small; which is
right depends on what `stats` is then supposed to contain, and that is the next
print -- at the loop rather than at the guard it feeds.

## The `(and …)` duplicate key is the `seconds` live-read, and that defect now has its symptom (2026-09-09)

The print in `hits()` for the key `(and (:at params) (:colon params))` gives

```
HITS spots=3 all=null line=1369 secondsNull=false unique=false
```

**`all` is null**: the `seconds` map `hits()` was handed has no entry for the key,
so it takes the `all == null` branch, requires `at == text.lastIndexOf(key)`,
sees three occurrences and drops the placement. `hits()`'s third branch is built
for exactly this case -- it pairs each recorded line with a spot when
`spots.size() == all.size()` -- and it never runs, because `all` is empty rather
than `{1369, 1496, 1533}`.

**`rekey` does build that set, into the wrong map.** Its else branch writes
`CloiureBody.seconds()` -- the **live thread-local** -- at four sites, while
`hits()` reads the `seconds` **snapshot** carried on `Top`/`Def` beside `places`,
`exact`, `splits` and `merges`. So the three lines go into a map nobody reads and
the snapshot stays empty.

**This is the latent defect recorded at `a2d6ddd4` producing its symptom.** That
round found that `clearSplits()` and `clearPlacements()` empty five maps of which
only `splits`, `merges` and `placements` are passed as arguments, while
`unbound()`, `spans()`, `rows()`, `seconds()` and `pinned()` are read live from
inside `CloiureSugar` -- and it fixed `unbound` alone, on the grounds that the
other four were *latent defects with no known symptom rather than dead paths*.
**`seconds` now has one, and it is three classes**: `pprint$fn__26`,
`pprint$fn__41` and `pprint$fn__46`.

**The fix is the one already written down**: give `seconds` the `unbound`
treatment -- a snapshot on `Top`/`Def`, installed for the length of the `top` or
`arity` call, so `rekey` writes into the map `hits()` will read. One round, and
the same shape as `a2d6ddd4`.

## The declaration order is a hoisted `let`, and the 1822-to-11 bound does not apply (2026-09-09)

The question was what determines the order we emit a closure's captured fields
in, and whether the reference's own order tells us the source's. **It does, and
the cause is not an ordering rule at all.**

`Compiler.ObjExpr` collects closed-overs in the order the locals are **first
referenced** while the fn body is analysed, so the field order is a direct record
of the body's reference order. `core$emit_defrecord$ilookup__1` declares

```
reference:  base_fields, tagname
ours:       tagname, base_fields
```

and `core_deftype.clj:205-222` writes `base-fields` at line 210, inside the
second `valAt` syntax quote, and `tagname` at 215, inside
`(let [hinted-target (with-meta 'gtarget {:tag tagname})] …)` **nested in the
`getLookupThunk` quote**. We emit that `let` **hoisted out to wrap the whole
`conj`**:

```clojure
(ilookup [[i m]]
  [(conj i …)
   (let [hinted_target (with-meta 'gtarget {:tag tagname})]     ; ours -- hoisted
     (conj m `(valAt …) `(valAt … base-fields …) `(getLookupThunk …)))])
```

so `tagname` is referenced before `base_fields` and the two fields swap.

**So the five classes are one cause and it is the `hoisted`/`sunk` family**, which
has landed rules before -- `bindSunk`'s third arm at `458 -> 456`, firing at six
sites in five classes with two guards that are not optional. Sinking
`hinted_target` back into the `getLookupThunk` form would move
`ilookup__1`'s field order, its constant numbering, and
`core$emit_defrecord`'s two swapped instructions, which are the arguments to
`new …$ilookup__1`.

**And the 1822-to-11 bound does not apply.** That measurement priced a rule that
*reorders the emitted text's mentions* -- the `(= …)`/`(zero? …)` resugar, where
the only evidence of which form the source wrote was the pool order itself, so
the rule was circular and every byte-identical class was at risk. Here the
evidence is the **field order recorded in the reference class file**, which is
not downstream of any resugar choice, and the change is a sink of one `let`
rather than a reordering of anything.

`core$with_open`, `test/junit$message_el` and `reflect/AsmReflector$fn__6` want
the same check: read their field order against their source's first-reference
order before assuming they are constant order.

## The `hinted-target` hoist: named to the clause (2026-09-09)

Two prints, and the second is the one that matters.

**Who builds the wrapper.** A stack trace at `letHead` filtered to
`hinted_target` gives

```
letHead(CloiureBody.java:624) <- oneExprentAt(2303) <- oneExprent <- exprs
```

-- `oneExprentAt`'s assignment arm, the ordinary rendering of a local assignment
as a `let` around the rest of the block. **So it is not a hoist at all**: the
binding is a statement in the closure's exprent list and the default rendering
wraps the remainder. What the source has instead is a *sink*, and the sink did
not happen. `sunk` is called immediately above that line and returned null.

**Which clause refuses.** A print at `sunk`'s final guard, filtered the same way,
prints **nothing** -- so `sunk` returns null before reaching it, in the walk:

```java
if (UNSUNK.contains(at)) {
    if (!"let".equals(at) || start == 0) {
        return null;
    }
    break;
}
```

The target position is inside `(fn [fld] …)`, the closure `mapcat` is given, and
`fn` is in `UNSUNK`. **The walk returns null on hitting it instead of stopping at
the position just above it**, which is where the source's `let` sits:
`core_deftype.clj:215` is `~@(let [hinted-target …] (mapcat (fn [fld] …)
base-fields))` -- the `let` wraps the `mapcat`, outside the `fn`.

**So the candidate is one clause**: let `fn` break the walk the way `let` already
does, keeping the last position above the closure rather than refusing. It wants
a score first -- the `UNSUNK` refusal is what stops a `let` being sunk *into* a
closure body, where it would change what the closure captures, and the
distinction between "into the `fn`" and "just above the `mapcat` that takes it"
is what the score has to establish. **Not built**: the `LINES` tier's 45 classes
are the larger population and this has had two rounds.

**And the failure mode this round is worth naming.** The previous round asserted
a mechanism and a site in one sentence -- "the sink is refused by `quoted`" --
and only the mechanism survived. **A diagnosis and its location are two claims,
and the second needs its own evidence even when the first is solid.**

## What the `LINES` tier at 80 leaves open (2026-09-09)

`doc/tables/2026-09-09-lines-tier-44.md` is the per-class census. Three things
in it are open with a price on them and the rest is closed or unpriced.

**`cond->` over a nested `let` chain -- 1 class, 38 rows, 0 at risk.**
`condThread` wants one `let` whose binding vector holds the whole `G__N` chain
and is offered a chain of nested single-binding `let`s, which the flattening
pass only collapses afterwards. Either walk the chain in `condThread` or run it
after the merge. `main.clj:232` additionally opens its binding vector with a
destructuring map, so `plainGensym(binds.get(0))` refuses it before the chain is
reached. The library writes five `cond->` forms; four are in `main$ex_triage`
and the fifth already inverts, so nothing else can move.

**The repeated sibling key -- 2 classes, 52 rows.** Three identical
`(. gen (newLabel))` bindings at `genclass.clj:216-218` and two at `:188-189`;
`Fn.hits()`'s uniqueness test declines all five and every body row behind them
goes one line low. `hits()`'s third branch pairs spots to lines when `seconds`
has an entry for the key, and it does not reach a key repeated as siblings in
one binding vector. **Read why before building**: the two `cond` refusals of
group 4 are the same channel from the other side -- a key recorded at two lines
and `lineOf` returning a different one for the outer form than for the inner --
so one reading may cover 80 rows in four classes.

**`genclass__init`'s map order -- 1 class, 16 rows.** The `prim->class` literal
comes out in a hash order rather than the source's, so its eight interior cuts
arrive out of order and the forward-only cursor keeps the first. The order is in
the class file, in the arguments the load-time construction takes. Not a
placement question, and nothing in the placement machinery can reach it.

## The duplicate-key channel, after one print (2026-09-09)

The census read groups 1 and 4 as one channel and priced `cond->` at 1 gain and
0 risk. Both readings are now measured and both need correcting; what is left
open is narrower and better aimed.

**`cond->` is built, gated and reverted -- `doc/DEAD-ENDS.md`.** It does not
want a chain walk; it wants `hits()` to survive a key that occurs more times
than it has recorded lines. Re-open it the moment that guard moves; the twenty
lines are in the dead-end note.

**Group 1 wants `core$generate_class`'s duplicated binding vector, not the
placement machinery.** We emit the constructor `let`'s four labels a second time
in the `(if factory …)` arm, where the source binds none, so the key
`(.newLabel ^cloiure.asm.commons.GeneratorAdapter gen)` has 15 occurrences
against 11 recorded lines and `hits()` refuses it whole. That duplication is
inside the front's largest write-off, and **52 rows in two classes that are not
write-offs are behind it**, which is the first reason found to reopen
`generate_class` for something other than its own mass. Find what duplicates the
arm before touching `hits()`.

**And the guard itself is now characterised with two instances.** `skip =
spots.size() - all.size()` is accepted only when it is 0, or when the surplus is
a *leading duplicate run* that `repeated()` can match. Live instances:
`spots=15 all=11` (genclass, surplus scattered) and `spots=5 all=2`
(`ex_triage` after the `cond->` inverse, lines missing rather than spots
surplus). Neither is a leading run. **A monotone alignment is the obvious
generalisation and it is not safe as written**: pairing genclass's eleven lines
to the first eleven spots puts 463 and 464 inside the factory block, and pairing
from the right puts 323-326 there. Any rule here has to be scored against the
byte-identical classes the key appears in, the way the sink gates were.

## The `let` extent that duplicates `doseq`'s body (2026-09-09)

**Established, not fixed.** `genclass.clj:313`'s `doseq` is emitted with both
arms of its expansion because the two body copies are not `alike`, and the only
difference in 6596 characters is that the walking copy's `dotimes` `let`
swallows the statements after the loop while the chunked copy's does not, at
three sites. `cloiure/core$generate_class`'s `LocalVariableTable` gives the two
copies identical scopes at a constant 1510-byte offset -- `n__2__auto__` is
start/length 2517/64 against 4027/64, 2708/92 against 4218/92, 3147/64 against
4657/64 -- so the chunked copy is the one following the evidence and the walking
copy extends past its recorded range.

**What it is worth.** 52 rows in `emit_forwarding_method__1` and
`emit_get_var__1`, which are not write-offs, plus whatever `generate_class`
itself gains. The mechanism is `hits()` refusing the key
`(.newLabel ^cloiure.asm.commons.GeneratorAdapter gen)` because it has 15
occurrences against 11 recorded lines, and all of `generate-class`'s nested fns
render into one text.

**What to establish before building.** Why the walking copy's `let` extends past
a range the chunked copy's respects, when the two ranges are identical -- the
statement that follows the loop begins exactly at the range end in both, so a
`<=` against a `<` on `StartEndPair.end` is the first thing to look at, and
`end` being the last byte for some statement kinds and one past it for others is
the documented hazard here. Put the print at whatever decides the extent and let
it name the difference; do not guess the offset, which has cost three builds
twice on this front.

**And score it against the classes that already match.** A `let`-extent change
is a scope change, and the standing bound is that a byte-identical class is a
loss by construction the moment such a rule fires in it. The population is every
`let` whose body is a statement sequence, so the gate has to be the asymmetry
itself -- two copies of one body under one `loop` -- rather than the extent rule
in general.

## The doubled pc wants a fifth pin, not a cut condition (2026-09-09, base 73)

Nine classes close if the doubled-pc rows are reproduced -- `format_logical_block`
4 wrong pcs, `reducers$cat`, `compile_format$fn__1` and `pretty_character` 2 each,
`array_map`, `with_open`, `inc_s`, `rtrim`, `translate_param` 1 each. The dump
that priced the population says how: **388 of the 432 doubled pcs we already
reproduce are supplied by one of four pins** -- arity 289, fn body 59, spec method
35, `#()` host 5 -- each taking its line from the class file's own row rather than
competing at a position, and **the 33 wrong ones have no pin**, 27 being a
`cond`/`if` clause test inside a method body.

The candidate is `CloiureSugar.cond` pinning each clause at its own line, the
analogue of the arity pin. What has to be measured before it is written: of the
**54 `(cond` occurrences in the emitted tree whose first clause shares the head's
line** (88 in all), how many are in byte-identical classes. Every refusal of this
stretch -- the `set!` reading at 1 for 44, the wide `autoNamed` at 1 for 4, the
doubled-pc cut at 33 against 447 -- died on that ratio.
`doc/tables/2026-09-09-doubled-pc-break.md`.

**Closed the same day at `73 -> 68`.** The count is 55 rather than 54 with the
token matched properly, and it splits **34 byte-identical against 21
differing**. The second join settled it: **31 of the 34 carry no second row at
that line at all**, so the pin is inert exactly where it would be dangerous,
while **12 of the 21 carry a doubled pc we get wrong**. And the line the pin
needs is the **level's own `if` row**, not the clause's placement, which does not
exist -- `tl=-1` on every first clause of every target. **5 gained, 0 lost.**
What is left of the doubled-pc population is the three non-clause shapes: an
arity row (`core$array_map`), a `const__N` order (`core$with_open`) and the
**outer** row of the pair (`pprint$format_logical_block`, `repl$find_doc`).
