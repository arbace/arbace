;; crops-silent-3: which strings, vectors and bytevectors Chez 10.3.0 holds immutable, as main's run of Chez at its pin on amd64
;; answered (doc/scheme/SPEC.md section 13): literals are mutable, one object a literal (the next evaluation sees the change);
;; number->string's and string-append's results are mutable; symbol->string's result is immutable and the same object from call
;; to call; string->immutable-string's, vector->immutable-vector's and bytevector->immutable-bytevector's results are immutable.
;; A mutation of an immutable one raises Chez's "~s is not a mutable string" (vector, bytevector) with the mutator's name.
(import (chezscheme))
(define (show x) (write x) (newline))
(define (try thunk)
  (guard (c [#t (display (condition-who c)) (display ": ")
                (display (apply format (condition-message c) (condition-irritants c))) (newline)])
    (show (thunk))))
(define (lit) "abc")
(define (vlit) '#(1 2))
;; literals: mutable, one object
(try (lambda () (let ([s (lit)]) (string-set! s 0 #\z) s)))
(try (lambda () (lit)))
(try (lambda () (let ([v (vlit)]) (vector-set! v 0 9) (vlit))))
(try (lambda () (let ([v '#vu8(1 2)]) (bytevector-u8-set! v 0 9) v)))
(try (lambda () (let ([p '(1 2)]) (set-car! p 9) p)))
(try (lambda () (let ([s "abc"]) (string-fill! s #\z) s)))
(try (lambda () (let ([s (number->string 12)]) (string-set! s 0 #\x) s)))
(try (lambda () (list (mutable-string? "abc") (mutable-string? (number->string 12)) (mutable-string? (string-append))
                      (mutable-string? (string-append "" "")) (mutable-vector? '#(1 2)) (mutable-bytevector? '#vu8(1)))))
;; symbol->string: immutable, one object
(try (lambda () (string-set! (symbol->string 'abc) 0 #\x)))
(try (lambda () (string-fill! (symbol->string 'abc) #\x)))
(try (lambda () (string-truncate! (symbol->string 'abc) 1)))
(try (lambda () (substring-fill! (symbol->string 'abc) 0 1 #\x)))
(try (lambda () (string-copy! "x" 0 (symbol->string 'abc) 0 1)))
(try (lambda () (list (eq? (symbol->string 'abc) (symbol->string 'abc)) (mutable-string? (symbol->string 'abc))
                      (immutable-string? (symbol->string 'abc)))))
;; the makers of immutable ones
(try (lambda () (string-set! (string->immutable-string "abc") 0 #\x)))
(try (lambda () (vector-set! (vector->immutable-vector (vector 1 2)) 0 9)))
(try (lambda () (vector-fill! (immutable-vector 1 2) 0)))
(try (lambda () (vector-sort! < (vector->immutable-vector (vector 2 1)))))
(try (lambda () (bytevector-u8-set! (bytevector->immutable-bytevector (bytevector 1)) 0 2)))
(try (lambda () (let ([s (string->immutable-string "abc")]) (list (immutable-string? s) (mutable-string? (string-copy s))))))
;; string-truncate! cuts a mutable string in place
(try (lambda () (let ([s (string-copy "abcd")]) (string-truncate! s 2) s)))
