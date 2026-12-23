;; scheme-format-1223 (SFW2, a80665d's w3): a report made inside another (a formatter's display-condition into a string port) leaves
;; the outer report's cut as it was: both cut to six elements.
(import (chezscheme) (only (psyntax system $all) $condition-formatter!))
(define inner (guard (c (#t c)) (errorf 'in "inner ~s" (iota 20))))
(define once #t)
($condition-formatter!
  (lambda (s xs)
    (let ((pre (if once
                   (begin (set! once #f)
                          (let ((o (open-output-string))) (display-condition inner o) (string-append "[nested: " (get-output-string o) "] ")))
                   "")))
      (string-append pre (apply format s xs)))))
(define c (guard (c (#t c)) (errorf 'w "~s and ~s" (iota 20) (iota 20))))
(display-condition c)
(newline)
