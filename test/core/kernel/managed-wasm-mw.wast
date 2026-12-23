;; managed-wasm's controls of the reading's M1 (wasm-gc-1223): what its mutants MW1-MW4 change: select, a signed compare, a packed get_s,
;; a global read before a set of it
(module
  (type $p (struct (field i8)))
  (global $g (mut i32) (i32.const 5))
  (func (export "old-global") (result i32)
    global.get $g
    i32.const 9 global.set $g
    global.get $g
    i32.sub)
  (func (export "sel") (param i32) (result i32) i32.const 10 i32.const 20 local.get 0 select)
  (func (export "lt") (param i32 i32) (result i32) local.get 0 local.get 1 i32.lt_s)
  (func (export "gs") (result i32) i32.const 200 struct.new $p struct.get_s $p 0))
(assert_return (invoke "old-global") (i32.const -4))
(assert_return (invoke "sel" (i32.const 1)) (i32.const 10))
(assert_return (invoke "sel" (i32.const 0)) (i32.const 20))
(assert_return (invoke "lt" (i32.const -1) (i32.const 1)) (i32.const 1))
(assert_return (invoke "gs") (i32.const -56))
