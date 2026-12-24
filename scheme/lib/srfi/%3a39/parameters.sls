#!r6rs
;;;; [R6RS port] SRFI 39 (srfi :39 parameters) for Arbace's Scheme (si) and Chez Scheme: the reference implementation
;;;; printed in the "Implementation" section of the SRFI document (https://srfi.schemers.org/srfi-39/srfi-39.html, file
;;;; srfi-39.html of https://github.com/scheme-requests-for-implementation/srfi-39 at commit
;;;; 840e8d7e8b3bc4fbbc0cf8c78ce52dde42211702; the repository has no other reference source), taken from the page as
;;;; printed (HTML tags removed, entities decoded) and wrapped as an R6RS library; nothing else is changed but
;;;; set-car!/set-cdr! coming from (rnrs mutable-pairs), and (scheme-ports-1223) dynamic-bind swapping every parameter in
;;;; and out as Chez's parameterize does, through its one-argument call (a made one's converter at every swap).
;;;; Copyright (C) Marc Feeley 2002. All Rights Reserved.
;;;; Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
;;;; documentation files (the "Software"), to deal in the Software without restriction, including without limitation
;;;; the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
;;;; and to permit persons to whom the Software is furnished to do so, subject to the conditions of the MIT license
;;;; (the full text is in LICENSE.md, "SRFI 39"), the above copyright notice and this permission notice included.
(library (srfi :39 parameters)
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
