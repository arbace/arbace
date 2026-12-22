;; CR8 between managed worlds (doc/core/SPEC.md §36.13): the Scheme side of the program trio, si's core forms (no macro, every
;; primitive written (primitive NAME)), dumped by si's dumper into trio.dump and lowered by CR7 into trio.core. It is the program:
;; OCaml's unit (trio.ml) and JavaScript's script (trio.js) are run before it, which define functions only; it calls js_main, the
;; rows, then re-enters a continuation captured under JavaScript's frames. The ml_ and js_ primitives are its imports; the scm_
;; procedures are JavaScript's imports from it (and scm_show OCaml's).

(define show (lambda (x) ((primitive display) x) ((primitive newline))))

;; a value's text as write makes it: a character #\x, a string quoted, a symbol bare (the type rows, §36.19)
(define showw (lambda (x) ((primitive write) x) ((primitive newline))))

;; thunk's value, or what it raised: another world's error by its world and its text, an object of Scheme's by itself (duo's)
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

;; thunk's value, or what it raised (another world's error, by its world and text, or an object of Scheme's): #f
(define catch
  (lambda (thunk)
    ((primitive call/cc)
     (lambda (k)
       ((primitive with-exception-handler)
        (lambda (e) (k ((primitive list) e)))
        thunk)))))

