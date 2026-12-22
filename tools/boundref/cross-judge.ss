;; Judges Chez's run of cross against cross.expect by cross-table.ss (tools/boundref/run).
;;   chez --script cross-judge.ss EXPECT TABLE OUT STATUS [ERR]
;; Status 0 when every compared line is equal and the table covers each (out ...) line exactly once. With ERR (tools/boundref/run
;; passes Chez's standard error), the table accounts for all of Chez's run too (mixed-ref-cure-1222): every line of its standard
;; output, in every form, is one compared or printed entry's (a printed entry's text equal), none before the first form, and its
;; standard error is the (stderr ...) entry's lines exactly, so a line more or a glue's own error (status 255 too) fails.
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
  ;; "@form N" before a form evaluated, "@skip N" before one not evaluated (the glue's): either starts form N's lines
  (and (> (string-length l) 6) (member (substring l 0 6) '("@form " "@skip "))
       (string->number (substring l 6 (string-length l)))))
;; Chez's standard output by form: ((FORM . LINES) ...)
(define by-form
  (call-with-input-file (caddr args)
    (lambda (p)
      (let all ((form #f) (lines '()) (acc '()))
        (let ((l (get-line p))
              ;; lines before the first marker held as form 0's, which no entry names
              (close (lambda () (if (or form (pair? lines)) (cons (cons (or form 0) (reverse lines)) acc) acc))))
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

;; with ERR: every line of Chez's run accounted for by exactly one compared or printed entry, and the standard error
(when (> (length args) 4)
  (let ((printed (of 'printed table)))
    (for-each
     (lambda (fl)
       (do ((k 1 (+ k 1)) (ls (cdr fl) (cdr ls))) ((null? ls))
         (let ((c (filter (lambda (e) (and (= (caddr e) (car fl)) (= (cadddr e) k))) (of 'compared table)))
               (p (filter (lambda (e) (and (= (cadr e) (car fl)) (= (caddr e) k))) printed)))
           (cond ((not (= 1 (+ (length c) (length p))))
                  (fail "form " (car fl) " line " k ": Chez printed " (format "~s" (car ls)) ", which " (+ (length c) (length p)) " entries of the table account for, not one"))
                 ((and (pair? p) (not (equal? (cadddr (car p)) (car ls))))
                  (fail "form " (car fl) " line " k ": the table " (format "~s" (cadddr (car p))) ", Chez " (format "~s" (car ls))))))))
     by-form)
    ;; a printed entry Chez has no line for (one it has is judged above)
    (for-each (lambda (e) (unless (chez-line (cadr e) (caddr e))
                            (fail "form " (cadr e) " line " (caddr e) ": the table " (format "~s" (cadddr e)) ", Chez nothing")))
              printed)
    (let ((want (cdr (car (of 'stderr table))))
          (got (call-with-input-file (list-ref args 4)
                 (lambda (p) (let all ((acc '())) (let ((l (get-line p))) (if (eof-object? l) (reverse acc) (all (cons l acc)))))))))
      (unless (equal? want got) (fail "stderr: the table " (format "~s" want) ", Chez " (format "~s" got))))))

(printf "~a of ~a lines compared, ~a without a counterpart; status compared; ~a failed\n"
        (length (of 'compared table)) (vector-length outs) (length (of 'none table)) bad)
(exit (if (= bad 0) 0 1))
