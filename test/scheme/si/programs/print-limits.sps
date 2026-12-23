;; crops-silent-1223 (main's silent-limits report, ten 8): Chez's printer limits, which si's printer does not read: a value it would
;; not honour is refused by name (an &assertion whose who is the parameter), each caught and its who printed; the defaults and the
;; values si honours go on. Chez 10.3.0's own answers, from its mats (6.ms's mats print-parameters and print-radix, misc.ms's
;; print-vector-length), beside each line: si's before this printed the values unlimited, and (print-vector-length) was #t.
(import (chezscheme))
(define (try name thunk)
  (display name) (display ": ")
  (display (guard (c [(assertion-violation? c) (string-append "refused by " (symbol->string (condition-who c)))]) (thunk)))
  (newline))
(try "defaults" (lambda () (format "~s ~s ~s ~s" (print-radix) (print-length) (print-level) (print-vector-length))))  ; Chez: 10 #f #f #f
(try "radix 10" (lambda () (parameterize ([print-radix 10]) (format "~s" 35))))                                       ; Chez: 35
(try "radix 36" (lambda () (parameterize ([print-radix 36]) (format "~s" 35))))                                       ; Chez: #36rZ
(try "length 3" (lambda () (parameterize ([print-length 3]) (format "~s" '(a b c d e)))))                             ; Chez: (a b c ...)
(try "level 2" (lambda () (parameterize ([print-level 2]) (format "~s" '(a (b (c)))))))                               ; Chez: (a (b ...))
(try "vector length" (lambda () (parameterize ([print-vector-length #t]) (format "~s" '#(1 2 3 3 3)))))               ; Chez: #5(1 2 3)
(try "radix 37" (lambda () (parameterize ([print-radix 37]) (format "~s" 35))))                                       ; Chez: refused by print-radix
(try "no limits" (lambda () (parameterize ([print-length #f] [print-level #f] [print-vector-length #f]) (format "~s" '(1 #(2 2))))))
