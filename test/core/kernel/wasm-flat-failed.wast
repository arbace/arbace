;; Arbace's own script for Wasm on the flat dialect (doc/core/SPEC.md §22.10; bin/core-kernel wasm-flat --failed): a module that
;; fails to instantiate, outside any assertion. No row is run against it: each of its rows fails by name, and so does a module
;; that imports from it; what its start function wrote before the trap stays, and the other modules' rows are judged as they are.
;; The verdicts, wai's own, are wasm-flat-failed.rows'.
(module $M (memory (export "mem") 1) (func (export "get") (result i32) (i32.load (i32.const 0))))
(register "M" $M)
(assert_return (invoke $M "get") (i32.const 0))
(module $Bad
  (import "M" "mem" (memory 1))
  (func $s (i32.store (i32.const 0) (i32.const 7)) (unreachable))
  (start $s)
  (func (export "put") (i32.store (i32.const 0) (i32.const 9)))
  (func (export "one") (result i32) (i32.const 1)))
(assert_return (invoke $M "get") (i32.const 7))
(assert_return (invoke $Bad "one") (i32.const 1))
(invoke $Bad "put")
(assert_return (invoke "one") (i32.const 1))
(assert_trap (invoke $Bad "one") "unreachable")
(assert_return (invoke $M "get") (i32.const 7))
(register "Bad" $Bad)
(module $Dep (import "Bad" "one" (func $one (result i32))) (func (export "two") (result i32) (i32.add (call $one) (i32.const 1))))
(assert_return (invoke $Dep "two") (i32.const 2))
(module $Good (func (export "one") (result i32) (i32.const 3)))
(assert_return (invoke "one") (i32.const 3))
(module $Bad (func (export "one") (result i32) (i32.const 4)))
(assert_return (invoke $Bad "one") (i32.const 4))
