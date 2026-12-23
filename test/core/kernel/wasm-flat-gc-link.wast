;; doc/core/SPEC.md §22.19 (CR11-W50): a gc module, a managed unit, that writes the memory of a flat module the flat program
;; instantiated: its rows the managed side's, the flat module's later rows refused gc-link (its state the managed unit's too), the
;; reader's probe of wasm-gc step 1 (M2). Verdicts: wasm-flat-gc.rows. The mutant no-gc-link (the provider's rows kept) fails #5.
(module $A (memory (export "mem") 1) (func (export "peek") (result i32) (i32.load (i32.const 0))))
(register "A" $A)
(module $D (type $s (struct (field i32))) (import "A" "mem" (memory 1))
  (func (export "poke") (i32.store (i32.const 0) (struct.get $s 0 (struct.new $s (i32.const 42))))))
(invoke $D "poke")
(assert_return (invoke $A "peek") (i32.const 42))
