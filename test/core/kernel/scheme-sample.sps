;; CR7's sample program (doc/core/SPEC.md §19.6): call/cc re-entered, dynamic-wind on every entry and exit, promises forced
;; once (delay and make-promise), a generator from a library, letrec's check; its dump is test/core/kernel/scheme-sample.dump
(import (rnrs) (rnrs r5rs) (cr7 gen))
(define (show . xs) (for-each display xs) (newline))
(define k #f)
(define n 0)
(dynamic-wind
  (lambda () (show "in " n))
  (lambda () (call/cc (lambda (c) (set! k c))) (set! n (+ n 1)) (show "n=" n))
  (lambda () (show "out " n)))
(if (< n 3) (k 'again))
(define p (delay (begin (show "forced") (* 6 7))))
(show (force p) " " (force p) " " (force 5))
(define g (make-gen '(a b c)))
(show (g) (g) (g) (g) " " (count))
(letrec ([even? (lambda (i) (if (= i 0) #t (odd? (- i 1))))] [odd? (lambda (i) (if (= i 0) #f (even? (- i 1))))])
  (show (even? 10) (call-with-values (lambda () (call-with-current-continuation (lambda (e) (e 1 2) 3))) +) #\a 1.5 "s\t"))
(show (guard (c (#t (condition-message c))) (letrec ([a (lambda () b)] [b (a)]) b)))
