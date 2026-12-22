;; CR11's Wasm slice 2 speed script (doc/core/SPEC.md §22.6; CR11-16 (a); bin/core-kernel wasm-run-sample): a few compute
;; loops, timed on the core's evaluator and on wai's interpreter, each command judged by its assertion as the testsuite's.

(module
  (memory 1)
  (func $fib (export "fib") (param i32) (result i32)
    (if (result i32) (i32.lt_u (local.get 0) (i32.const 2))
      (then (local.get 0))
      (else (i32.add (call $fib (i32.sub (local.get 0) (i32.const 1)))
                     (call $fib (i32.sub (local.get 0) (i32.const 2)))))))
  (func (export "sum") (param $n i32) (result i64) (local $s i64)
    (block $done
      (loop $next
        (br_if $done (i32.eqz (local.get $n)))
        (local.set $s (i64.add (local.get $s) (i64.extend_i32_u (local.get $n))))
        (local.set $n (i32.sub (local.get $n) (i32.const 1)))
        (br $next)))
    (local.get $s))
  (func (export "sieve") (param $n i32) (result i32) (local $i i32) (local $j i32) (local $c i32)
    (memory.fill (i32.const 0) (i32.const 0) (local.get $n))
    (local.set $i (i32.const 2))
    (block $done
      (loop $outer
        (br_if $done (i32.ge_u (local.get $i) (local.get $n)))
        (if (i32.eqz (i32.load8_u (local.get $i)))
          (then
            (local.set $c (i32.add (local.get $c) (i32.const 1)))
            (local.set $j (i32.mul (local.get $i) (local.get $i)))
            (block $d2
              (loop $inner
                (br_if $d2 (i32.ge_u (local.get $j) (local.get $n)))
                (i32.store8 (local.get $j) (i32.const 1))
                (local.set $j (i32.add (local.get $j) (local.get $i)))
                (br $inner)))))
        (local.set $i (i32.add (local.get $i) (i32.const 1)))
        (br $outer)))
    (local.get $c))
  (func (export "fsum") (param $n i32) (result f64) (local $s f64)
    (block $done
      (loop $next
        (br_if $done (i32.eqz (local.get $n)))
        (local.set $s (f64.add (local.get $s) (f64.div (f64.const 1) (f64.convert_i32_u (local.get $n)))))
        (local.set $n (i32.sub (local.get $n) (i32.const 1)))
        (br $next)))
    (f64.lt (local.get $s) (f64.const 0))
    (drop)
    (local.get $s)))

(assert_return (invoke "fib" (i32.const 30)) (i32.const 832040))
(assert_return (invoke "sum" (i32.const 20000000)) (i64.const 200000010000000))
(assert_return (invoke "sieve" (i32.const 60000)) (i32.const 6057))
(assert_return (invoke "fsum" (i32.const 1000000)) (f64.const 0x1.cc9137a1df28fp+3))
