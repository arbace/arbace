;; scheme-params-1224, SC223 (b) (the user, 2026-12-24: match Chez): an uncaught serious condition leaves its dynamic-winds and parameterizes first, the
;; innermost first, and is then reported under the outer values: 255 and 255, not #xFF and FF. The output Chez 10.3.0's.
(import (chezscheme))
(define (say . xs) (for-each display xs) (newline))
(define p (make-parameter 'outer))
(parameterize ([print-radix 16] [p 'one])
  (dynamic-wind
    (lambda () (say "in 1 " (p)))
    (lambda ()
      (parameterize ([print-radix 8] [p 'two])
        (dynamic-wind
          (lambda () (say "in 2 " (p)))
          (lambda ()
            (say (with-exception-handler (lambda (e) (list e 'handled)) (lambda () (raise-continuable 'c))))
            (sort (lambda (a b) (errorf 'w "~s and ~a" 255 255)) '(2 1)))
          (lambda () (say "out 2 " (p))))))
    (lambda () (say "out 1 " (p)))))
(say "never")
