#!r6rs
;;;; Queue 675's slice 6 (674-Q4 (a)): sqrt, sin, cos, tan, asin, acos and atan of flonum complex numbers printed in full
;;;; (number->string's shortest form names each part's binary64), so that a last-bit difference shows. si computes them by
;;;; Go's math/cmplx algorithms (675-S3-2 (a)), since slice 6 its copy go/arbace/gomath/cmplx (go1.27.1's pure Go, no product
;;;; fused): the same bits on every host. The inputs are points where Go's own math/cmplx on arm64 (fused, its assembly Exp)
;;;; differs from the copy; Chez's and Chibi's algorithms are their own, so these lines are si's, not the references'.
(import (rnrs))
(define-syntax p
  (syntax-rules ()
    ((_ e) (begin (write 'e) (display " => ") (display (number->string e)) (newline)))))
(p (sqrt -3.7-2.7i))
(p (sqrt -3.3+2.7i))
(p (sin -0.8-2.8i))
(p (sin -0.8-1.8i))
(p (cos -0.8-2.8i))
(p (cos -0.8-1.8i))
(p (tan -3.5-1.5i))
(p (tan -3.5+1.5i))
(p (asin -3.8+2.7i))
(p (asin -3.4+1.1i))
(p (acos -3.8+2.7i))
(p (acos -3.7-2.2i))
(p (atan -3.9-2.4i))
(p (atan -3.9+1.1i))
