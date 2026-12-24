;; unwind-loops-1224: a throw inside a loop whose values the allocator holds in registers (doc/core/BACKEND-PILOT.md §30.2, a whole
;; body's mapping: Wasm's loops are jumps, regs/plan's :body). An inner loop of no call works i64 and f64 locals hard, so they and
;; the outer loop's are mapped; the outer loop calls, in a try_table, a function that throws on odd i, and the handler reads them
;; after the landing. Every value is exact, so a stale register shows. Emitted with --regs loop (;;regs), and held to the registers its
;; image maps (;;mapped: the row's premise, bin/lib/core/regs-premise; a run on another processor fails until its line is written).
;;regs  loop
;;mapped  arm64 w1$f1 x15 x4 x3 d24 d25 d26 d27 d28 d29 d30 d31
;;mapped  arm64 w1$f0 x15 x4 x3 d24 d25 d26 d27 d28 d29 d30 d31
;;mapped  amd64 w1$f1 r15 rdi xmm8 xmm9 xmm10 xmm11 xmm12 xmm13 xmm14
;;mapped  amd64 w1$f0 r15 rdi xmm8 xmm9 xmm10 xmm11 xmm12 xmm13 xmm14
(module $M
  (tag $o (param i32))
  (global $sinki (mut i64) (i64.const 0))
  (global $sinkf (mut f64) (f64.const 0))
  ;; the outer loop's turns counted in a global, i set from it on each turn: a caller's value lost over the call (--regs-no-call-store,
  ;; the store before it left out) then shows in the results, where a lost i would make a run that never ends
  (global $turn (mut i32) (i32.const 0))
  ;; i odd throws i; before it, a loop of its own works three i64 and five f64 locals, held in the registers the caller's are
  ;; (its own ;;mapped line): every one is overwritten before the throw, so the caller's values come back only by its stores
  ;; before the call and its loads after it (--regs-no-call-store, --regs-no-load: the controls the row must fail)
  (func $maythrow (param i32)
    (local $k i64) (local $a i64) (local $b i64) (local $g f64) (local $h f64) (local $u f64) (local $x f64) (local $y f64)
    (local.set $a (i64.const 3)) (local.set $b (i64.const 5))
    (local.set $g (f64.const 0.5)) (local.set $h (f64.const 1.5)) (local.set $u (f64.const 2.5))
    (local.set $x (f64.const 3.5)) (local.set $y (f64.const 4.5))
    (loop $work
      (local.set $a (i64.add (i64.add (local.get $a) (local.get $b)) (i64.extend_i32_s (local.get 0))))
      (local.set $b (i64.xor (local.get $b) (local.get $k)))
      (local.set $g (f64.add (local.get $g) (local.get $h)))
      (local.set $h (f64.mul (local.get $h) (f64.const 0.5)))
      (local.set $u (f64.add (local.get $u) (f64.convert_i32_s (local.get 0))))
      (local.set $x (f64.sub (local.get $x) (local.get $g)))
      (local.set $y (f64.add (local.get $y) (local.get $x)))
      (local.set $k (i64.add (local.get $k) (i64.const 1)))
      (br_if $work (i64.lt_s (local.get $k) (i64.const 37))))
    (global.set $sinki (i64.add (local.get $a) (local.get $b)))
    (global.set $sinkf (f64.add (f64.add (local.get $u) (local.get $x)) (f64.add (local.get $h) (local.get $y))))
    (if (i32.and (local.get 0) (i32.const 1)) (then (throw $o (local.get 0)))))
  (func (export "run") (result i64 f64 i64 f64)
    (local $i i32) (local $j i64) (local $s i64) (local $f f64) (local $acc i64) (local $dacc f64) (local $v i32)
    (loop $outer
      (local.set $i (global.get $turn))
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
      (global.set $turn (i32.add (global.get $turn) (i32.const 1)))
      (br_if $outer (i32.lt_s (global.get $turn) (i32.const 4))))
    (local.get $acc) (local.get $dacc) (local.get $s) (local.get $f)))
(assert_return (invoke $M "run") (i64.const 3007004) (f64.const 3002006) (i64.const 502500) (f64.const 501000))
