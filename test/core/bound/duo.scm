;; CR8 between managed worlds (doc/core/SPEC.md §36): the Scheme side of the program duo, si's core forms (doc/scheme/SPEC.md §5:
;; no macro, every primitive written (primitive NAME)), dumped by si's dumper into duo.dump and lowered by CR7 into duo.core. It is
;; the program: OCaml's unit (duo.ml) is initialized before it. The ml_ primitives are its imports from OCaml; scm_show, scm_even
;; and scm_tally_add are OCaml's imports from it.

(define show (lambda (x) ((primitive display) x) ((primitive newline))))

;; OCaml's imports
(define scm_show (lambda (s) (show s)))
(define scm_even (lambda (n) (if ((primitive =) n 0) #t ((primitive ml_odd) ((primitive -) n 1)))))
(define scm_tally_add (lambda (t n) ((primitive set-car!) t ((primitive +) ((primitive car) t) n)) ((primitive car) t)))

;; thunk's value, or what it raised: another world's error by its world and its text, an object of Scheme's by itself
(define caught
  (lambda (thunk)
    ((primitive call/cc)
     (lambda (k)
       ((primitive with-exception-handler)
        (lambda (e)
          (k (if ((primitive foreign-condition?) e)
                 ((primitive string-append) "caught " ((primitive foreign-condition-world) e) "'s: " ((primitive condition-message) e))
                 ((primitive list) "raised" e))))
        thunk)))))

(define square (lambda (x) ((primitive *) x x)))

;; strings, bytes, lists, tuples: copies, each side's encoding
(show ((primitive ml_join) ", " '("a" "λ" "")))
(show ((primitive ml_scale) 3 '(#("x" 1) #("é" -2))))
(show ((primitive ml_twice_bytes) '#vu8(1 255)))
(show (caught (lambda () ((primitive ml_raw) 1))))
(show (caught (lambda () ((primitive ml_raw) 0))))
(show (caught (lambda () ((primitive ml_map) square '(1 . 2)))))
(show (caught (lambda () ((primitive ml_kept) 4611686018427387904))))
(show (caught (lambda () ((primitive ml_kept) 18446744073709551616))))
;; a cyclic list each way: the trap at the lift, its text with datum labels; a long value's text cut (the review's F1)
(show (caught (lambda () ((primitive ml_cycle) 1))))
(define cy ((primitive list) 1 2))
((primitive set-cdr!) ((primitive cdr) cy) cy)
(show (caught (lambda () ((primitive ml_map) square cy))))
(show (caught (lambda () ((primitive ml_kept) ((primitive make-string) 200 #\a)))))

;; closures both ways, by reference: Scheme's called by OCaml, OCaml's by Scheme, each at home itself again
(show ((primitive ml_map) square '(1 2 3)))
(define add5 ((primitive ml_adder) 5))
(show (add5 10))
(show ((primitive ml_map) add5 '(1 2)))
(show ((primitive eq?) square ((primitive ml_same) square)))
(show (((primitive ml_const) 3)))
((primitive ml_keep) square)
(show ((primitive ml_kept) 9))
(show (caught (lambda () ((primitive ml_map) ((primitive ml_const) 3) '(1)))))

;; errors: OCaml's in Scheme
(show (caught (lambda () ((primitive ml_div) 1 0))))
(show (caught (lambda () ((primitive ml_break) "x"))))
;; Scheme's in OCaml; OCaml's through Scheme, home again; the boundary's own
(show ((primitive ml_guard) (lambda (x) ((primitive raise) 'boom)) 1))
(show ((primitive ml_guard) (lambda (x) ((primitive error) 'f "bad" x)) 5))
(show ((primitive ml_guard) (lambda (x) ((primitive ml_break) "inner")) 1))
(show ((primitive ml_guard) (lambda (x) "no") 1))
;; and a value through it: the match's value case, reached by a static exit out of OCaml's try (cr8-mc's review F3)
(show ((primitive ml_guard) (lambda (x) ((primitive *) x x)) 7))
;; Scheme's through OCaml, home again: the extents between left innermost first
(show (caught (lambda ()
                ((primitive ml_finally)
                 (lambda (x)
                   ((primitive dynamic-wind)
                    (lambda () (show "in"))
                    (lambda () ((primitive raise) 'boom))
                    (lambda () (show "out"))))
                 1))))
(show ((primitive ml_finally) square 6))

;; a resource of OCaml's, owned; one of Scheme's, lent
(define c ((primitive ml_counter) 10))
(show ((primitive ml_count) c 5))
((primitive drop_counter) c)
(show (caught (lambda () ((primitive ml_count) c 1))))
(show (caught (lambda () ((primitive drop_counter) c))))
(define t ((primitive list) 0))
(show ((primitive ml_tally) t))
(show t)
(show ((primitive ml_tally_again)))
(show t)

;; continuations: within a call, out of it, and (at the end) back into it
(show ((primitive ml_map) (lambda (x) ((primitive call/cc) (lambda (k) (k ((primitive *) x 2))))) '(1 2)))
(show (caught (lambda () ((primitive call/cc) (lambda (out) ((primitive ml_map) (lambda (x) (out 'escaped)) '(1 2)))))))

;; effects: unhandled, handled within the call, a handler outside Scheme's frames, one that has nothing to do
(show (caught (lambda () ((primitive ml_ask) 1))))
(show ((primitive ml_ask_handled) 1))
(show ((primitive ml_ask_through) (lambda (x) ((primitive ml_ask) x)) 1))
(show ((primitive ml_answering) 40 (lambda (x) ((primitive +) x 1)) 1))

;; a loop across the two worlds: no tail call
(show ((primitive ml_odd) 7))
(show (caught (lambda () ((primitive ml_odd) 100000))))

;; C the third world: OCaml's closure folded by C, Scheme's through OCaml, and an error under C's frames
(show ((primitive ml_fold) add5 3))
(show ((primitive ml_fold) square 4))
(show ((primitive ml_fold_guarded) (lambda (x) (if ((primitive =) x 2) ((primitive raise) 'boom) x)) 3))

;; for the collector's controls (tools/boundrun): a cycle of closures across the worlds, and one through an own handle
(define make_cycle
  (lambda ()
    ((lambda (other)
       ((lambda (mine) (set! other ((primitive ml_wrap) mine)) mine)
        (lambda (x) (if ((primitive =) x 0) 0 (other ((primitive -) x 1))))))
     #f)))
(show ((make_cycle) 5))
(define make_held
  (lambda ()
    ((lambda (other)
       ((lambda (mine) (set! other ((primitive ml_hold) mine)) mine)
        (lambda (x) (if ((primitive =) x 0) other ((primitive ml_held) other ((primitive -) x 1))))))
     #f)))
(define drop_held (lambda (p) ((primitive drop_holder) (p 0))))

;; a continuation captured under OCaml's frames, re-entered after they returned: the program ends with the refusal (status 255)
(define again #f)
(show ((primitive ml_map) (lambda (x) ((primitive call/cc) (lambda (k) (if ((primitive =) x 2) (set! again k)) x))) '(1 2 3)))
(if again ((lambda (k) (set! again #f) (k '100)) again))
(show "not reached")
