;; scheme-format-1223 (A1): a read error in the program's own source is reported as an uncaught condition (status 255), never a Go
;; panic: no &who and #f, the position counted from the end of the datum before (SPEC §14)
(import (chezscheme))
(display "go\n")
(display (car (quote (1 . #<foo>))))
