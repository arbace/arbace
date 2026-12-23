;; scheme-format-1223 (SFF1): the report's formatter under the user's print-radix and print-vector-length, which si's printer does
;; not carry: the report unsets them (it does not honour them, SPEC §14's named limit), and a formatter that raises falls back to
;; the plain message; never a Go panic. display-condition's text first, then an uncaught errorf's report (status 255).
(import (chezscheme))
(define (dc c) (display-condition c) (newline))
(parameterize ((print-vector-length #t))
  (guard (c (#t (dc c))) (errorf 'w "~s" '#(1 1 1))))
(parameterize ((print-radix 16))
  (guard (c (#t (dc c))) (errorf 'w "~s and ~a" 255 255)))
(display "still here\n")
(parameterize ((print-radix 16)) (errorf 'w "~s and ~a" 255 255))
