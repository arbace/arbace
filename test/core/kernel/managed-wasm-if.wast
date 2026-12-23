;; managed-wasm's pin of the reading's H1 (wasm-gc-1223): an `if` with no else and no result, the commonest of Wasm's ifs, which was printed `else { = }`
(module
  (global $g (mut i32) (i32.const 0))
  (func (export "f") (param i32) (result i32)
    local.get 0
    if
      i32.const 1 global.set $g
    end
    global.get $g))
(assert_return (invoke "f" (i32.const 0)) (i32.const 0))
(assert_return (invoke "f" (i32.const 1)) (i32.const 1))
