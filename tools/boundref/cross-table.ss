;; Every line of test/core/bound/cross.expect against the independent reference (tools/boundref/run; doc/core/SPEC.md §20.12,
;; CR8-M7 (c)), written by hand from cross.c, cross.scm and the causes cross.expect gives. FORM is the program's top-level form,
;; counted from 1, K the line of that form's output on Chez.
;;   (compared N FORM K)   the Nth (out ...) line of the expectation and Chez's line must be equal
;;   (none N "why")        Chez has no counterpart: the line depends on a refusal of the boundary's
;;   (skip NAME "why")     the form calling the import NAME is not evaluated on Chez
;;   (status compared "why"), (err none "why"), (refused none "why")
(skip c_try "c_bail's longjmp to c_try's setjmp would pass the Scheme callback's frames between them: undefined on Chez (doc/core/SPEC.md, CR8-M7 (b)), not run")

(compared 1 17 1)
(compared 2 18 1)
(compared 3 19 1)
(compared 4 20 1)
(compared 5 21 1)
(compared 6 22 1)
(none 7 "the borrow used after its call: nothing on Chez ends a borrow, C's live struct is read and written (the line is its new total)")
(compared 8 24 1)
(none 9 "a raise escaping through C's frames: Chez performs the escape, so the handler runs with 'boom itself, no message condition")
(none 10 "a continuation's escape through C's frames: Chez performs it")
(none 11 "not run (skip c_try): the refusal of c_bail's longjmp")
(none 12 "not run (skip c_try): c_try's value follows the refused longjmp")
(compared 13 28 1)
(compared 14 28 2)
(none 15 "Chez prints it too, but by the escape itself passing the extent, not by the leaving of a refused exit (review 798 M1)")
(none 16 "the refusal: Chez performs the escape, out of the outer extent")
(none 17 "Chez prints it too, but as the escape leaves the outer extent; the line says the program left it after the refusal")
(none 18 "the outer extent's value after a refused escape: on Chez the escape reaches out's continuation")
(none 19 "the drop of an own handle lent to a call: Chez has no lend count, C's c_acc_free runs (show of its unspecified value)")
(none 20 "the drop's locks are the boundary's: C's c_acc_free runs")
(none 21 "C reads the acc c_acc_free wrote (total -1), its count one higher for line 7's addition: the value follows the two refusals")
(none 22 "use after the drop: Chez holds a bare address, C reads the freed struct in its arena")
(none 23 "a second drop: C's free is a no-op")
(compared 24 37 1)
(err none "Chez refuses this re-entry itself, when the re-entered callable returns into C (\"attempt to return to stale foreign context\"), in its own words")
(status compared "Chez's own refusal of the re-entry ends the program before \"not reached\", with the same status 255")
(refused none "the boundary's kinds of refused exits: of the five, Chez has a counterpart of the last alone (reentry, err and status above)")
