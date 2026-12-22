# Journal

An append-only log of important decisions and actions, oldest first. Never edit past entries; add
a new entry to correct or supersede one. The goal is that the progress could be recreated from this
log.

This journal starts over at the tag `arbace-reaps-18-crops-v1` (2026-12-22; the user, 2026-12-20: "after the tag the journal should
be reset"). Its journal from the cut (2026-12-14) to the tag is doc/JOURNAL.md at that tag
(https://github.com/arbace/arbace/blob/arbace-reaps-18-crops-v1/doc/JOURNAL.md): the cut, the trim and GG1-GG5. Everything before
the cut is arbace-2026's (https://github.com/arbace/arbace-2026): its journal at the tag `arbace-2026-final` (2026-12-08 to the
cut), then the journals at its milestone tags `arbace-reaps-15-crops-v1` (2026-11-07 to 12-08), `arbace-reaps-4-crops-v1`,
`arbace-reaps-3-crops-v2`, `arbace-reaps-3-crops-v1`, `arbace-interprets-go1.27.1-v1` and `arbace-inside-itself-v1`, and on the
frozen branches `arbace-for-golang` and `arbace-for-java-26` (doc/AGENDA.md, "History").

## 2026-12-22 05:20 UTC: the journal starts over after the tag arbace-reaps-18-crops-v1

The tag `arbace-reaps-18-crops-v1` (annotated, the tag object 105d69a2e) names main's 94f191a57, the commit that holds the last
clean run's record (`test/gate/clean-arbace-reaps-18-crops-v1.edn`, as the run wrote it: `:failed`, its four failures and the three
its proofs found fixed forward, each step proven alone after the run) and the milestone's journal made complete, its last entry the
known wrong results and losses at the tag. Created locally at 04:14 UTC by the user's night instruction ("all i want is to have the
tag in the morning"); main (039f5cc05..94f191a57) and the tag pushed to GitHub's origin at 05:19 UTC on the user's word ("push main
and the tag arbace-reaps-18-crops-v1 to GitHub, please"), the tag alone by name (arbace-2026's tags stay off this repository).
What it holds (the tag's message): REAP for eighteen crops, 72 of 72 cells checked with 0 problems; crops-score with every crop at
100 maturity and independence, completeness 100 for sixteen, C++ 99.9 and JVM .class 99.6.

This commit, the first after the tag and before any merge (.tmp/gg3/journal-reset-plan.md, step 3): the journal starts over, the
tag's journal (975 lines, 2026-12-14 to 2026-12-22) kept at the tag; the places that pointed at the cut's entry here point at the tag
(CLAUDE.md's "Where the history is", README.md's documents list, doc/ARBACE-2026.md's head, doc/AGENDA.md's head, its "Next" and its
"History"). No gate step declares doc/JOURNAL.md (checked against GT7's plan inputs). The alternative, appending to the cut's journal,
was not taken: the user's rule is a journal per milestone (CLAUDE.md, "Records"). Owed at the first core merge (step 4): the core
branches carry nine entries of their own (core-1215 on, 322 lines) on top of the old journal; that merge's conflict in doc/JOURNAL.md
is resolved once, this journal with those nine entries appended, so the later core merges have them in their base.
