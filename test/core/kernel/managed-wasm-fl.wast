;; A loop of loads and float arithmetic, wasm-managed-exc-1223's measure of the operations compiled as Go lines of their own
;; (doc/core/SPEC.md §32.50; not in managed-wasm.txt): n turns of a narrow load, an f32 load, f32's mul and add, f64's div.
(module
  (memory 1)
  (func $init (local i32)
    (loop $l
      (f32.store (i32.shl (local.get 0) (i32.const 2)) (f32.convert_i32_s (local.get 0)))
      (local.set 0 (i32.add (local.get 0) (i32.const 1)))
      (br_if $l (i32.lt_u (local.get 0) (i32.const 1024)))))
  (func (export "run") (param $n i32) (result f64) (local $i i32) (local $a f32) (local $d f64) (local $k i32)
    (call $init)
    (loop $l
      (local.set $k (i32.and (local.get $i) (i32.const 1023)))
      (local.set $a (f32.add (local.get $a) (f32.mul (f32.load (i32.shl (local.get $k) (i32.const 2))) (f32.const 0.5))))
      (local.set $d (f64.add (local.get $d) (f64.div (f64.const 1) (f64.convert_i32_s (i32.add (i32.load8_s (local.get $k)) (i32.const 200))))))
      (local.set $i (i32.add (local.get $i) (i32.const 1)))
      (br_if $l (i32.lt_u (local.get $i) (local.get $n))))
    (f64.add (local.get $d) (f64.promote_f32 (local.get $a)))))
(assert_return (invoke "run" (i32.const 3000000)) (f64.const 0x1.6d7aa964f259bp+29))