;; JavaScript's and OCaml's imports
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
(define scm_apply (lambda (f x) (f x)))
(define scm_same_list (lambda (l) l))
(define scm_call_js (lambda (x) ((primitive +) ((primitive js_square) x) 1)))
(define scm_relay (lambda (f x) ((primitive ml_apply) f x)))
(define scm_fail (lambda (s) ((primitive error) 'scm_fail s)))
(define scm_tally_add (lambda (t n) ((primitive set-car!) t ((primitive +) ((primitive car) t) n)) ((primitive car) t)))
;; a pair of Scheme's lent to JavaScript, whose callback keeps it, adds 1 and throws: the error caught here, the pair's count back
(define scm_lend
  (lambda ()
    ((lambda (t)
       (catch (lambda () ((primitive js_hold_tally) t)))
       ((primitive car) t))
     ((primitive list) 0))))
;; an object of Scheme's raised through JavaScript, which catches and throws it again: home it is itself (eq?)
(define scm_home
  (lambda ()
    ((lambda (x)
       (if ((primitive eq?) ((primitive car) (catch (lambda () ((primitive js_rethrow) (lambda (y) ((primitive raise) x)))))) x) 1 0))
     ((primitive list) 'mine))))
;; a continuation of Scheme's taken outside a call into JavaScript and invoked inside a callback it makes: an escape
(define scm_escape
  (lambda ()
    ((primitive call/cc) (lambda (out) ((primitive js_apply) (lambda (x) (out 0)) 1)))))
;; a chain across the two worlds: no tail call
(define scm_down (lambda (n) (if ((primitive =) n 0) 0 ((primitive +) ((primitive js_down) ((primitive -) n 1)) 1))))

;; for the control other-agent (tools/boundrun): an import with an effect, a count of its calls
(define bumps 0)
(define scm_bump (lambda () (set! bumps ((primitive +) bumps 1)) bumps))
(define scm_bumps (lambda () bumps))

;; for the control exit-through-js (tools/boundrun): Scheme's exit inside a callback under JavaScript's frames, carried through them
(define scm_exit_via_js (lambda () ((primitive js_apply) (lambda (x) ((primitive exit) x)) 7)))

;; the rows: JavaScript's
((primitive js_main))

;; a function of JavaScript's with a default parameter (its :length 1, its :params 2), imported at two parameters
(show ((primitive js_times) 4 3))

;; the interface types of cr8-types (doc/core/SPEC.md §36.19), each in Scheme's own form: JavaScript's rows (js_rows_NAME), then
;; Scheme's calls into JavaScript and OCaml. Scalars: a u64 an exact integer (a bignum past int64), an f32 a flonum that is a
;; float32's value, a char a character
(define scm_u64_succ (lambda (n) ((primitive +) n 1)))
(define scm_f32_neg (lambda (x) ((primitive -) x)))
(define scm_char_up (lambda (c) ((primitive char-upcase) c)))
((primitive js_rows_scalars))
(showw ((primitive js_u64_succ) 41))
(show (caught (lambda () ((primitive js_u64_succ) 18446744073709551615))))
(show (caught (lambda () ((primitive js_u64_succ) -1))))
(showw ((primitive ml_u64_succ) 4611686018427387902))
(show (caught (lambda () ((primitive ml_u64_succ) 4611686018427387903))))
(show (caught (lambda () ((primitive ml_u64_succ) 4611686018427387904))))
(showw ((primitive js_f32_neg) 0.5))
(show (caught (lambda () ((primitive js_f32_neg) 0.1))))
(showw ((primitive js_char_up) #\λ))
(show (caught (lambda () ((primitive js_char_up) #\ß))))
(showw ((primitive ml_char_succ) #\a))
;; option, result, enum: an option a list of none or one, a result (ok . v) or (err . e), an enum a symbol (CR8-T4 to CR8-T6)
(define scm_opt_succ (lambda (o) (if ((primitive null?) o) '() ((primitive list) ((primitive +) ((primitive car) o) 1)))))
(define scm_opt_bad (lambda (n) n))
(define scm_res_flip
  (lambda (r) ((primitive cons) (if ((primitive eq?) ((primitive car) r) 'ok) 'err 'ok) ((primitive cdr) r))))
(define scm_color_next (lambda (c) (if ((primitive eq?) c 'red) 'green (if ((primitive eq?) c 'green) 'blue 'red))))
((primitive js_rows_variants))
(showw ((primitive js_opt_succ) '(41)))
(showw ((primitive js_opt_succ) '()))
(show (caught (lambda () ((primitive js_opt_succ) 5))))
(show (caught (lambda () ((primitive js_opt_succ) '(1 2)))))
(showw ((primitive ml_opt_opt) '()))
(showw ((primitive ml_opt_opt) '(())))
(showw ((primitive ml_opt_opt) '((1))))
(showw ((primitive js_res_flip) '(ok . 3)))
(showw ((primitive ml_res_flip) '(err . "x")))
(showw ((primitive ml_safe_div) 7 0))
(show (caught (lambda () ((primitive ml_res_flip) '(maybe . 1)))))
(showw ((primitive js_color_next) 'green))
(showw ((primitive ml_color_next) 'blue))
(show (caught (lambda () ((primitive ml_color_next) 'pink))))
;; records: an association list ((name . v) ...), its fields in any order (CR8-T7, CR8-T8)
(define field (lambda (r n) ((primitive cdr) ((primitive assq) n r))))
(define scm_point_move
  (lambda (p) ((primitive list) ((primitive cons) 'x ((primitive +) (field p 'x) 1))
                                ((primitive cons) 'label ((primitive string-append) (field p 'label) "'")))))
((primitive js_rows_records))
(showw ((primitive js_point_move) '((x . 1) (label . "a"))))
(showw ((primitive ml_point_move) '((label . "q") (x . 0))))
(show (caught (lambda () ((primitive ml_point_move) '((x . 1))))))
(show (caught (lambda () ((primitive ml_point_move) '((x . 1) (label . "a") (y . 2))))))
(show (caught (lambda () ((primitive ml_point_move) '((x . 1) (x . 2) (label . "a"))))))
(show (caught (lambda () ((primitive ml_point_move) '(x 1)))))
(show (caught (lambda () ((primitive ml_point_move) ((primitive list) ((primitive cons) ((primitive gensym) "x") 1) '(label . "a"))))))
(showw ((primitive ml_greet) '((name . "Bo"))))
(showw ((primitive ml_vec_scale) '((a . 0.5) (b . 1.0))))
;; several results: Scheme's values (CR8-T9)
(define scm_divmod (lambda (a b) ((primitive values) ((primitive quotient) a b) ((primitive remainder) a b))))
(define scm_three (lambda (a b) ((primitive values) a b 3)))
(define scm_num_str (lambda (n) ((primitive values) ((primitive +) n 1) "s")))
(define scm_one_value (lambda (a) a))
((primitive js_rows_results))
(showw ((primitive call-with-values) (lambda () ((primitive ml_divmod) 7 2)) (primitive list)))
(showw ((primitive call-with-values) (lambda () ((primitive js_divmod) 9 4)) (primitive list)))
(showw ((primitive call-with-values) (lambda () ((primitive js_num_str) 1)) (primitive list)))
(showw ((primitive call-with-values) (lambda () ((primitive ml_num_str) 1)) (primitive list)))
(showw ((primitive call-with-values) (lambda () ((primitive ml_num_str_via_js) 1)) (primitive list)))
(show (caught (lambda () ((primitive js_pair_bad)))))
;; a handle inside another type (§36.19): Scheme's tallies lent in a list, OCaml's cells handed out in one
(define scm_lend_tallies
  (lambda () ((primitive js_tallies_sum) ((primitive list) ((primitive list) 1) ((primitive list) 2) ((primitive list) 3)))))
(define scm_check_tallies
  (lambda ()
    (caught (lambda () ((primitive js_tallies_check) ((primitive list) ((primitive vector) ((primitive list) 1) 1)
                                                                       ((primitive vector) ((primitive list) 2) 2)
                                                                       ((primitive vector) ((primitive list) 3) 1152921504606846976)))))))
(define scm_cells_bad (lambda () (caught (lambda () ((primitive ml_cells_bad) ((primitive list) 0))))))
((primitive js_rows_handles))
(show (scm_check_tallies))
(show (scm_cells_bad))
(define cs ((primitive ml_cells) 2))
(show ((primitive ml_cells_sum) cs))
((primitive drop_cell) ((primitive car) cs))
((primitive drop_cell) ((primitive car) ((primitive cdr) cs)))
(show (caught (lambda () ((primitive ml_cells_sum) cs))))
(show ((primitive ml_cells_freed)))

;; a continuation captured under JavaScript's frames (in a callback of js_map's), re-entered after js_map returned: the program
;; ends with the refusal (status 255)
(define again #f)
(show ((primitive js_map) (lambda (x) ((primitive call/cc) (lambda (k) (if ((primitive =) x 2) (set! again k)) x))) '(1 2 3)))
(if again ((lambda (k) (set! again #f) (k '100)) again))
(show "not reached")
