#!r6rs
;;;; Chez Scheme's make-parameter and parameterize for (chezscheme) (proofs-cures-1227): SRFI 39's reference implementation as
;;;; scheme/lib/srfi/%3a39/parameters.sls has it (its header names the source), but for dynamic-bind, which swaps every parameter in
;;;; and out through its one-argument call, a made one's converter at every swap, as Chez's does (scheme-ports-1223, ports-q5.chez).
;;;; SRFI 39 and R7RS restore a parameter's value without its converter: (srfi :39) and (scheme base) have the other file's.
;;;; Copyright (C) Marc Feeley 2002. All Rights Reserved.
;;;; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
;;;; documentation files (the "Software"), to deal in the Software without restriction, including without limitation
;;;; the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
;;;; and to permit persons to whom the Software is furnished to do so, subject to the conditions of the MIT license
;;;; (the full text is in LICENSE.md, "SRFI 39"), the above copyright notice and this permission notice included.
(library (si chez-parameters)
  (export make-parameter parameterize)
  (import (rnrs) (rnrs mutable-pairs))

(define make-parameter
  (lambda (init . conv)
    (let ((converter
           (if (null? conv) (lambda (x) x) (car conv))))
      (let ((global-cell
             (cons #f (converter init))))
        (letrec ((parameter
                  (lambda new-val
                    (let ((cell (dynamic-lookup parameter global-cell)))
                      (cond ((null? new-val)
                             (cdr cell))
                            ((null? (cdr new-val))
                             (set-cdr! cell (converter (car new-val))))
                            (else ; this case is needed for parameterize
                             (converter (car new-val))))))))
          (set-car! global-cell parameter)
          parameter)))))

(define-syntax parameterize
  (syntax-rules ()
    ((parameterize ((expr1 expr2) ...) body ...)
     (dynamic-bind (list expr1 ...)
                   (list expr2 ...)
                   (lambda () body ...)))))

;; scheme-ports-1223: every parameter is swapped in and out as Chez's parameterize does, on entry and on exit alike, re-entries by
;; a continuation included: every value read first, then every binding set in its order (a parameter this library made through its
;; converter, at every swap), then the values read kept for the next swap; a swap that raises leaves the bindings before it in place
;; and undoes nothing (ports-q3.chez PT1 and PT2, ports-q4.chez A to D, ports-q5.chez R1 to R3)
(define dynamic-bind
  (lambda (parameters values body)
    (let ((swap
           (lambda ()
             (let ((ts (map (lambda (parameter) (parameter)) parameters)))
               (for-each (lambda (parameter value) (parameter value)) parameters values)
               (set! values ts)))))
      (dynamic-wind swap body swap))))

(define dynamic-lookup
  (lambda (parameter global-cell)
    (or (assq parameter (dynamic-env-local-get))
        global-cell)))

(define dynamic-env-local '())

(define dynamic-env-local-get
  (lambda () dynamic-env-local))

(define dynamic-env-local-set!
  (lambda (new-env) (set! dynamic-env-local new-env)))
)
