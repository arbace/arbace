;; scheme-display-1223 (built as recommended, not ruled by the user): si's named limit, doc/scheme/SPEC.md section 14. Chez's read
;; takes its own lexical syntax on any port, #vfl(1.0) an flvector even in an R6RS program; si takes it only in Chez's lexical
;; mode (the mats) and elsewhere refuses it by its name, never reading it as something else. Its golden is si's run, by design:
;; this row holds si's refusal, which Chez does not share (Chez prints #vfl(1.0) here).
(import (chezscheme))
(define (try s)
  (guard (c (#t (display "refused, a lexical violation: ") (write (lexical-violation? c)) (display ": ")
                (let ([irr (condition-irritants c)]) (display (apply format (car irr) (cadr irr)))) (newline)))
    (let ([x (read (open-input-string s))])
      (display "read ") (write x) (display ", an flvector: ") (write (flvector? x)) (newline))))
(try "#vfl(1.0)")
(try "#vfx(1 2)")
