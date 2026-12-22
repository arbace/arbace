;; CR10's Wasm fixtures (doc/core/SPEC.md §17.11, review 769b's H1): one function of twelve i32 locals and a name section that names
;; locals 0 to 3, 2 and 10, and 0 to 11. The reader holds a function's local names in a sorted map; a value that crossed CR10's pipe
;; holds them in CR6's order (10 before 2; past eight entries a hash map's), and the name section must still be written in index
;; order. bin/core-kernel attach check writes each module into .tmp/attach-check/names-K.wasm (K its ordinal) and reads it both ways.

(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\06\01\04\01\0c\7f\0b\00\1a\04\6e\61\6d\65\02\13\01\00\04\00\02\6c\30\01\02\6c\31\02\02\6c\32\03\02\6c\33")
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\06\01\04\01\0c\7f\0b\00\13\04\6e\61\6d\65\02\0c\01\00\02\02\02\6c\32\0a\03\6c\31\30")
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\06\01\04\01\0c\7f\0b\00\3c\04\6e\61\6d\65\02\35\01\00\0c\00\02\6c\30\01\02\6c\31\02\02\6c\32\03\02\6c\33\04\02\6c\34\05\02\6c\35\06\02\6c\36\07\02\6c\37\08\02\6c\38\09\02\6c\39\0a\03\6c\31\30\0b\03\6c\31\31")
