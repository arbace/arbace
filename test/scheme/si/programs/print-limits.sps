;; crops-silent-1223 (main's silent-limits report, ten 8; main's ruling on its review, S1): Chez's printer limits, which si's
;; printer does not read: a print a limit would change is refused by name (an &assertion whose who is the limit), each caught and
;; its who printed; a print the limit leaves alone runs. Chez 10.3.0's own answers beside each line, from its mats (6.ms's mats
;; print-parameters and print-radix, misc.ms's print-vector-length) and the pinned Chez's runs of the review's p1.sps. Before
;; this, si printed every one of them unlimited, and (print-vector-length) was #t.
(import (chezscheme))
(define (try name thunk)
  (display name) (display ": ")
  (display (guard (c [(assertion-violation? c) (string-append "refused by " (symbol->string (condition-who c)))]) (thunk)))
  (newline))
(try "defaults" (lambda () (format "~s ~s ~s ~s" (print-radix) (print-length) (print-level) (print-vector-length))))  ; Chez: 10 #f #f #f
(try "radix 36" (lambda () (parameterize ([print-radix 36]) (format "~s" 35))))                                       ; Chez: #36rZ
(try "radix 2, displayed" (lambda () (parameterize ([print-radix 2]) (format "~a" 5))))                               ; Chez: 101
(try "radix 16, a digit displayed" (lambda () (parameterize ([print-radix 16]) (format "~a" 7))))                     ; Chez: 7
(try "radix 16, a string" (lambda () (parameterize ([print-radix 16]) (format "~a" "text"))))                        ; Chez: text
(try "length 3" (lambda () (parameterize ([print-length 3]) (format "~s" '(a b c d e)))))                             ; Chez: (a b c ...)
(try "length 100, short" (lambda () (parameterize ([print-length 100]) (format "~s" '(1 2 3)))))                      ; Chez: (1 2 3)
(try "level 2" (lambda () (parameterize ([print-level 2]) (format "~s" '(a (b (c)))))))                               ; Chez: (a (b (...)))
(try "level 100" (lambda () (parameterize ([print-level 100]) (format "~s" '(1 (2))))))                               ; Chez: (1 (2))
(try "vector length" (lambda () (parameterize ([print-vector-length #t]) (format "~s" '#(1 2 3 3 3)))))               ; Chez: #5(1 2 3)
(try "vector length, no vector" (lambda () (parameterize ([print-vector-length #t]) (format "~s" '(1 2)))))           ; Chez: (1 2)
(try "vector length 0" (lambda () (parameterize ([print-vector-length 0]) (print-vector-length))))                    ; Chez: #t
(try "write under length 1" (lambda () (parameterize ([print-length 1]) (write '(1 2)) "")))                         ; Chez: (1 ...)
(try "radix 37" (lambda () (parameterize ([print-radix 37]) (format "~s" 35))))                                       ; Chez: refused by print-radix
(try "length -1" (lambda () (parameterize ([print-length -1]) 1)))                                                    ; Chez: refused by print-length
(try "no limits" (lambda () (parameterize ([print-length #f] [print-level #f] [print-vector-length #f]) (format "~s" '(1 #(2 2))))))
