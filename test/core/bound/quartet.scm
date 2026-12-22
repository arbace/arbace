;; CR8 between managed worlds (doc/core/SPEC.md §36.16): the Scheme side of the program quartet, si's core forms (no macro, every
;; primitive written (primitive NAME)), dumped by si's dumper into quartet.dump and lowered by CR7 into quartet.core. It is the
;; program: OCaml's unit (quartet.ml), JavaScript's script (quartet.js) and Python's module (quartet.py) are run before it, which
;; define functions only; it calls py_main, the rows, re-enters a continuation captured under Python's frames, and calls py_finish,
;; which ends the program. The ml_ and py_ primitives are its imports; the scm_ procedures are the others' imports from it.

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
(define scm_scale
  (lambda (k l)
    (if ((primitive null?) l)
        '()
        ((primitive cons)
         ((lambda (v) ((primitive vector) ((primitive string-append) ((primitive vector-ref) v 0) "'")
                                          ((primitive *) k ((primitive vector-ref) v 1))))
          ((primitive car) l))
         (scm_scale k ((primitive cdr) l))))))
(define scm_add (lambda (x y) ((primitive +) x y)))
(define scm_apply (lambda (f x) (f x)))
(define scm_same_list (lambda (l) l))
(define scm_call_py (lambda (x) ((primitive +) ((primitive py_square) x) 1)))
(define scm_wrap (lambda (f) (lambda (x) (f x))))
(define scm_relay (lambda (f x) ((primitive ml_apply) f x)))
(define scm_fail (lambda (s) ((primitive error) 'scm_fail s)))
(define scm_tally_add (lambda (t n) ((primitive set-car!) t ((primitive +) ((primitive car) t) n)) ((primitive car) t)))
;; a pair of Scheme's lent to Python, whose callback keeps it, adds 1 and raises: the error caught here, the pair's count back
(define scm_lend
  (lambda ()
    ((lambda (t)
       (catch (lambda () ((primitive py_hold_tally) t)))
       ((primitive car) t))
     ((primitive list) 0))))
;; an object of Scheme's raised through Python, which catches and raises it again: home it is itself (eq?)
(define scm_home
  (lambda ()
    ((lambda (x)
       (if ((primitive eq?) ((primitive car) (catch (lambda () ((primitive py_rethrow) (lambda (y) ((primitive raise) x)))))) x) 1 0))
     ((primitive list) 'mine))))
;; a continuation of Scheme's taken outside a call into Python and invoked inside a callback it makes: an escape
(define scm_escape
  (lambda ()
    ((primitive call/cc) (lambda (out) ((primitive py_apply) (lambda (x) (out 0)) 1)))))
;; a chain across the two worlds: no tail call
(define scm_down (lambda (n) (if ((primitive =) n 0) 0 ((primitive +) ((primitive py_down) ((primitive -) n 1)) 1))))

;; the interface types of cr8-types (§36.19) for Python's column (§36.20, CR8-T12 to CR8-T18): trio's probes, and Scheme's calls of
;; Python's, their values a vector back to Python
(define field (lambda (r n) ((primitive cdr) ((primitive assq) n r))))
(define scm_u64_succ (lambda (n) ((primitive +) n 1)))
(define scm_f32_neg (lambda (x) ((primitive -) x)))
(define scm_char_up (lambda (c) ((primitive char-upcase) c)))
(define scm_opt_succ (lambda (o) (if ((primitive null?) o) '() ((primitive list) ((primitive +) ((primitive car) o) 1)))))
(define scm_res_flip
  (lambda (r) ((primitive cons) (if ((primitive eq?) ((primitive car) r) 'ok) 'err 'ok) ((primitive cdr) r))))
(define scm_color_next (lambda (c) (if ((primitive eq?) c 'red) 'green (if ((primitive eq?) c 'green) 'blue 'red))))
(define scm_point_move
  (lambda (p) ((primitive list) ((primitive cons) 'x ((primitive +) (field p 'x) 1))
                                ((primitive cons) 'label ((primitive string-append) (field p 'label) "'")))))
(define scm_divmod (lambda (a b) ((primitive values) ((primitive quotient) a b) ((primitive remainder) a b))))
(define scm_num_str (lambda (n) ((primitive values) ((primitive +) n 1) "s")))
(define scm_rows_py
  (lambda ()
    ((primitive vector) ((primitive py_u64_succ) 18446744073709551614) ((primitive py_f32_half) 0.5) ((primitive py_char_up) #\λ)
                        ((primitive py_opt_succ) '(1)) ((primitive py_opt_succ) '()) ((primitive py_res_flip) '(err . "e"))
                        ((primitive py_color_next) 'blue) ((primitive py_point_move) '((x . 5) (label . "s")))
                        ((primitive call-with-values) (lambda () ((primitive py_divmod) -7 2)) (primitive vector)))))

;; what thunk raised, by its text; its value written when it raised nothing
(define said
  (lambda (thunk)
    ((lambda (r)
       (if ((primitive pair?) r)
           (if ((primitive condition?) ((primitive car) r)) ((primitive condition-message) ((primitive car) r)) r)
           r))
     (catch thunk))))

;; the rows: Python's
((primitive py_main))

;; a continuation captured under Python's frames (in a callback of py_map's), re-entered after py_map returned: refused where it
;; would re-enter, whose handler is catch's, so the row is shown again
(define again #f)
(show (said (lambda () ((primitive list->vector) ((primitive py_map) (lambda (x) ((primitive call/cc) (lambda (k) (if ((primitive =) x 2) (set! again k)) x))) '(1 2 3))))))
(if again ((lambda (k) (set! again #f) (k '100)) again))

;; the end: Python's sys.exit, which no handler here stops
(show (catch (lambda () ((primitive py_finish) 3))))
(show "not reached")
