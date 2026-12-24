;; scheme-format-1223 (A4): (scheme) exports what (chezscheme) exports, in its order (scheme/lib/scheme.sls is
;; tools/scheme/gen-scheme-sls.sps's output; the files found from this one's directory, where bin/si check runs it); the names
;; either lacks, else "same"
(import (chezscheme))
(define (exports file) (cdr (assq 'export (cddr (call-with-input-file file read)))))
(define c (exports "../../../../scheme/lib/chezscheme.sls"))
(define s (exports "../../../../scheme/lib/scheme.sls"))
(if (equal? c s)
    (display "same\n")
    (begin (display "(scheme) lacks ") (write (remp (lambda (x) (memq x s)) c)) (newline)
           (display "(chezscheme) lacks ") (write (remp (lambda (x) (memq x c)) s)) (newline)))
