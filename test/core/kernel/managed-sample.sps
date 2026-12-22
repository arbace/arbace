;; CR7's evaluator's Scheme sample (doc/core/SPEC.md §19.8): run by the core's evaluator from its lowering
;; (managed-sample.core), its output si's (managed-sample.out). Escapes out of a dynamic-wind and re-entries into it, a
;; continuation re-entered into an argument (the frames copied), call/cc as a value (si's own continuations on the same
;; machine), several values through a continuation, a thunk forced re-entrantly (R7RS's rule: the first value written stays),
;; a chain of forces, force of a value, raise-continuable under a handler, a generator on call/cc.
(import (rnrs) (rnrs r5rs))
(define (show . xs) (for-each display xs) (newline))
(define trail '())
(define (note x) (set! trail (cons x trail)))

;; an escape out of two winds runs both afters, innermost first; the winds the target shares run nothing
(dynamic-wind
  (lambda () (note 'in0))
  (lambda ()
    (call/cc
      (lambda (out)
        (dynamic-wind
          (lambda () (note 'in1))
          (lambda () (dynamic-wind (lambda () (note 'in2)) (lambda () (out 'x)) (lambda () (note 'out2))))
          (lambda () (note 'out1))))))
  (lambda () (note 'out0)))
(show (reverse trail))

;; a re-entry runs the befores again
(set! trail '())
(define re #f)
(define times 0)
(dynamic-wind
  (lambda () (note 'before))
  (lambda () (call/cc (lambda (k) (set! re k))) (set! times (+ times 1)) (note times))
  (lambda () (note 'after)))
(if (< times 3) (re 'again))
(show (reverse trail))

;; a continuation re-entered into an argument: the arguments before it keep their values
(define k2 #f)
(define n2 0)
(define r2 (list (begin (set! n2 (+ n2 1)) n2) (call/cc (lambda (k) (set! k2 k) 'first)) n2))
(show r2)
(if (< n2 2) (begin (set! n2 (+ n2 10)) (k2 'second)))

;; call/cc as a value: si's continuation, the core's frames under it
(show (+ 1 (apply call-with-current-continuation (list (lambda (k) (* 10 (k 41)))))))
;; several values through a continuation
(show (call-with-values (lambda () (call/cc (lambda (k) (k 1 2 3)))) list))
(show (call-with-values (lambda () (call/cc (lambda (k) (k)))) list))

;; R7RS 4.2.5: a promise forced within its own forcing keeps the first value
(define count 0)
(define p (delay (begin (set! count (+ count 1)) (if (> count x) count (force p)))))
(define x 5)
(show (force p) " " (begin (set! x 10) (force p)))
;; the inner force writes first; the outer's own value is dropped
(define r 0)
(define q (delay (begin (set! r (+ r 1)) (if (= r 1) (begin (force q) 'outer) 'inner))))
(show (force q) " " (force q) " " r)
;; a thunk forced from a thunk: delay and force are si's primitives under (rnrs r5rs), lowered to lazy.thunk and lazy.force
(define (chain n) (delay (if (= n 0) 'end (force (chain (- n 1))))))
(show (force (chain 1000)) " " (force 8))

;; raise-continuable: the handler's value the raise's
(show (with-exception-handler (lambda (c) (* c 2)) (lambda () (+ 1 (raise-continuable 20)))))
;; guard's re-raise re-enters the raise's winds (racket's exceptions test)
(set! trail '())
(show (guard (e [(eq? e 5) 'five]) (guard (e [(eq? e 6) 'six]) (dynamic-wind (lambda () (note 'in)) (lambda () (raise 5)) (lambda () (note 'out))))))
(show (reverse trail))

;; a generator on call/cc: each element handed out, the walk resumed, the latest caller's continuation the one returned to
(define (make-gen lst)
  (define return #f)
  (define resume #f)
  (lambda ()
    (call/cc (lambda (r)
      (set! return r)
      (if resume
          (resume #f)
          (begin
            (for-each (lambda (x) (call/cc (lambda (next) (set! resume next) (return x)))) lst)
            (return 'done)))))))
(define g (make-gen '(a b c)))
(show (g) (g) (g) (g) (g))
;; tail calls in a loop and a deep non-tail recursion
(define (loop i acc) (if (= i 0) acc (loop (- i 1) (+ acc i))))
(show (loop 100000 0))
(define (deep i) (if (= i 0) 0 (+ 1 (deep (- i 1)))))
(show (deep 100000))
