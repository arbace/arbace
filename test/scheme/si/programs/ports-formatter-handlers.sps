;; scheme-ports-1223 (SFX1, a80665d's read of 62ea61b685): a continuation captured inside a formatter and entered after the report
;; finds the program's handlers again (the formatter runs with none, a frame under its run restores them). si's lines: a user
;; formatter through (psyntax system $all)'s si-own $condition-formatter!.
(import (chezscheme) (only (psyntax system $all) $condition-formatter!))
(define c (guard (c (#t c)) (errorf 'w "x ~a" 1)))
(define saved #f)
(define n 0)
($condition-formatter! (lambda (s xs) (call/cc (lambda (k) (set! saved k))) "formatted"))
(with-exception-handler
  (lambda (e) (list 'outer-got e))
  (lambda ()
    (display-condition c)
    (newline)
    (set! n (+ n 1))
    (display (list 'n n 'p3 (raise-continuable 'p3)))
    (newline)
    (when (< n 2) (saved #f))))
(display "done\n")
