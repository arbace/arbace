;; scheme-params-1224, SC223 (b) (the user, 2026-12-24: match Chez): an after thunk may invoke a continuation, and the program goes on, after an error, an
;; error inside a primitive's callback, and an exit; or enter the body again. The output Chez 10.3.0's.
(import (chezscheme))
(define (say . xs) (for-each display xs) (newline))
(define (try what thunk)
  (say what ": " (call/cc (lambda (k) (dynamic-wind void thunk (lambda () (say "out") (k 'escaped)))))))
(try "error" (lambda () (error 'a "x")))
(try "object" (lambda () (guard (e [#f 1]) (error 'a "x"))))
(try "callback" (lambda () (sort (lambda (a b) (error 'a "x")) '(2 1))))
(try "exit" (lambda () (exit 9)))
(define k2 #f)
(define n 0)
(define go #t)
(call/cc
  (lambda (done)
    (dynamic-wind
      (lambda () (say "in"))
      (lambda () (call/cc (lambda (k) (set! k2 k))) (set! n (+ n 1)) (error 'a "x" n))
      (lambda () (say "out " n) (if (< n 3) (k2 1) (done 1))))))
(say "end")
