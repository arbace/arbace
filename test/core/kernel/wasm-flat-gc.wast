;; doc/core/SPEC.md §22.19 (CR11-W48, CR11-W50): the split of a script with gc modules, the reader's probe of wasm-gc step 1 (M1).
;; A flat module that imports a gc-typed global is managed; so is one that imports from a gc module and from a flat one: its rows
;; the managed side's, and the flat module it links with refused gc-link from then on (its state shared), as for a gc module that
;; imports from a flat one. Verdicts: wasm-flat-gc.rows. The mutants gc-link-gc-only and no-gc-link each fail #9.
(module $A (memory (export "mem") 1) (func (export "peek") (result i32) (i32.load (i32.const 0))))
(register "A" $A)
(module $B (type $s (struct (field i32)))
  (global (export "g") (ref null $s) (struct.new $s (i32.const 5)))
  (func (export "mk") (result i32) (struct.get $s 0 (struct.new $s (i32.const 42)))))
(register "B" $B)
;; a flat module that imports a gc-typed global and uses none of it: managed by the split rule
(module $H (import "B" "g" (global $g (ref null any))) (func (export "one") (result i32) (i32.const 1)))
(assert_return (invoke $H "one") (i32.const 1))
;; a module that imports from the gc module and from the flat one: its write to A's memory, then A's own row
(module $C (import "B" "mk" (func $mk (result i32))) (import "A" "mem" (memory 1))
  (func (export "poke") (i32.store (i32.const 0) (call $mk))))
(invoke $C "poke")
(assert_return (invoke $A "peek") (i32.const 42))
;; a gc module that imports from the flat one: gc-link
(module $D (type $s (struct (field i32))) (import "A" "peek" (func $p (result i32)))
  (func (export "d") (result i32) (struct.get $s 0 (struct.new $s (call $p)))))
(assert_return (invoke $D "d") (i32.const 42))
