;; CR8's mixed program as one core program (doc/core/SPEC.md §20.12, queue 798): its Scheme side, si's core forms
;; (doc/scheme/SPEC.md §5: no macro, every primitive written (primitive NAME)), dumped by si's dumper (boundrun dump-side) into
;; cross.dump and lowered by CR7 (arbace.kernel.scheme) into the managed unit of cross.core. The C side's functions are the
;; primitives of their names (the boundary's imports), drop_acc frees an own handle of acc; C calls scm_apply1 and scm_report,
;; the procedures of those names here (the boundary's exports).

;; the imports
(define c_acc_new (primitive c_acc_new))
(define c_acc_add (primitive c_acc_add))
(define c_acc_report (primitive c_acc_report))
(define c_acc_total (primitive c_acc_total))
(define c_map_sum (primitive c_map_sum))
(define c_jump_local (primitive c_jump_local))
(define c_try (primitive c_try))
(define c_bail (primitive c_bail))
(define drop_acc (primitive drop_acc))

(define show (lambda (x) ((primitive display) x) ((primitive newline))))

;; thunk's value, or "caught: MESSAGE" of the condition it raised (a boundary's trap reaches Scheme as a condition)
(define caught
  (lambda (thunk)
    ((primitive call/cc)
     (lambda (k)
       ((primitive with-exception-handler)
        (lambda (e)
          (k ((primitive string-append) "caught: "
              (if ((primitive message-condition?) e) ((primitive condition-message) e) "a raise without a message"))))
        thunk)))))

;; the exports
(define scm_apply1 (lambda (p x) (p x)))
(define kept #f)
(define last 0)
(define scm_report (lambda (a) (set! kept a) (set! last (c_acc_total a)) ((primitive *) last 2)))

;; handles both ways: C's acc held by Scheme (own), lent back to C (borrow); lent by C to Scheme (borrow), which calls C back
;; with it; a Scheme procedure lent to C (borrow)
(define acc (c_acc_new 100))
(show (c_acc_add acc 5))
(show (c_acc_add acc 7))
(show (c_acc_report acc))
(show last)
(show (c_map_sum (lambda (x) ((primitive *) x x)) 4))

;; C's setjmp and longjmp within one call: no frame of Scheme's between them, nothing crosses
(show (c_jump_local 5))

;; a borrow C lent, kept past its call
(show (caught (lambda () (c_acc_add kept 1))))

;; a raise inside a callback, handled inside it: nothing crosses
(show (c_map_sum (lambda (x)
                   ((primitive call/cc)
                    (lambda (k)
                      ((primitive with-exception-handler)
                       (lambda (e) (k ((primitive *) x 10)))
                       (lambda () ((primitive raise) 'inner))))))
                 3))

;; a raise inside a callback, handled outside C: its escape through C's frames refused
(show (caught (lambda () (c_map_sum (lambda (x) (if ((primitive =) x 2) ((primitive raise) 'boom) x)) 3))))

;; a continuation's escape through C's frames refused
(show (caught (lambda () ((primitive call/cc) (lambda (out) (c_map_sum (lambda (x) (out 'escaped)) 3))))))

;; C's longjmp through Scheme's frames refused, its trap caught inside the callback, which then returns
(show (c_try (lambda (x) (show (caught (lambda () (c_bail x)))) ((primitive +) x 1)) 41))

;; a refused escape leaves the Scheme extents between its point and the export: their after thunks run, innermost first, as
;; control reaches the export, before the refusal is raised at the import; none beyond the export runs then (the outer extent
;; is left only when this program leaves it, after the refusal was caught inside it)
(show ((primitive call/cc)
       (lambda (out)
         ((primitive dynamic-wind)
          (lambda () (show "outer in"))
          (lambda ()
            (show (caught (lambda ()
                            (c_map_sum (lambda (x)
                                         ((primitive dynamic-wind)
                                          (lambda () (show "inner in"))
                                          (lambda () (out 'escaped))
                                          (lambda () (show "inner out"))))
                                       3))))
            'stayed)
          (lambda () (show "outer out"))))))

;; an own handle lent to a call in flight (C's c_acc_report holds acc, lent; Scheme holds the borrow C lent back): its drop
;; refused while the call runs, and the borrow then reads the live acc; a drop inside a callback of an acc no call holds:
;; refused by the drop's locks (it enters C as a top-level import does, the C thread already held)
(define acc2 (c_acc_new 7))
(set! scm_report (lambda (a)
                   (show (caught (lambda () (drop_acc acc))))
                   (show (caught (lambda () (drop_acc acc2))))
                   (c_acc_total a)))
(show (c_acc_report acc))
(drop_acc acc2)

;; the own handle dropped (C's c_acc_free run once), then used and dropped again
(drop_acc acc)
(show (caught (lambda () (c_acc_add acc 1))))
(show (caught (lambda () (drop_acc acc))))

;; a continuation captured under C's frames, re-entered after they returned: refused where it would re-enter them, in the
;; dynamic environment it would re-enter (R6RS 11.15: a before thunk's), where no handler of this program's is: the program
;; ends with the refusal on the standard error (status 255)
(define again #f)
(show (c_map_sum (lambda (x) ((primitive call/cc) (lambda (k) (if ((primitive =) x 2) (set! again k)) x))) 3))
(if again ((lambda (k) (set! again #f) (k 100)) again))
(show "not reached")
