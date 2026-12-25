;; scheme-params-1224, SC223 (b) (the user, 2026-12-24: match Chez): an after thunk's own error replaces the one that ran it, and the after thunks left run.
;; The output Chez 10.3.0's.
(import (chezscheme))
(define (say . xs) (for-each display xs) (newline))
(dynamic-wind
  (lambda () (say "in 1"))
  (lambda ()
    (dynamic-wind
      (lambda () (say "in 2"))
      (lambda () (error 'foo "first"))
      (lambda () (say "out 2") (error 'bar "second"))))
  (lambda () (say "out 1")))
(say "never")
