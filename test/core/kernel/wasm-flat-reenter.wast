;; review of wasm-flat-1222: a module's memory grown while one of its functions is suspended in a call of an imported function
;; (the import re-enters the module through a table). Wasm 3.0 §4.4.7 memory.grow, §4.4.9 call_indirect: the later accesses of
;; the suspended function see the grown memory. A script of bin/core-kernel wasm-flat --controls (wasm-flat-controls.txt names its
;; rows reenter#K); A2 last, for a lowering with the fault ends the program there (a store into the freed mapping).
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

;; what else a function has from before the call: a global, a load, memory.size and a table's size on the stack keep the values
;; they had; read after it they are the new ones; a table that has moved is read where it is. Then the depth: a round is two
;; frames, B2's and C's, so wai's 20000 (go/arbace/wai's MaxDepth) take 9000 rounds and not 15000
(module $B2
  (type $v (func))
  (table (export "tab") 4 funcref)
  (func (export "h") (param i32) (call_indirect (type $v) (local.get 0))))
(register "B2" $B2)
(module $C
  (type $v (func))
  (type $r (func (result i32)))
  (import "B2" "h" (func $h (param i32)))
  (import "B2" "tab" (table 4 funcref))
  (memory 1)
  (global $n (mut i32) (i32.const 1))
  (table $own 1 funcref)
  (elem (table 0) (i32.const 0) func $grow $write $growtab $again)
  (elem declare func $nine)
  (func $nine (type $r) (i32.const 9))
  (func $grow (drop (memory.grow (i32.const 1))))
  (func $write (global.set $n (i32.const 2)) (i32.store (i32.const 8) (i32.const 4)))
  (func $growtab (drop (table.grow $own (ref.func $nine) (i32.const 3))))
  (func $again
    (if (global.get $n) (then (global.set $n (i32.sub (global.get $n) (i32.const 1))) (call $h (i32.const 3)))))
  (func (export "values") (result i32 i32 i32 i32)
    (global.get $n) (i32.load (i32.const 8)) (call $h (i32.const 1)) (global.get $n) (i32.load (i32.const 8)))
  (func (export "pages") (result i32 i32) (memory.size) (call $h (i32.const 0)) (memory.size))
  (func (export "tables") (result i32 i32 i32)
    (table.size $own) (call $h (i32.const 2)) (table.size $own) (call_indirect $own (type $r) (i32.const 3)))
  (func (export "rounds") (param i32) (result i32) (global.set $n (local.get 0)) (call $again) (global.get $n)))
(assert_return (invoke $C "values") (i32.const 1) (i32.const 0) (i32.const 2) (i32.const 4))
(assert_return (invoke $C "pages") (i32.const 1) (i32.const 2))
(assert_return (invoke $C "tables") (i32.const 1) (i32.const 4) (i32.const 9))
(assert_return (invoke $C "rounds" (i32.const 9000)) (i32.const 0))
(assert_exhaustion (invoke $C "rounds" (i32.const 15000)) "call stack exhausted")

;; A2: the allocator's first storage (17 pages), which the growth leaves behind: the store after the call must reach the new memory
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
