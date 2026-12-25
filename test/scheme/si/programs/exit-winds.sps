;; scheme-params-1224, SC223 (b) (the user, 2026-12-24: match Chez): exit runs the after thunks too, each under its dynamic-wind's handlers, and its status
;; stands. The output Chez 10.3.0's.
(import (chezscheme))
(define (say . xs) (for-each display xs) (newline))
(with-exception-handler
  (lambda (e) (say "handler " e) 1)
  (lambda ()
    (parameterize ([print-radix 16])
      (dynamic-wind
        (lambda () (say "in 1"))
        (lambda () (dynamic-wind (lambda () (say "in 2")) (lambda () (exit 3)) (lambda () (say "out 2 " (raise-continuable 'c)))))
        (lambda () (say "out 1") (write 255) (newline))))))
(say "never")
