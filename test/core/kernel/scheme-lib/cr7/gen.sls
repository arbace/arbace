;; CR7's sample library (doc/core/SPEC.md §19.6): a generator on call/cc, its state in cells
(library (cr7 gen)
  (export make-gen count)
  (import (rnrs))
  (define counter 0)
  (define (count) counter)
  (define (make-gen lst)
    (define return #f)
    (define resume #f)
    (lambda ()
      (call/cc
        (lambda (r)
          (set! return r)
          (if resume
              (resume #f)
              (begin
                (for-each (lambda (x) (set! counter (+ counter 1)) (call/cc (lambda (k) (set! resume k) (return x)))) lst)
                (set! resume (lambda (v) (return 'done)))
                (return 'done))))))))
