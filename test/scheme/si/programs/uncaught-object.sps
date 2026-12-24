;; scheme-params-1224, SC223 (b) (the user, 2026-12-24: match Chez): an object that is no serious condition, raised continuably with no handler, is reported
;; where it was raised, (#xFF #x100), and then the after thunks run. The output Chez 10.3.0's.
(import (chezscheme))
(define (say . xs) (for-each display xs) (newline))
(parameterize ([print-radix 16])
  (dynamic-wind
    (lambda () (say "in"))
    (lambda () (say "back: " (raise-continuable '(255 256))))
    (lambda () (say "out " 255))))
(say "never")
