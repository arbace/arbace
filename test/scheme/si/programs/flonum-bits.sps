#!r6rs
;;;; Queue 675 (674-Q3 (a), 674-Q4 (b)): flonum results printed in full (number->string's shortest form, which names the
;;;; binary64 exactly), so that a last-bit difference from the references shows. Chez and Chibi are C on Alpine: unfused
;;;; arithmetic and musl's libm; si's transcendentals are go/arbace/libm (musl 1.2.6) and its arithmetic unfused on every host.
;;;; The first inputs are 674's, where Go's math on arm64, Go's math unfused and musl differ; the last ones where si's earlier
;;;; correctly rounded functions (SM5's 200-bit big.Float) and musl differ in the last bit.
(import (rnrs))
(define-syntax p
  (syntax-rules ()
    ((_ e) (begin (write 'e) (display " => ") (display (number->string e)) (newline)))))
(p (sin -6.975216737651786))
(p (atan 2.0415188436342513))
(p (asin 0.6669098803912634))
(p (atan 9.763006047407835 14.753874424874187))
(p (mod 10.0 0.1))
(p (div 10.0 0.1))
(p (mod -7.3 0.7))
(p (expt 2 0+1i))
(p (log 1+2i))
(p (exp 1+2i))
(p (expt 2.5 1.5))
(p (sin 9.169605198186183))
(p (cos 2.178701746526326))
(p (tan -8.723454799067706))
(p (atan 4.43553544301855))
(p (asin 0.5134675462775261))
(p (acos 0.0873268152942129))
(p (exp 8.30358038761993))
(p (log 0.3579987116266388))
