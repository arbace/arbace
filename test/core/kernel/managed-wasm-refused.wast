;; managed-wasm's control of a list whose every unit managedc refuses (wasm-diff-1223, its fault 1): an exception's handler,
;; refused by name (CR11-W51), so no unit is compiled and there are no Go forms to print. The compiled driver is built all the
;; same, with the evaluator alone, and gives every row; before the cure it was not built ("the Go forms do not print") and a
;; route that read its rows had none.
(module
  (tag $e (param i32))
  (func (export "caught") (param i32) (result i32)
    (block $h (result i32)
      (try_table (catch $e $h) (throw $e (i32.add (local.get 0) (i32.const 1))))
      (i32.const -1))))
(assert_return (invoke "caught" (i32.const 6)) (i32.const 7))
(assert_return (invoke "caught" (i32.const -1)) (i32.const 0))
