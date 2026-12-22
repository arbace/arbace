;; The Chez half of the glue of the independent reference of test/core/bound/cross (tools/boundref/run; doc/core/SPEC.md §20.12,
;; CR8-M7 (c)): cross.scm's forms, unchanged, evaluated one by one on Chez, the C side (cross.c, compiled by gcc, with
;; cross-glue.c) joined by foreign-procedure and foreign-callable. Each adaptation carries its reason. No refusal is imitated:
;; what the boundary would refuse, Chez is left to do as Chez does.
;;   chez --script cross-glue.ss SHARED-OBJECT PROGRAM SKIP...
;; Standard output: before each form "@form N" (or "@skip N"), then what the form printed.
(import (chezscheme))

(define args (command-line-arguments))
(load-shared-object (car args))

;; the program writes every primitive (primitive NAME), si's core form; in Chez the name alone is the primitive
(define-syntax primitive (syntax-rules () ((_ name) name)))

;; the imports: C's functions under their names (long and the pointer struct acc *, which Chez holds as an exact integer)
(define c_acc_new (foreign-procedure "c_acc_new" (long) void*))
(define c_acc_add (foreign-procedure "c_acc_add" (void* long) long))
(define c_acc_report (foreign-procedure "c_acc_report" (void*) long))
(define c_acc_total (foreign-procedure "c_acc_total" (void*) long))
(define c_jump_local (foreign-procedure "c_jump_local" (long) long))
(define c_bail (foreign-procedure "c_bail" (long) long))
;; the own handle's drop is, by the boundary unit, c_acc_free
(define drop_acc (foreign-procedure "c_acc_free" (void*) void))
;; a Scheme procedure has no C address: C is lent a number, the procedure held in this table (cross.c only passes it back)
(define procs (make-eqv-hashtable))
(define (lend p)
  (let ((id (+ 1 (hashtable-size procs))))
    (hashtable-set! procs id p)
    id))
(define c_map_sum
  (let ((raw (foreign-procedure "c_map_sum" (long long) long)))
    (lambda (p n) (raw (lend p) n))))
(define c_try
  (let ((raw (foreign-procedure "c_try" (long long) long)))
    (lambda (p x) (raw (lend p) x))))

;; the exports: the program's globals of their names, looked up at each call (CR8-M6 (a): cross.scm sets scm_report again)
(define apply1-code (foreign-callable (lambda (id x) (scm_apply1 (hashtable-ref procs id #f) x)) (long long) long))
(define report-code (foreign-callable (lambda (a) (scm_report a)) (long) long))
(lock-object apply1-code) ; C holds their addresses, which the collector must not move
(lock-object report-code)
((foreign-procedure "glue_exports" (void* void*) void)
 (foreign-callable-entry-point apply1-code) (foreign-callable-entry-point report-code))

(define forms
  (call-with-input-file (cadr args)
    (lambda (p)
      (let read-all ((acc '()))
        (let ((x (read p)))
          (if (eof-object? x) (reverse acc) (read-all (cons x acc))))))))
;; SKIP names an import: a form calling it (a define of it aside) is not evaluated, the table saying why
(define skips (map string->symbol (cddr args)))
(define (mentions? x)
  (cond ((pair? x) (or (mentions? (car x)) (mentions? (cdr x))))
        (else (and (memq x skips) #t))))

;; a named let over an immutable list: a continuation re-entered resumes after its own form, as in the whole program
(let loop ((fs forms) (i 1))
  (unless (null? fs)
    (let ((skip (and (mentions? (car fs)) (not (eq? (car (car fs)) 'define)))))
      (printf "@~a ~a\n" (if skip "skip" "form") i)
      (flush-output-port (current-output-port))
      (unless skip (eval (car fs) (interaction-environment))))
    (loop (cdr fs) (+ i 1))))
