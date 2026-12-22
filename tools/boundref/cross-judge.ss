;; Judges Chez's run of cross against cross.expect by cross-table.ss (tools/boundref/run).
;;   chez --script cross-judge.ss EXPECT TABLE OUT STATUS
;; Status 0 when every compared line is equal and the table covers each (out ...) line exactly once.
(import (chezscheme))

(define args (command-line-arguments))
(define (read-file f)
  (call-with-input-file f
    (lambda (p)
      (let all ((acc '()))
        (let ((x (read p)))
          (if (eof-object? x) (reverse acc) (all (cons x acc))))))))
(define (of tag l) (filter (lambda (x) (eq? (car x) tag)) l))

(define expect (read-file (car args)))
(define table (read-file (cadr args)))
(define status (string->number (cadddr args)))
(define outs (list->vector (map cadr (of 'out expect))))

(define (marker l)
  (and (> (string-length l) 6) (string=? (substring l 0 6) "@form ")
       (string->number (substring l 6 (string-length l)))))
;; Chez's standard output by form: ((FORM . LINES) ...)
(define by-form
  (call-with-input-file (caddr args)
    (lambda (p)
      (let all ((form #f) (lines '()) (acc '()))
        (let ((l (get-line p))
              (close (lambda () (if form (cons (cons form (reverse lines)) acc) acc))))
          (cond ((eof-object? l) (close))
                ((marker l) => (lambda (n) (all n '() (close))))
                (else (all form (cons l lines) acc))))))))
(define (chez-line form k)
  (let ((e (assv form by-form)))
    (and e (<= k (length (cdr e))) (list-ref (cdr e) (- k 1)))))

(define bad 0)
(define (fail . xs) (set! bad (+ bad 1)) (printf "FAIL ") (for-each display xs) (newline))

(define entries (append (of 'compared table) (of 'none table)))
(do ((n 1 (+ n 1))) ((> n (vector-length outs)))
  (unless (= 1 (length (filter (lambda (e) (= (cadr e) n)) entries)))
    (fail "line " n " of the expectation has not exactly one entry in the table: " (vector-ref outs (- n 1)))))
(for-each
 (lambda (e)
   (let ((n (cadr e)))
     (cond ((> n (vector-length outs)) (fail "the table names line " n ", the expectation has " (vector-length outs)))
           ((eq? (car e) 'compared)
            (let ((want (vector-ref outs (- n 1))) (got (chez-line (caddr e) (cadddr e))))
              (unless (equal? want got)
                (fail "line " n ": the expectation " (format "~s" want) ", Chez " (if got (format "~s" got) "nothing")))))
           (else (printf "none  ~a: ~a\n" n (caddr e))))))
 entries)
(let ((want (cadr (car (of 'status expect)))))
  (when (eq? (cadr (car (of 'status table))) 'compared)
    (unless (eqv? want status) (fail "status: the expectation " want ", Chez " status))))

(printf "~a of ~a lines compared, ~a without a counterpart; status compared; ~a failed\n"
        (length (of 'compared table)) (vector-length outs) (length (of 'none table)) bad)
(exit (if (= bad 0) 0 1))
