;; crops-silent-3's review (S1, S2): an empty mutable vector stays mutable after vector->immutable-vector (Chez's returns an
;; immutable copy, never its argument marked); the mutators of immutable vectors and bytevectors raise Chez's "~s is not a mutable
;; vector" (bytevector) under their own names; vector-copy! writes into an immutable destination, as Chez's does (main's run of this program
;; under Chez 10.3.0 gave the golden: Chez refuses none of it, n = 0 included). The reader's
;; fxvector, flvector and bytevector errors (S3) are TestReadChezLexical's rows and 6.ms's mats (Chez's lexical mode only).
(import (chezscheme))
(define (show x) (write x) (newline))
(define (try thunk)
  (guard (c [#t (display (and (who-condition? c) (condition-who c))) (display ": ")
                (display (apply format (condition-message c) (condition-irritants c))) (newline)])
    (show (thunk))))
(define (elit) '#())
(define iv (vector->immutable-vector (vector 1 2)))
(define ib (bytevector->immutable-bytevector (bytevector 1 2 3 4 5 6 7 8)))
;; S1: the empty vector
(try (lambda () (let* ([v (vector)] [w (vector->immutable-vector v)]) (list (eq? v w) (mutable-vector? v) (immutable-vector? w)))))
(try (lambda () (vector->immutable-vector (elit)) (list (mutable-vector? (elit)) (mutable-vector? (vector)))))
(try (lambda () (let ([v (vector)]) (vector->immutable-vector v) (vector-fill! v 0) (vector-sort! < v) v)))
;; S2: the mutators' names
(try (lambda () (vector-copy! (vector 7 8) 0 iv 0 1)))
(try (lambda () (vector-copy! (vector 7 8) 0 iv 0 0)))
(try (lambda () (let ([v (vector 1 2)]) (vector-copy! (vector 7 8) 0 v 0 0) v)))
(try (lambda () (vector-set-fixnum! iv 0 9)))
(try (lambda () (vector-cas! iv 0 1 9)))
(try (lambda () (bytevector-u24-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-s24-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-u40-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-s40-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-u48-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-s48-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-u56-set! ib 0 1 (endianness little))))
(try (lambda () (bytevector-s56-set! ib 0 1 (endianness little))))
(try (lambda () (let ([b (make-bytevector 8 0)]) (bytevector-u24-set! b 0 #x10203 (endianness big)) b)))
(try (lambda () (list iv ib)))
