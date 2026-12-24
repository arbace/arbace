;; ports-pq7: a80665d's PQ7 on scheme-ports-1223, si's own model (no Chez run: its repositioning of a transcoded utf-8 port is
;; unknown, SPEC §14); no files written
(import (chezscheme))
(define-syntax t
  (syntax-rules ()
    ((_ label e)
     (begin (display label) (display " | ")
            (write (guard (c (#t (list 'raise (if (who-condition? c) (condition-who c) #f)
                                       (if (message-condition? c) (condition-message c) #f))))
                     e))
            (newline)))))
(define v (let ((v (make-bytevector 2002 #x41))) (bytevector-u8-set! v 2000 #xFF) (bytevector-u8-set! v 2001 #x42) v))
(define q (transcoded-port (open-bytevector-input-port v) (make-transcoder (utf-8-codec) 'none 'raise)))
(t "P1 five read-chars" (list (read-char q) (read-char q) (read-char q) (read-char q) (read-char q)))
(set-port-position! q 1990)
(t "P2 after set-port-position! to 1990, get-char: a new fill, its error named get-char"
   (let loop ((i 0) (acc '())) (if (< i 12) (loop (+ i 1) (cons (get-char q) acc)) (reverse acc))))
(t "P3 the next get-char, after the bad byte" (get-char q))
(display "done\n")
