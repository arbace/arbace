(import (rnrs))
(define (check n) (if (< n 0) (error 'check "no negative numbers" n) n))
