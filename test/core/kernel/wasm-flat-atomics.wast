;; Arbace's own script for the threads proposal's atomics on the flat dialect (doc/core/SPEC.md §22.17): what the testsuite does
;; not reach of the lowering (an offset's part in the alignment, the alignment before the bounds, cmpxchg's expected value taken at
;; its size, wait and notify with one thread), and a row for each mutant. A script of bin/core-kernel wasm-flat --controls: its
;; rows are atomics#K of wasm-flat-controls.txt.

(module
  (memory 1 1 shared)
  (func (export "init") (param i64) (i64.store (i32.const 0) (local.get 0)))
  (func (export "load") (param i32) (result i32) (i32.atomic.load (local.get 0)))
  (func (export "load64") (param i32) (result i64) (i64.atomic.load (local.get 0)))
  (func (export "load_off") (param i32) (result i32) (i32.atomic.load offset=2 (local.get 0)))
  (func (export "add16") (param i32 i32) (result i32) (i32.atomic.rmw16.add_u (local.get 0) (local.get 1)))
  (func (export "cas8") (param i32 i32 i32) (result i32) (i32.atomic.rmw8.cmpxchg_u (local.get 0) (local.get 1) (local.get 2)))
  (func (export "cas32") (param i32 i64 i64) (result i64) (i64.atomic.rmw32.cmpxchg_u (local.get 0) (local.get 1) (local.get 2)))
  (func (export "wait32") (param i32 i32) (result i32) (memory.atomic.wait32 (local.get 0) (local.get 1) (i64.const 0)))
  (func (export "notify") (param i32) (result i32) (memory.atomic.notify (local.get 0) (i32.const 1)))
  (func (export "fence") (atomic.fence)))
(invoke "init" (i64.const 0x1111111111111111))
;; a sub-word rmw: the old value, the new one wrapped to its 16 bits
(assert_return (invoke "add16" (i32.const 2) (i32.const 0xffff)) (i32.const 0x1111))
(assert_return (invoke "load64" (i32.const 0)) (i64.const 0x1111111111101111))
;; cmpxchg: a value not the one expected stores nothing (the mutant cas-always stores it)
(assert_return (invoke "cas8" (i32.const 0) (i32.const 0x22) (i32.const 0x33)) (i32.const 0x11))
(assert_return (invoke "load64" (i32.const 0)) (i64.const 0x1111111111101111))
;; the expected value and the new one taken at the access's size
(assert_return (invoke "cas8" (i32.const 0) (i32.const 0x711) (i32.const 0x4242)) (i32.const 0x11))
(assert_return (invoke "load64" (i32.const 0)) (i64.const 0x1111111111101142))
(assert_return (invoke "cas32" (i32.const 4) (i64.const 0xffffffff11111111) (i64.const 0xcabba6e5)) (i64.const 0x11111111))
(assert_return (invoke "load64" (i32.const 0)) (i64.const 0xcabba6e511101142))
;; the alignment is the effective address's, the offset in it, and comes before the bounds
(assert_return (invoke "load_off" (i32.const 2)) (i32.const 0xcabba6e5))
(assert_trap (invoke "load_off" (i32.const 0)) "unaligned atomic")
(assert_trap (invoke "load" (i32.const 1)) "unaligned atomic")
(assert_trap (invoke "load" (i32.const 65535)) "unaligned atomic")
(assert_trap (invoke "add16" (i32.const 65535) (i32.const 1)) "unaligned atomic")
(assert_trap (invoke "load" (i32.const 65536)) "out of bounds memory access")
;; one thread: wait gives 1 for a value not the one expected, 2 (timed out) for it; notify wakes none
(assert_return (invoke "wait32" (i32.const 0) (i32.const 0)) (i32.const 1))
(assert_return (invoke "wait32" (i32.const 4) (i32.const 0xcabba6e5)) (i32.const 2))
(assert_trap (invoke "wait32" (i32.const 1) (i32.const 0)) "unaligned atomic")
(assert_return (invoke "notify" (i32.const 0)) (i32.const 0))
(assert_trap (invoke "notify" (i32.const 2)) "unaligned atomic")
(assert_return (invoke "fence"))
;; a memory that is not shared: its atomic accesses as a shared one's, wait a trap
(module
  (memory 1)
  (func (export "wait") (result i32) (memory.atomic.wait32 (i32.const 0) (i32.const 0) (i64.const 0)))
  (func (export "load") (param i32) (result i32) (i32.atomic.load (local.get 0))))
(assert_trap (invoke "wait") "expected shared memory")
(assert_return (invoke "load" (i32.const 0)) (i32.const 0))
(assert_trap (invoke "load" (i32.const 3)) "unaligned atomic")
;; a timeout below 0 waits for ever, and no other thread can wake it: a trap by name, not 2, timed out (mach-silent-1224; wai's words too). Only
;; when the value is the one expected; one past every clock's end is not below 0, and 2 as any other
(module
  (memory 1 1 shared)
  (func (export "wait32") (param i32 i32 i64) (result i32) (memory.atomic.wait32 (local.get 0) (local.get 1) (local.get 2)))
  (func (export "wait64") (param i32 i64 i64) (result i32) (memory.atomic.wait64 (local.get 0) (local.get 1) (local.get 2)))
  (func (export "forever") (result i32) (memory.atomic.wait32 (i32.const 0) (i32.const 0) (i64.const -1))))
(assert_return (invoke "wait32" (i32.const 0) (i32.const 1) (i64.const -1)) (i32.const 1))
(assert_trap (invoke "wait32" (i32.const 0) (i32.const 0) (i64.const -1)) "endless wait with no other thread")
(assert_return (invoke "wait32" (i32.const 0) (i32.const 0) (i64.const 0x7fffffffffffffff)) (i32.const 2))
(assert_return (invoke "wait64" (i32.const 8) (i64.const 0x100000000) (i64.const -1)) (i32.const 1))
(assert_trap (invoke "wait64" (i32.const 8) (i64.const 0) (i64.const 0x8000000000000000)) "endless wait with no other thread")
(assert_trap (invoke "forever") "endless wait with no other thread")
