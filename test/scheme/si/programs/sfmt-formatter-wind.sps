;; scheme-format-1223 (SFR1): a formatter that raises is wound back: its dynamic-wind's after thunk runs and its parameterize ends
;; before the report goes on (a80665d's f6), and what a formatter writes to stdout before it raises is flushed with the report of an
;; uncaught error (status 255). A user formatter, installed through (psyntax system $all)'s $condition-formatter! (si's own).
(import (chezscheme) (only (psyntax system $all) $condition-formatter!))
(define p (make-parameter 'outer)) (define trail '()) (define (note x) (set! trail (cons x trail)))
(define c (guard (c (#t c)) (errorf 'w "~a" 1)))
($condition-formatter! (lambda (s xs) (dynamic-wind (lambda () (note 'in)) (lambda () (parameterize ((p 'inner)) (car '()))) (lambda () (note 'out)))))
(define n 0) (define k0 #f) (call/cc (lambda (k) (set! k0 k))) (set! n (+ n 1))
(display n) (write (reverse trail)) (write (p)) (newline)
(when (= n 1) (display-condition c) (newline) (write (reverse trail)) (write (p)) (newline) (k0 #f))
($condition-formatter! (lambda (s xs) (display "partial-out ") (car '())))
(errorf 'w "~a" 2)
