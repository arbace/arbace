;; review of wasm-flat-1222: a module's memory grown while one of its functions is suspended in a call of an imported function
;; (the import re-enters the module through a table). Wasm 3.0 §4.4.7 memory.grow, §4.4.9 call_indirect: the later accesses of
;; the suspended function see the grown memory. bin/core-kernel wasm-flat --only LIST --native, LIST naming this file; A2 last,
;; for on wasm-flat-1222 (a41853c3b) it ends the program (a store into the freed mapping).
(module $B
  (type $v (func))
  (table (export "tab") 2 funcref)
  (func (export "h") (call_indirect (type $v) (i32.const 0)))
  (func (export "h1") (call_indirect (type $v) (i32.const 1))))
(register "B" $B)

;; A: a static first storage (1 page): after the call, an access past the first page is in bounds
(module $A
  (type $v (func))
  (import "B" "h" (func $h))
  (import "B" "tab" (table 2 funcref))
  (memory 1)
  (elem (table 0) (i32.const 0) func $grow)
  (func $grow (drop (memory.grow (i32.const 1))))
  (func (export "g") (result i32)
    (call $h)
    (i32.store (i32.const 70000) (i32.const 42))
    (i32.load (i32.const 70000)))
  (func (export "size") (result i32) (memory.size)))
(assert_return (invoke $A "g") (i32.const 42))
(assert_return (invoke $A "size") (i32.const 2))

;; the control: the same re-entry, the memory exported (the lowering then re-reads the window after the imported call)
(module $A3
  (type $v (func))
  (import "B" "h" (func $h))
  (import "B" "tab" (table 1 funcref))
  (memory (export "mem") 1)
  (elem (table 0) (i32.const 0) func $grow)
  (func $grow (drop (memory.grow (i32.const 1))))
  (func (export "g") (result i32)
    (call $h)
    (i32.store (i32.const 70000) (i32.const 42))
    (i32.load (i32.const 70000))))
(assert_return (invoke $A3 "g") (i32.const 42))

;; A2: the allocator's first storage (17 pages), which the growth frees: the store after the call must reach the new memory
(module $A2
  (type $v (func))
  (import "B" "h1" (func $h))
  (import "B" "tab" (table 2 funcref))
  (memory 17)
  (elem (table 0) (i32.const 1) func $grow)
  (func $grow (drop (memory.grow (i32.const 1))))
  (func (export "g") (call $h) (i32.store (i32.const 8) (i32.const 42)))
  (func (export "peek") (result i32) (i32.load (i32.const 8))))
(assert_return (invoke $A2 "g"))
(assert_return (invoke $A2 "peek") (i32.const 42))
