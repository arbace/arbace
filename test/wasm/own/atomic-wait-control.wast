;; The control of atomic-wait.wast: each assertion is what wai answered before (an endless wait timed out at once), and must fail.
(module
  (memory 1 1 shared)
  (func (export "wait32") (param i64) (result i32) (memory.atomic.wait32 (i32.const 0) (i32.const 0) (local.get 0)))
  (func (export "wait64") (param i64) (result i32) (memory.atomic.wait64 (i32.const 0) (i64.const 0) (local.get 0))))
(assert_return (invoke "wait32" (i64.const -1)) (i32.const 2))
(assert_return (invoke "wait64" (i64.const -1)) (i32.const 2))
