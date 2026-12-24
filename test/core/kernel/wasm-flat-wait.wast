;; memory.atomic.wait32 and wait64 with a timeout on the flat dialect (wasm-wait-timeout-1224): 2 once the time has passed, 200 ms in all, which
;; `bin/core-kernel wasm-flat --controls` requires of the script's run on each side (a floor alone: a loaded host only adds to it).
(module
  (memory 1 1 shared)
  (func (export "wait32") (param i32 i32 i64) (result i32) (memory.atomic.wait32 (local.get 0) (local.get 1) (local.get 2)))
  (func (export "wait64") (param i32 i64 i64) (result i32) (memory.atomic.wait64 (local.get 0) (local.get 1) (local.get 2))))
(assert_return (invoke "wait32" (i32.const 8) (i32.const 0) (i64.const 100000000)) (i32.const 2))
(assert_return (invoke "wait64" (i32.const 8) (i64.const 0) (i64.const 100000000)) (i32.const 2))
;; another value is not waited on: an hour's timeout
(assert_return (invoke "wait32" (i32.const 8) (i32.const 1) (i64.const 3600000000000)) (i32.const 1))
