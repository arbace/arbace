;; crops-silent-1223 (its review's T1): write, display and put-datum imported from (chezscheme) beside (rnrs) and (rnrs io ports) are
;; the same bindings as theirs, as in Chez's own libraries (Chez 10.3.0 runs this program); in
;; crops-silent-1223 (chezscheme)'s were wrappers, and the import failed with "two imports with different bindings". The
;; printer limits still reach them: a print they would change is refused (the runtime's check, which they call once a limit
;; is set), whichever library the procedure was imported from.
(import (rnrs) (rnrs io ports) (only (chezscheme) write display put-datum print-length print-level parameterize))
(write '(1 "two" #\3)) (newline)
(display '(1 "two" #\3)) (newline)
(put-datum (current-output-port) '#(a b)) (newline)
(display (guard (c [(assertion-violation? c) (condition-who c)]) (parameterize ([print-length 2]) (put-datum (current-output-port) '(1 2 3)))))
(newline)
(display (guard (c [(assertion-violation? c) (condition-who c)]) (parameterize ([print-level 1]) (write '(1 #() (2))))))
(newline)
(parameterize ([print-level 1]) (write '(1 #())))
(newline)
