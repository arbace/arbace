;; crops-silent-1223 (main's silent-limits report, ten 8; main's ruling on its review, S1): Chez's printer limits, which si's
;; printer does not read: a print a limit would change is refused by name (an &assertion whose who is the limit), each caught and
;; its who printed; a print the limit leaves alone runs. Chez 10.3.0's own answers beside each line, from its mats (6.ms's mats
;; print-parameters and print-radix, misc.ms's print-vector-length) and the pinned Chez's runs of the review's p1.sps. Before
;; this, si printed every one of them unlimited, and (print-vector-length) was #t. crops-silent-1223's review, T3 and T4: an empty
;; vector below print-level is printed, as Chez prints it; a sublist shared by two places, a bytevector, a flonum under print-radix
;; and a box's content are checked (the check refuses where it cannot tell Chez's answer is the unlimited one).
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
(try "level 1, an empty vector" (lambda () (parameterize ([print-level 1]) (format "~s" (list 1 (vector))))))                ; Chez: (1 #())
(try "level 2, a shared sublist" (lambda () (let ([s (list 1)]) (parameterize ([print-level 2]) (format "~s" (list s (list s)))))))         ; Chez: ((1) (...))
(try "length 2, a bytevector" (lambda () (parameterize ([print-length 2]) (format "~s" (bytevector 1 2 3)))))       ; Chez: not probed here
(try "radix 16, a flonum" (lambda () (parameterize ([print-radix 16]) (format "~s" 1.5))))                          ; Chez: not probed here
(try "length 1, a box" (lambda () (parameterize ([print-length 1]) (format "~s" (box (list 1 2))))))                ; Chez: #&(1 ...)
;; crops-silent-1223, main's reading of 547e966749 against the pinned Chez (F1, F2): print-length, print-level and
;; print-vector-length are write's alone, display (~a, printf's and fprintf's ~a) prints in full under them; a bytevector under
;; print-vector-length is refused as a vector is, Chez writing #2vu8(1) for (bytevector 1 1)
(try "length 3, displayed" (lambda () (parameterize ([print-length 3]) (format "~a" '(a b c d e)))))                 ; Chez: (a b c d e)
(try "level 2, displayed" (lambda () (parameterize ([print-level 2]) (let-values ([(p get) (open-string-output-port)]) (display '(a (b (c))) p) (get)))))  ; Chez: (a (b (c)))
(try "vector length, printf ~a" (lambda () (parameterize ([print-vector-length #t]) (with-output-to-string (lambda () (printf "~a" '#(1 2 3 3 3)))))))  ; Chez: #(1 2 3 3 3)
(try "length 1, fprintf ~a" (lambda () (parameterize ([print-length 1]) (let-values ([(p get) (open-string-output-port)]) (fprintf p "~a" '(1 2)) (get)))))  ; Chez: (1 2)
(try "length 1, displayed, written inside" (lambda () (parameterize ([print-length 1]) (format "~a ~s" '(1 2) '(3 4)))))  ; Chez: (1 2) (3 ...)
(try "vector length, a bytevector" (lambda () (parameterize ([print-vector-length #t]) (format "~s" (bytevector 1 1)))))  ; Chez: #2vu8(1)
(try "vector length, an empty bytevector" (lambda () (parameterize ([print-vector-length #t]) (format "~s" (bytevector)))))  ; Chez: not #vu8() (main's reading)
(try "vector length, a bytevector in a list" (lambda () (parameterize ([print-vector-length #t]) (format "~s" (list (bytevector 1 1))))))  ; Chez: (#2vu8(1))
(try "no limits" (lambda () (parameterize ([print-length #f] [print-level #f] [print-vector-length #f]) (format "~s" '(1 #(2 2))))))
