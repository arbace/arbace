;; scheme-display-1223's flvector: Chez's flvector as a type of its own. One line each: the expression, " | ", its value written
;; (or Chez's condition, display-condition's words). The type, its predicates, the empty one, eqv? and equal?, write
;; of #vfl(, and every flvector procedure's errors (a wrong type, index, count or length). flvector-probe.sps less its reads of #vfl(
;; from a string port (si reads Chez's lexical syntax only in Chez's lexical mode) and print-vector-length (si's printer refuses it)
;; (make-flvector 2) without a fill asked only for its type and length: Chez leaves the elements unspecified
(import (chezscheme))
(define-syntax t (syntax-rules () ((_ e) (begin (write 'e) (display " | ")
  (guard (c (#t (display-condition c))) (write e)) (newline)))))
(define l (flvector 1.0 2.0 3.0)) (define v (vector 1.0 2.0 3.0)) (define f (fxvector 1 2 3))
;; the type
(t (flvector? l)) (t (flvector? v)) (t (flvector? f)) (t (vector? l)) (t (fxvector? l)) (t (bytevector? l))
(t (flvector? (flvector))) (t (vector? (flvector))) (t (flvector? '#())) (t (flvector? (make-flvector 0)))
(t (eq? (flvector) (flvector))) (t (eq? (flvector) (make-flvector 0))) (t (eq? (flvector) (flvector-copy (flvector))))
(t (eqv? l l)) (t (eqv? l (flvector 1.0 2.0 3.0))) (t (equal? l (flvector 1.0 2.0 3.0))) (t (equal? l v))
(t (equal? (flvector +nan.0) (flvector +nan.0))) (t (equal? (flvector 0.0) (flvector -0.0))) (t (equal? (flvector) (vector)))
(t (mutable-vector? l)) (t (immutable-vector? l))
;; write and read
(t l) (t (flvector)) (t (flvector +inf.0 -0.0 +nan.0 1e300)) (t (list l (vector l)))
(t (format "~a" l)) (t (with-output-to-string (lambda () (display l))))
;; the procedures
(t (flvector)) (t (flvector 1.0 2)) (t (flvector 'a))
(t (flvector? (make-flvector 2))) (t (flvector-length (make-flvector 2))) (t (make-flvector 2 1.5)) (t (make-flvector 2 1)) (t (make-flvector -1)) (t (make-flvector 'a 1.0))
(t (flvector-length l)) (t (flvector-length v))
(t (flvector-ref l 0)) (t (flvector-ref l 3)) (t (flvector-ref l -1)) (t (flvector-ref l 'a)) (t (flvector-ref v 0))
(t (let ([x (flvector 1.0 2.0)]) (flvector-set! x 0 9.0) x)) (t (flvector-set! l 0 9)) (t (flvector-set! l 3 9.0)) (t (flvector-set! v 0 9.0))
(t (flvector->list l)) (t (flvector->list v)) (t (list->flvector '(1.0 2.0))) (t (list->flvector '(1 2))) (t (list->flvector 'a))
(t (flvector-copy l)) (t (eq? l (flvector-copy l))) (t (flvector-copy v))
(t (let ([x (flvector 1.0 2.0)]) (flvector-fill! x 7.0) x)) (t (flvector-fill! l 7)) (t (flvector-fill! v 7.0))
(t (let ([x (flvector 1.0 2.0 3.0)]) (flvector-copy! (flvector 8.0 9.0) 0 x 1 2) x)) (t (flvector-copy! l 0 v 0 1)) (t (flvector-copy! v 0 l 0 1))
(t (flvector-copy! l 0 l 2 2)) (t (flvector-copy! l -1 l 0 1))
;; the vector procedures given an flvector
(t (vector-length l)) (t (vector-ref l 0)) (t (vector->list l)) (t (vector-copy l)) (t (vector-fill! (flvector 1.0) 2.0))
