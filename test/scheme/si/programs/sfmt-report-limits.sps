;; scheme-format-1223 (SFF1), scheme-params-1224: the report under the user's print-radix and print-vector-length, honoured as Chez
;; honours them. display-condition's text first, Chez 10.3.0's; then an uncaught errorf's report (status 255), si's line: Chez leaves
;; the parameterize before it reports and prints 255 and 255 (SPEC §14, SC223 (a)).
(import (chezscheme))
(define (dc c) (display-condition c) (newline))
(parameterize ((print-vector-length #t))
  (guard (c (#t (dc c))) (errorf 'w "~s" '#(1 1 1))))
(parameterize ((print-radix 16))
  (guard (c (#t (dc c))) (errorf 'w "~s and ~a" 255 255)))
(display "still here\n")
(parameterize ((print-radix 16)) (errorf 'w "~s and ~a" 255 255))
