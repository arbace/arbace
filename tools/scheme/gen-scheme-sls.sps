;;;; scheme-format-1223 (A4): scheme/lib/scheme.sls, (scheme), from scheme/lib/chezscheme.sls's export list: the same names in the
;;;; same order, filled to 130 columns. Run from the checkout, its output the file:
;;;;   .tmp/si/si-light --pp .tmp/si/psyntax.pp.ss --lib scheme/lib tools/scheme/gen-scheme-sls.sps > scheme/lib/scheme.sls
;;;; The row si/scheme-exports checks the two lists agree.
(import (chezscheme))
(define lib (call-with-input-file "scheme/lib/chezscheme.sls" read))
(define exports (cdr (assq 'export (cddr lib))))
(display ";;;; (scheme): Chez's name for its own system library, the same bindings as (chezscheme) (SMR7: 8.ms's libraries import it).\n")
(display ";;;; Generated from scheme/lib/chezscheme.sls's export list by tools/scheme/gen-scheme-sls.sps (doc/scheme/MATURITY-REVIEW.md,\n")
(display ";;;; \"As built: SMR7\"); regenerate it when that list changes (the row si/scheme-exports checks it).\n")
(display "(library (scheme)\n  (export")
(let loop ((xs exports) (col 130))
  (if (null? xs)
      (display ")\n  (import (chezscheme)))\n")
      (let ((s (symbol->string (car xs))))
        (if (> (+ col 1 (string-length s)) 130)
            (begin (display "\n    ") (display s) (loop (cdr xs) (+ 4 (string-length s))))
            (begin (display " ") (display s) (loop (cdr xs) (+ col 1 (string-length s))))))))
