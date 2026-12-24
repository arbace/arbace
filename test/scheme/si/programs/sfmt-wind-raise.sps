;; scheme-format-1223 (SFW1, a80665d's w2): a formatter's after thunk that raises while the report winds back is passed over as the
;; formatter's own raise is: the plain message, no Go panic, under a user guard (which never gets it) and at top level (status 255).
(import (chezscheme) (only (psyntax system $all) $condition-formatter!))
(define c (guard (c (#t c)) (errorf 'w "x ~a" 1)))
($condition-formatter! (lambda (s xs) (dynamic-wind void (lambda () (car '())) (lambda () (vector-ref (vector) 0)))))
(display (guard (e (#t (list 'guard-got (condition-who e)))) (display-condition c) 'returned))
(newline)
(display "before\n")
(errorf 'w "top ~a" 1)
