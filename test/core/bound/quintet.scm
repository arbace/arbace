;; CR8 between managed worlds (doc/core/SPEC.md §36.25): the Scheme side of the program quintet, si's core forms (no macro, every
;; primitive written (primitive NAME)), dumped by si's dumper into quintet.dump and lowered by CR7 into quintet.core. It is the
;; program: OCaml's unit (quintet.ml), JavaScript's script (quintet.js), Python's module (quintet.py) and Haskell's
;; (quintet-hs/Quintet.hs) are started before it, which define functions only; it calls hs_main, the rows, re-enters a
;; continuation captured under Haskell's frames, and calls hs_finish, which ends the program. The hs_ and ml_ primitives are its
;; imports; the scm_ procedures are the others' imports from it.

(define show (lambda (x) ((primitive display) x) ((primitive newline))))

;; thunk's value, or what it raised (another world's error, by its world and text, or an object of Scheme's): #f
(define catch
  (lambda (thunk)
    ((primitive call/cc)
     (lambda (k)
       ((primitive with-exception-handler)
        (lambda (e) (k ((primitive list) e)))
        thunk)))))

;; the others' imports
(define scm_show (lambda (s) (show s)))
(define scm_upcase (lambda (s) ((primitive string-upcase) s)))
(define scm_add (lambda (x y) ((primitive +) x y)))
(define scm_narrow (lambda (x) ((primitive hs_narrow) x)))
(define scm_apply (lambda (f x) (f x)))
(define scm_relay (lambda (f x) ((primitive ml_apply) f x)))
(define scm_fail (lambda (s) ((primitive error) 'scm_fail s)))
;; the bytes y and a 1
(define more
  (lambda (y)
    ((lambda (n)
       ((lambda (z) ((primitive bytevector-copy!) y 0 z 0 n) z) ((primitive make-bytevector) ((primitive +) n 1) 1)))
     ((primitive bytevector-length) y))))
;; a value of every type that crosses, given to Haskell's hs_turn and turned again: the number less one, the boolean its opposite,
;; the double twice, the text and the bytes with one more at the end, the list without its first, the function applied twice
(define scm_via
  (lambda (v)
    ((lambda (w)
       ((lambda (a b l f)
          ((primitive vector)
            ((primitive vector) ((primitive -) ((primitive vector-ref) a 0) 1) ((primitive not) ((primitive vector-ref) a 1))
                                ((primitive *) ((primitive vector-ref) a 2) 2.0))
            ((primitive vector) ((primitive string-append) ((primitive vector-ref) b 0) "s")
                                (more ((primitive vector-ref) b 1)))
            ((primitive cdr) l)
            (lambda (x) (f (f x)))))
        ((primitive vector-ref) w 0) ((primitive vector-ref) w 1) ((primitive vector-ref) w 2) ((primitive vector-ref) w 3)))
     ((primitive hs_turn) v))))
;; a resource of Scheme's, a pair, and Haskell's counter used by Scheme
(define scm_new (lambda (n) ((primitive list) n)))
(define scm_plus (lambda (t n) ((primitive set-car!) t ((primitive +) ((primitive car) t) n)) ((primitive car) t)))
(define scm_count
  (lambda ()
    ((lambda (c)
       ((primitive hs_plus) c 2)
       ((lambda (r) ((primitive drop_counter) c) r) ((primitive hs_plus) c 3)))
     ((primitive hs_new) 10))))
(define scm_lent (lambda (c) ((primitive hs_plus) c 5)))
(define scm_lent_gc (lambda (c) ((primitive hs_collect)) ((primitive hs_plus) c 5)))
;; a pair of Scheme's lent to Haskell, whose callback keeps it, adds 1 and throws: the error caught here, the pair's count back
(define scm_lend
  (lambda ()
    ((lambda (t)
       (catch (lambda () ((primitive hs_hold_tally) t)))
       ((primitive car) t))
     ((primitive list) 0))))
;; an object of Scheme's raised through Haskell, which catches and throws it again: home it is itself (eq?)
(define scm_home
  (lambda ()
    ((lambda (x)
       (if ((primitive eq?) ((primitive car) (catch (lambda () ((primitive hs_rethrow) (lambda (y) ((primitive raise) x)))))) x) 1 0))
     ((primitive list) 'mine))))
;; what a call into Haskell raised, by its text; "none"
(define scm_said
  (lambda (f x)
    ((lambda (r)
       (if ((primitive pair?) r) ((primitive condition-message) ((primitive car) r)) "none"))
     (catch (lambda () (f x) #f)))))
;; a continuation of Scheme's taken outside a call into Haskell and invoked inside a callback it makes: an escape
(define scm_escape
  (lambda ()
    ((primitive call/cc) (lambda (out) ((primitive hs_apply) (lambda (x) (out 0)) 1)))))
;; a chain across the two worlds: no tail call
(define scm_down (lambda (n) (if ((primitive =) n 0) 0 ((primitive +) ((primitive hs_down) ((primitive -) n 1)) 1))))
;; a function kept in a global of Scheme's, and called later
(define kept #f)
(define scm_keep (lambda (f) (set! kept f)))
(define scm_call_kept (lambda (x) (kept x)))

;; the types of doc/core/SPEC.md §36.28, each through a function of Haskell's: a record an association list
(define scm_mix
  (lambda (v)
    ((lambda (w) ((primitive cons) ((primitive cons) 'n ((primitive +) ((primitive cdr) ((primitive assq) 'n w)) 1)) ((primitive cdr) w)))
     ((primitive hs_mix) v))))
(define scm_div2
  (lambda (a b)
    ((primitive call-with-values) (lambda () ((primitive hs_divmod) a b))
                                  (lambda (q r) ((primitive values) ((primitive +) ((primitive *) 10 q) r) "s")))))
(define scm_u64 (lambda (n) ((primitive +) ((primitive hs_u64) n) 1)))
(define scm_f32 (lambda (x) x))
;; f of each of l, in order
(define each
  (lambda (f l)
    (if ((primitive null?) l) '() ((lambda (y) ((primitive cons) y (each f ((primitive cdr) l)))) (f ((primitive car) l))))))
(define drop (lambda (c) ((primitive drop_counter) c)))
;; Haskell's counters had in a list, lent back and dropped
(define scm_counters
  (lambda (n)
    ((lambda (r)
       (if ((primitive pair?) r) ((primitive cons) 'err ((primitive condition-message) ((primitive car) r))) ((primitive cons) 'ok r)))
     (catch (lambda ()
       ((lambda (cs)
          ((lambda (s) (each drop cs) s) ((primitive hs_counters_sum) cs)))
        (each (lambda (p) ((primitive vector-ref) p 0)) ((primitive hs_counters) n))))))))
;; the same in a record: an option, a list of none or one; a result, a pair
(define scm_safe
  (lambda (n)
    ((lambda (v)
       ((lambda (s o)
          (each drop ((primitive cdr) ((primitive assq) 'first v)))
          (if ((primitive eq?) ((primitive car) o) 'ok) (drop ((primitive cdr) o)) #f)
          s)
        ((primitive hs_safe_sum) v) ((primitive cdr) ((primitive assq) 'other v))))
     ((primitive hs_safe) n))))

;; what thunk raised, by its text; its value written when it raised nothing
(define said
  (lambda (thunk)
    ((lambda (r)
       (if ((primitive pair?) r)
           (if ((primitive condition?) ((primitive car) r)) ((primitive condition-message) ((primitive car) r)) r)
           r))
     (catch thunk))))

;; the rows: Haskell's
((primitive hs_main))

;; laziness across the edge, through Haskell's compiled side too (doc/core/SPEC.md §36.34). A thunk of Scheme's (a procedure that
;; keeps the value it made: its body run at most once) forced under Haskell's frames, by the calls out of hs_map's mapM: its body
;; once, its value shared by the three calls
(define lazily
  (lambda (make)
    ((lambda (cell)
       (lambda ()
         (if ((primitive car) cell)
             ((primitive cdr) cell)
             ((lambda (v) ((primitive set-car!) cell #t) ((primitive set-cdr!) cell v) v) (make)))))
     ((primitive cons) #f #f))))
(define five (lazily (lambda () (show "a thunk of Scheme's forced under Haskell's frames") 5)))
(show ((primitive list->vector) ((primitive hs_map) (lambda (x) ((primitive +) x (five))) '(1 2 3))))
;; one whose body raises: Scheme's error passes Haskell's frames and comes home as itself; forced again, it runs again (no value
;; was kept)
(define boom (lazily (lambda () (show "the raising thunk entered") ((primitive error) 'boom "a thunk of Scheme's raised under Haskell's frames"))))
(show (said (lambda () ((primitive hs_map) (lambda (x) (boom)) '(1 2)))))
(show (said (lambda () ((primitive hs_map) (lambda (x) (boom)) '(3)))))
;; thunks of Haskell's, forced by its own thread as the value leaves and before it crosses (CR8-H3): hs_lazy's list, its third
;; element an error, is the call's error, and no half list reaches Scheme
(show (said (lambda () ((primitive hs_lazy) 4))))
;; the threads at a call out: hs_map's thread is out in Scheme while each callback calls into Haskell twice, each call a thread of
;; its own run to its end (a collection and a yield, then hs_u64); hs_map's thread goes on only when the callback has returned
(show ((primitive list->vector) ((primitive hs_map) (lambda (x) ((primitive hs_collect)) ((primitive hs_u64) ((primitive *) x 10))) '(1 2))))
;; what only Haskell's own code reaches, called from here (the faults no-blackhole, catch-twice, no-depth of its compiled side): a
;; thunk that needs itself; one whose evaluation is out here while the callback needs it; a handler, seen once, with a frame under
;; it, and none; two functions that call each other past the depth compiled code nests, and without an end in a thread killed
(show (said (lambda () ((primitive hs_itself) 0))))
(show (said (lambda () ((primitive hs_itself) 1))))
(show ((primitive hs_handled) -1))
(show ((primitive hs_handled) 1))
(show ((primitive hs_climb) 1000))
(show ((primitive hs_climb) -1))

;; a continuation captured under Haskell's frames (in a callback of hs_map's), re-entered after hs_map returned: refused where it
;; would re-enter, whose handler is catch's, so the row is shown again
(define again #f)
(show (said (lambda () ((primitive list->vector) ((primitive hs_map) (lambda (x) ((primitive call/cc) (lambda (k) (if ((primitive =) x 2) (set! again k)) x))) '(1 2 3))))))
(if again ((lambda (k) (set! again #f) (k '100)) again))

;; the end: Haskell's exitWith, which no handler here stops
(show (catch (lambda () ((primitive hs_finish) 3))))
(show "not reached")
