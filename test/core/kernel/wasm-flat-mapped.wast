;; unwind-loops-1224: a throw inside a loop whose values the allocator holds in registers (doc/core/BACKEND-PILOT.md §30.2, a whole
;; body's mapping: Wasm's loops are jumps, regs/plan's :body). An inner loop of no call works i64 and f64 locals hard, so they and
;; the outer loop's are mapped; the outer loop calls, in a try_table, a function that throws on odd i, and the handler reads them
;; after the landing. Every value is exact, so a stale register shows. Emitted with --regs loop (;;regs), and held to the registers its
;; image maps (;;mapped: the row's premise, bin/lib/core/regs-premise; a run on another processor fails until its line is written).
;;regs  loop
;;mapped  arm64 w1$f1 x15 x4 x3 d24 d25 d26 d27 d28
(module $M
  (tag $o (param i32))
  (func $maythrow (param i32) (if (i32.and (local.get 0) (i32.const 1)) (then (throw $o (local.get 0)))))
  (func (export "run") (result i64 f64 i64 f64)
    (local $i i32) (local $j i64) (local $s i64) (local $f f64) (local $acc i64) (local $dacc f64) (local $v i32)
    (loop $outer
      (local.set $j (i64.const 0)) (local.set $s (i64.const 0)) (local.set $f (f64.const 0))
      (loop $inner
        (local.set $s (i64.add (i64.add (local.get $s) (local.get $j)) (i64.extend_i32_s (local.get $i))))
        (local.set $f (f64.add (f64.add (local.get $f) (f64.convert_i64_s (local.get $j)))
                               (f64.mul (f64.convert_i32_s (local.get $i)) (f64.const 0.5))))
        (local.set $j (i64.add (local.get $j) (i64.const 1)))
        (br_if $inner (i64.lt_s (local.get $j) (i64.const 1000))))
      (local.set $acc (i64.add (local.get $acc) (local.get $s)))
      (local.set $dacc (f64.add (local.get $dacc) (f64.add (local.get $f) (f64.convert_i32_s (local.get $i)))))
      (local.set $v (block $h (result i32) (try_table (catch $o $h) (call $maythrow (local.get $i))) (i32.const -1)))
      (if (i32.ge_s (local.get $v) (i32.const 0))
        (then
          (local.set $acc (i64.add (i64.add (local.get $acc) (local.get $s)) (i64.extend_i32_s (local.get $v))))
          (local.set $dacc (f64.add (local.get $dacc) (local.get $f)))))
      (local.set $i (i32.add (local.get $i) (i32.const 1)))
      (br_if $outer (i32.lt_s (local.get $i) (i32.const 4))))
    (local.get $acc) (local.get $dacc) (local.get $s) (local.get $f)))
(assert_return (invoke $M "run") (i64.const 3007004) (f64.const 3002006) (i64.const 502500) (f64.const 501000))
