;;;; (scheme): Chez's name for its own system library, the same bindings as (chezscheme) (SMR7: 8.ms's libraries import it).
;;;; Generated from scheme/lib/chezscheme.sls's export list by tools/scheme/gen-scheme-sls.sps (doc/scheme/MATURITY-REVIEW.md,
;;;; "As built: SMR7"); regenerate it when that list changes (the row si/scheme-exports checks it).
(library (scheme)
  (export
    &assertion &condition &error &i/o &i/o-decoding &i/o-encoding &i/o-file-already-exists &i/o-file-does-not-exist
    &i/o-file-is-read-only &i/o-file-protection &i/o-filename &i/o-invalid-position &i/o-port &i/o-read &i/o-write
    &implementation-restriction &irritants &lexical &message &no-infinities &no-nans &non-continuable &serious &syntax &undefined
    &violation &warning &who * + - ... / < <= = => > >= _ abs acos and angle append apply asin assert assertion-violation
    assertion-violation? assoc assp assq assv atan begin binary-port? bitwise-and bitwise-arithmetic-shift
    bitwise-arithmetic-shift-left bitwise-arithmetic-shift-right bitwise-bit-count bitwise-bit-field bitwise-bit-set?
    bitwise-copy-bit bitwise-copy-bit-field bitwise-first-bit-set bitwise-if bitwise-ior bitwise-length bitwise-not
    bitwise-reverse-bit-field bitwise-rotate-bit-field bitwise-xor boolean=? boolean? bound-identifier=? buffer-mode buffer-mode?
    bytevector->sint-list bytevector->string bytevector->u8-list bytevector->uint-list bytevector-copy bytevector-copy!
    bytevector-fill! bytevector-ieee-double-native-ref bytevector-ieee-double-native-set! bytevector-ieee-double-ref
    bytevector-ieee-double-set! bytevector-ieee-single-native-ref bytevector-ieee-single-native-set! bytevector-ieee-single-ref
    bytevector-ieee-single-set! bytevector-length bytevector-s16-native-ref bytevector-s16-native-set! bytevector-s16-ref
    bytevector-s16-set! bytevector-s32-native-ref bytevector-s32-native-set! bytevector-s32-ref bytevector-s32-set!
    bytevector-s64-native-ref bytevector-s64-native-set! bytevector-s64-ref bytevector-s64-set! bytevector-s8-ref
    bytevector-s8-set! bytevector-sint-ref bytevector-sint-set! bytevector-u16-native-ref bytevector-u16-native-set!
    bytevector-u16-ref bytevector-u16-set! bytevector-u32-native-ref bytevector-u32-native-set! bytevector-u32-ref
    bytevector-u32-set! bytevector-u64-native-ref bytevector-u64-native-set! bytevector-u64-ref bytevector-u64-set!
    bytevector-u8-ref bytevector-u8-set! bytevector-uint-ref bytevector-uint-set! bytevector=? bytevector? caaaar caaadr caaar
    caadar caaddr caadr caar cadaar cadadr cadar caddar cadddr caddr cadr call-with-bytevector-output-port
    call-with-current-continuation call-with-input-file call-with-output-file call-with-port call-with-string-output-port
    call-with-values call/cc car case case-lambda cdaaar cdaadr cdaar cdadar cdaddr cdadr cdar cddaar cddadr cddar cdddar cddddr
    cdddr cddr cdr ceiling char->integer char-alphabetic? char-ci<=? char-ci<? char-ci=? char-ci>=? char-ci>? char-downcase
    char-foldcase char-general-category char-lower-case? char-numeric? char-title-case? char-titlecase char-upcase
    char-upper-case? char-whitespace? char<=? char<? char=? char>=? char>? char? close-input-port close-output-port close-port
    command-line complex? cond condition condition-accessor condition-irritants condition-message condition-predicate
    condition-who condition? cons cons* cos current-error-port current-input-port current-output-port datum->syntax define
    define-condition-type define-enumeration define-record-type define-syntax delay delete-file denominator display div
    div-and-mod div0 div0-and-mod0 do dynamic-wind else endianness enum-set->list enum-set-complement enum-set-constructor
    enum-set-difference enum-set-indexer enum-set-intersection enum-set-member? enum-set-projection enum-set-subset?
    enum-set-union enum-set-universe enum-set=? environment eof-object eof-object? eol-style eq? equal-hash equal? eqv? error
    error-handling-mode error? eval even? exact exact->inexact exact-integer-sqrt exact? exists exit exp expt fields file-exists?
    file-options filter find finite? fixnum->flonum fixnum-width fixnum? fl* fl+ fl- fl/ fl<=? fl<? fl=? fl>=? fl>? flabs flacos
    flasin flatan flceiling flcos fldenominator fldiv fldiv-and-mod fldiv0 fldiv0-and-mod0 fleven? flexp flexpt flfinite? flfloor
    flinfinite? flinteger? fllog flmax flmin flmod flmod0 flnan? flnegative? flnumerator flodd? flonum? floor flpositive? flround
    flsin flsqrt fltan fltruncate flush-output-port flzero? fold-left fold-right for-all for-each force free-identifier=? fx*
    fx*/carry fx+ fx+/carry fx- fx-/carry fx<=? fx<? fx=? fx>=? fx>? fxand fxarithmetic-shift fxarithmetic-shift-left
    fxarithmetic-shift-right fxbit-count fxbit-field fxbit-set? fxcopy-bit fxcopy-bit-field fxdiv fxdiv-and-mod fxdiv0
    fxdiv0-and-mod0 fxeven? fxfirst-bit-set fxif fxior fxlength fxmax fxmin fxmod fxmod0 fxnegative? fxnot fxodd? fxpositive?
    fxreverse-bit-field fxrotate-bit-field fxxor fxzero? gcd generate-temporaries get-bytevector-all get-bytevector-n
    get-bytevector-n! get-bytevector-some get-char get-datum get-line get-string-all get-string-n get-string-n! get-u8
    greatest-fixnum guard hashtable-clear! hashtable-contains? hashtable-copy hashtable-delete! hashtable-entries
    hashtable-equivalence-function hashtable-hash-function hashtable-keys hashtable-mutable? hashtable-ref hashtable-set!
    hashtable-size hashtable-update! hashtable? i/o-decoding-error? i/o-encoding-error-char i/o-encoding-error? i/o-error-filename
    i/o-error-port i/o-error-position i/o-error? i/o-file-already-exists-error? i/o-file-does-not-exist-error?
    i/o-file-is-read-only-error? i/o-file-protection-error? i/o-filename-error? i/o-invalid-position-error? i/o-port-error?
    i/o-read-error? i/o-write-error? identifier-syntax identifier? if imag-part immutable implementation-restriction-violation?
    inexact inexact->exact inexact? infinite? input-port? integer->char integer-valued? integer? irritants-condition? lambda
    latin-1-codec lcm least-fixnum length let let* let*-values let-syntax let-values letrec letrec* letrec-syntax
    lexical-violation? list list->string list->vector list-ref list-sort list-tail list? log lookahead-char lookahead-u8 magnitude
    make-assertion-violation make-bytevector make-custom-binary-input-port make-custom-binary-input/output-port
    make-custom-binary-output-port make-custom-textual-input-port make-custom-textual-input/output-port
    make-custom-textual-output-port make-enumeration make-eq-hashtable make-eqv-hashtable make-error make-hashtable
    make-i/o-decoding-error make-i/o-encoding-error make-i/o-error make-i/o-file-already-exists-error
    make-i/o-file-does-not-exist-error make-i/o-file-is-read-only-error make-i/o-file-protection-error make-i/o-filename-error
    make-i/o-invalid-position-error make-i/o-port-error make-i/o-read-error make-i/o-write-error
    make-implementation-restriction-violation make-irritants-condition make-lexical-violation make-message-condition
    make-no-infinities-violation make-no-nans-violation make-non-continuable-violation make-polar
    make-record-constructor-descriptor make-record-type-descriptor make-rectangular make-serious-condition make-string
    make-syntax-violation make-transcoder make-undefined-violation make-variable-transformer make-vector make-violation
    make-warning make-who-condition map max member memp memq memv message-condition? min mod mod0 modulo mutable nan?
    native-endianness native-eol-style native-transcoder negative? newline no-infinities-violation? no-nans-violation?
    non-continuable-violation? nongenerative not null-environment null? number->string number? numerator odd? opaque
    open-bytevector-input-port open-bytevector-output-port open-file-input-port open-file-input/output-port open-file-output-port
    open-input-file open-output-file open-string-input-port open-string-output-port or output-port-buffer-mode output-port? pair?
    parent parent-rtd partition peek-char port-eof? port-has-port-position? port-has-set-port-position!? port-position
    port-transcoder port? positive? procedure? protocol put-bytevector put-char put-datum put-string put-u8 quasiquote quasisyntax
    quote quotient raise raise-continuable rational-valued? rational? rationalize read read-char real->flonum real-part
    real-valued? real? record-accessor record-constructor record-constructor-descriptor record-field-mutable? record-mutator
    record-predicate record-rtd record-type-descriptor record-type-descriptor? record-type-field-names record-type-generative?
    record-type-name record-type-opaque? record-type-parent record-type-sealed? record-type-uid record? remainder remove remp remq
    remv reverse round scheme-report-environment sealed serious-condition? set! set-car! set-cdr! set-port-position!
    simple-conditions sin sint-list->bytevector sqrt standard-error-port standard-input-port standard-output-port string
    string->bytevector string->list string->number string->symbol string->utf16 string->utf32 string->utf8 string-append
    string-ci-hash string-ci<=? string-ci<? string-ci=? string-ci>=? string-ci>? string-copy string-downcase string-fill!
    string-foldcase string-for-each string-hash string-length string-normalize-nfc string-normalize-nfd string-normalize-nfkc
    string-normalize-nfkd string-ref string-set! string-titlecase string-upcase string<=? string<? string=? string>=? string>?
    string? substring symbol->string symbol-hash symbol=? symbol? syntax syntax->datum syntax-case syntax-rules syntax-violation
    syntax-violation-form syntax-violation-subform syntax-violation? tan textual-port? transcoded-port transcoder-codec
    transcoder-eol-style transcoder-error-handling-mode truncate u8-list->bytevector uint-list->bytevector undefined-violation?
    unless unquote unquote-splicing unsyntax unsyntax-splicing utf-16-codec utf-8-codec utf16->string utf32->string utf8->string
    values vector vector->list vector-fill! vector-for-each vector-length vector-map vector-ref vector-set! vector-sort
    vector-sort! vector? violation? warning? when who-condition? with-exception-handler with-input-from-file with-output-to-file
    with-syntax write write-char zero? fx= fx< fx> fx<= fx>= fl= fl< fl> fl<= fl>= fx1+ fx1- 1+ 1- add1 sub1 void iota list-head
    last-pair sort sort! merge list* make-list errorf warningf with-output-to-string open-input-string open-output-string
    get-output-string bytevector ash logand logor logxor lognot random nonnegative? nonpositive? gensym rec printf fprintf format
    pretty-print andmap ormap most-positive-fixnum most-negative-fixnum eq-hashtable? fxsra fxsll fxsrl fxlogand fxlogor fxlogxor
    fxlognot fxquotient fxremainder fxmodulo fxabs integer-length bignum? ratnum? box unbox set-box! box? append! reverse!
    list-copy fluid-let module import real-time cpu-time make-parameter parameterize atom? exact-nonnegative-integer? char-
    string-truncate! bytevector-truncate! get-string-some! get-bytevector-some! display-condition enumerate fxnonnegative?
    fxnonpositive? subst substq substv subst! substq! substv! remq! remv! remove! call/1cc exclusive-cond define-values
    interaction-environment transcoder? unget-u8 unget-char port-has-port-length? port-has-set-port-length!?
    port-has-port-nonblocking?? port-has-set-port-nonblocking!? fresh-line port-length set-port-length! port-nonblocking?
    set-port-nonblocking! port-closed? machine-type threaded? -1+ logior logtest logbit? logbit1 logbit0 isqrt flonum->fixnum
    fx+/wraparound fx-/wraparound fx*/wraparound fxsll/wraparound fxlogior fxlogtest fxlogbit? fxlogbit1 fxlogbit0 flnonpositive?
    flnonnegative? conjugate magnitude-squared sinh cosh tanh asinh acosh atanh hashtable-values hashtable-cells $hashtable-cells
    weak-cons ephemeron-cons weak-pair? ephemeron-pair? fxpopcount fxpopcount16 fxpopcount32 make-weak-eq-hashtable
    make-weak-eqv-hashtable make-ephemeron-eq-hashtable make-ephemeron-eqv-hashtable make-weak-hashtable make-ephemeron-hashtable
    hashtable-weak? hashtable-ephemeron? eq-hashtable-ref eq-hashtable-set! eq-hashtable-contains? eq-hashtable-delete!
    eq-hashtable-update! eq-hashtable-weak? eq-hashtable-ephemeron? putprop getprop remprop merge! format-condition?
    make-format-condition assertion-violationf immutable-string? mutable-string? immutable-vector? mutable-vector?
    immutable-bytevector? mutable-bytevector? string->immutable-string vector->immutable-vector bytevector->immutable-bytevector
    string-append-immutable immutable-vector immutable-vector-copy vector-copy vector-append immutable-vector-append
    vector-set/copy immutable-vector-set/copy vector-set-fixnum! string-copy! substring-fill! bytevector->s8-list
    s8-list->bytevector bytevector-s24-ref bytevector-u24-ref bytevector-s40-ref bytevector-u40-ref bytevector-s48-ref
    bytevector-u48-ref bytevector-s56-ref bytevector-u56-ref bytevector-s24-set! bytevector-u24-set! bytevector-s40-set!
    bytevector-u40-set! bytevector-s48-set! bytevector-u48-set! bytevector-s56-set! bytevector-u56-set! fxvector flvector
    make-fxvector make-flvector fxvector? flvector? list->fxvector list->flvector fxvector-length flvector-length fxvector-ref
    flvector-ref fxvector-set! flvector-set! fxvector->list flvector->list fxvector-copy flvector-copy fxvector-fill!
    flvector-fill! top-level-bound? top-level-value set-top-level-value! define-top-level-value scheme-environment load
    console-output-port console-input-port console-error-port trace-output-port with-input-from-string char-ready?
    directory-separator directory-separator? timer-interrupt-handler keyboard-interrupt-handler collect collect-request-handler
    collect-maximum-generation collect-trip-bytes collect-generation-radix collect-notify bytes-allocated disable-interrupts
    enable-interrupts optimize-level debug-level enable-unsafe-application enable-unsafe-variable-reference enable-type-recovery
    print-radix print-gensym print-length print-level print-brackets print-vector-length make-record-type define-record
    type-descriptor csv7:record-field-accessor csv7:record-field-mutator csv7:record-field-mutable? csv7:record-type-field-names
    csv7:record-type-field-decls csv7:record-field-accessible? csv7:record-type-descriptor csv7:record-type-name
    csv7:record-type-symbol $record-type-descriptor $record-type-field-names cflonum? cfl+ cfl- cfl* cfl/ cfl= cfl-real-part
    cfl-imag-part cfl-conjugate cfl-magnitude-squared fl-make-rectangular gensym? enable-cp0 run-cp0 $suppress-primitive-inlining
    internal-defines-as-letrec* generate-inspector-information generate-procedure-source-information generate-interrupt-trap
    $enable-check-prelex-flags cp0-effort-limit cp0-score-limit cp0-outer-unroll-limit undefined-variable-warnings
    commonization-level enable-arithmetic-left-associative enable-error-source-expression compile-interpret-simple car-cas!
    cdr-cas! vector-cas! list-assuming-immutable? vector-copy! fxvector-copy! flvector-copy! $quotient-remainder subset-mode
    expt-mod with-interrupts-disabled critical-section $fxu< flsingle flbit-field random-seed current-eval case-sensitive
    gensym-count gensym-prefix pretty-line-length pretty-one-line-limit pretty-initial-indent pretty-standard-indent
    pretty-maximum-lines eval-syntax-expanders-when collect-maximum-generation-threshold-factor file-position file-length
    clear-input-port clear-output-port datum syntax->list syntax->vector $string-ref-check? $vector-ref-check?
    $fxvector-ref-check? $flvector-ref-check? $bytevector-ref-check? current-directory source-directories library-directories
    command-line-arguments reset-handler abort-handler import-notify)
  (import (chezscheme)))
