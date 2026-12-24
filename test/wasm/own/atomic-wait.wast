;; memory.atomic.wait32 and wait64 with one thread (doc/wasm/WAI.md, threads), which the testsuite asks with a timeout only: an equal value
;; and a negative timeout, the proposal's "never expires", is a wait nothing can end: a trap. Run by `bin/wai own`.
(module
  (memory 1 1 shared)
  (data (i32.const 8) "\07\00\00\00\00\00\00\00")
  (func (export "wait32") (param i32 i32 i64) (result i32) (memory.atomic.wait32 (local.get 0) (local.get 1) (local.get 2)))
  (func (export "wait64") (param i32 i64 i64) (result i32) (memory.atomic.wait64 (local.get 0) (local.get 1) (local.get 2)))
  (func (export "notify") (param i32 i32) (result i32) (memory.atomic.notify (local.get 0) (local.get 1))))
(assert_trap (invoke "wait32" (i32.const 8) (i32.const 7) (i64.const -1)) "endless wait with no other thread")
(assert_trap (invoke "wait64" (i32.const 8) (i64.const 7) (i64.const -1)) "endless wait with no other thread")
(assert_trap (invoke "wait32" (i32.const 8) (i32.const 7) (i64.const 0x8000000000000000)) "endless wait with no other thread")
;; a timeout expires, 0 too; another value is not waited on, whatever the timeout is
(assert_return (invoke "wait32" (i32.const 8) (i32.const 7) (i64.const 0)) (i32.const 2))
(assert_return (invoke "wait64" (i32.const 8) (i64.const 7) (i64.const 1000)) (i32.const 2))
(assert_return (invoke "wait32" (i32.const 8) (i32.const 6) (i64.const -1)) (i32.const 1))
(assert_return (invoke "wait64" (i32.const 8) (i64.const 6) (i64.const -1)) (i32.const 1))
(assert_return (invoke "notify" (i32.const 8) (i32.const 1)) (i32.const 0))
;; what is asked before the value
(assert_trap (invoke "wait32" (i32.const 9) (i32.const 7) (i64.const -1)) "unaligned atomic")
(assert_trap (invoke "wait64" (i32.const 65536) (i64.const 0) (i64.const -1)) "out of bounds memory access")
(module
  (memory 1 1)
  (func (export "wait32") (param i32 i32 i64) (result i32) (memory.atomic.wait32 (local.get 0) (local.get 1) (local.get 2))))
(assert_trap (invoke "wait32" (i32.const 1) (i32.const 0) (i64.const -1)) "expected shared memory")
