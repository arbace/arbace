;; scheme-reader-port-1224: a port keeps the lexical mode its text names (#!r6rs, #!chezscheme) for its later reads, and a symbol is
;; read in parts: bars inside it, escapes, and the characters that end it. The golden is Chez 10.3.0's own output.
(import (chezscheme))
(define (rd p)
  (call/cc (lambda (k)
    (with-exception-handler
      (lambda (c) (k (if (message-condition? c) (list 'refused (condition-message c) (remp port? (condition-irritants c))) c)))
      (lambda () (let ([x (read p)]) (if (symbol? x) (symbol->string x) x)))))))
(define (reads s n)
  (write s) (display " =>")
  (let ([p (open-input-string s)])
    (do ([i 0 (+ i 1)]) ((= i n)) (display " ") (write (rd p))))
  (newline))
(for-each (lambda (s) (reads s 2))
  '("|a b| c" "a|b c|d e" "|a|b c" "|a||b| c" "a||b c" "||1 c" "(a|b)c|d) e" "a|b\n c| d" "a\\x41;b c" "a|b\\x41;c|d e" "a\\|b c"
    "a|b" "a\\xZ b" "a'b" "a`b c" "a,b c" "a,@b c" "->'b c" "1'b c" "a|b'c|'d" "a;b\n c" "a[b] c" "#!fold-case A|B| C" "a.b c" "a@b c"
    "->a|b c|d e" "...|x| y" "..|x| y" "->A|B| c" "->A\\bC d" "+a\\ b|c d|e f" "1\\ b c" "1+\\ b c" "-1\\|b c" "+|a b" "1|a| b" "+inf.0|a| b" "a#t c"
    "#!fold-case \\A b" "#!fold-case A\\(B c" "#!fold-case A\\x42;\\c d" "#!fold-case A\\x42;C d" "#!fold-case ->A|B| c" "#!fold-case +A\\B C"))
(for-each (lambda (s) (reads s 1)) '("#!r6rs |a b|" "#!r6rs #&1" "#!r6rs {"))
(reads "|a b| #!r6rs (a) |b" 3)
(reads "#!r6rs a #!chezscheme |a b| #!r6rs |" 3)
