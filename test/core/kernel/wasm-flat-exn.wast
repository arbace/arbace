;; Arbace's own script for exceptions, wide arithmetic and pages of one byte on the flat dialect (doc/core/SPEC.md §22.15): what the
;; testsuite does not reach of the lowering, and a row for each mutant. A script of bin/core-kernel wasm-flat --controls: its rows
;; are exn#K of wasm-flat-controls.txt.

(module $T
  (type $v (func))
  (type $n (func (param i32)))
  (tag $e (export "e") (param i32 v128 f64))
  (tag $o (export "o"))
  (memory 1 60)
  (table (export "tab") 4 funcref)
  (elem (i32.const 0) func $throwo)
  (func $throwe (export "throwe") (param i32) (throw $e (local.get 0) (v128.const i32x4 1 2 3 4) (f64.const 0.5)))
  (func $throwo (type $v) (throw $o))
  ;; the callee grows the memory, then throws: the handler's accesses go by the memory as it is
  (func $growthrow (type $v) (drop (memory.grow (i32.const 1))) (throw $o))
  (func (export "grown") (result i32)
    (block $h (try_table (catch $o $h) (call $growthrow)) (unreachable))
    (i32.store (i32.const 70000) (i32.const 42)) (i32.load (i32.const 70000)))
  ;; the clauses in order, by the tag; the payload; a local as it was at the throw
  (func (export "values") (param i32) (result i32 v128 f64 i32) (local i32)
    (block $all
      (block $h (result i32 v128 f64)
        (try_table (catch $o $all) (catch $e $h) (catch_all $all)
          (local.set 1 (i32.const 7)) (call $throwe (local.get 0)) (local.set 1 (i32.const 8)))
        (unreachable))
      (return (local.get 1)))
    (i32.const 0) (v128.const i32x4 0 0 0 0) (f64.const 0) (i32.const 0))
  ;; a tail call leaves the function's handlers with its frame
  (func $quits (result i32) (block $h (try_table (catch_all $h) (return_call $viatab (i32.const 0)))) (i32.const 1))
  (func $viatab (param i32) (result i32) (call_indirect (type $v) (local.get 0)) (i32.const 2))
  (func (export "tail") (result i32) (block $h (try_table (catch_all $h) (return (call $quits)))) (i32.const 3))
  ;; caught, held as a reference and thrown again
  (func (export "again") (result i32) (local exnref)
    (block $h (result exnref) (try_table (catch_all_ref $h) (call $throwe (i32.const 5))) (unreachable))
    (local.set 0)
    (block $g (result i32 v128 f64) (try_table (catch $e $g) (throw_ref (local.get 0))) (unreachable))
    (drop) (drop))
  (func (export "nullref") (throw_ref (ref.null exn)))
  ;; each frame an exception leaves gives its count back
  (func $deep (param i32) (if (i32.eqz (local.get 0)) (then (throw $o))) (call $deep (i32.sub (local.get 0) (i32.const 1))))
  (func (export "deep") (param i32) (result i32)
    (loop $l
      (block $h (try_table (catch $o $h) (call $deep (i32.const 9000))))
      (br_if $l (local.tee 0 (i32.sub (local.get 0) (i32.const 1)))))
    (i32.const 1))
  (func (export "leaves") (call $throwo)))
(register "T" $T)
(assert_return (invoke $T "grown") (i32.const 42))
(assert_return (invoke $T "values" (i32.const 9)) (i32.const 9) (v128.const i32x4 1 2 3 4) (f64.const 0.5) (i32.const 7))
(assert_return (invoke $T "tail") (i32.const 3))
(assert_return (invoke $T "again") (i32.const 5))
(assert_trap (invoke $T "nullref") "null exception reference")
(assert_return (invoke $T "deep" (i32.const 10)) (i32.const 1))
(assert_exception (invoke $T "leaves"))
(assert_return (invoke $T "grown") (i32.const 42))

;; another module's exception, through an import and through a table it put its function in; its tag told from this module's own
(module $U
  (type $v (func))
  (import "T" "o" (tag $o))
  (import "T" "throwe" (func $throwe (param i32)))
  (import "T" "tab" (table 4 funcref))
  (tag $own)
  (elem (i32.const 1) func $mine)
  (func $mine (type $v) (throw $own))
  (func (export "import") (result i32) (block $h (try_table (catch_all $h) (call $throwe (i32.const 1)) (return (i32.const 0)))) (i32.const 1))
  (func (export "table") (param i32) (result i32)
    (block $m (block $t (try_table (catch $own $m) (catch $o $t) (call_indirect (type $v) (local.get 0)))
      (return (i32.const 0)))
      (return (i32.const 1)))
    (i32.const 2)))
(assert_return (invoke $U "import") (i32.const 1))
(assert_return (invoke $U "table" (i32.const 0)) (i32.const 1))
(assert_return (invoke $U "table" (i32.const 1)) (i32.const 2))

;; add128's carry; the high half of a product; a page of one byte
(module $W
  (memory (export "m") 3 8 (pagesize 1))
  (func (export "add") (param i64 i64 i64 i64) (result i64 i64) (i64.add128 (local.get 0) (local.get 1) (local.get 2) (local.get 3)))
  (func (export "muls") (param i64 i64) (result i64 i64) (i64.mul_wide_s (local.get 0) (local.get 1)))
  (func (export "size") (result i32) (memory.size))
  (func (export "grow") (param i32) (result i32) (memory.grow (local.get 0)))
  (func (export "load") (param i32) (result i32) (i32.load8_u (local.get 0))))
(assert_return (invoke $W "add" (i64.const -1) (i64.const 1) (i64.const 1) (i64.const 2)) (i64.const 0) (i64.const 4))
(assert_return (invoke $W "muls" (i64.const -3) (i64.const 0x4000000000000001)) (i64.const 0x3ffffffffffffffd) (i64.const -1))
(assert_return (invoke $W "size") (i32.const 3))
(assert_return (invoke $W "grow" (i32.const 2)) (i32.const 3))
(assert_return (invoke $W "load" (i32.const 4)) (i32.const 0))
(assert_trap (invoke $W "load" (i32.const 5)) "out of bounds memory access")
(assert_return (invoke $W "grow" (i32.const 4)) (i32.const -1))
;; a memory of another page is another type
(register "W" $W)
(assert_unlinkable (module (import "W" "m" (memory 0))) "memory types incompatible")
(module $P (import "W" "m" (memory 0 (pagesize 1))) (func (export "size") (result i32) (memory.size)))
(assert_return (invoke $P "size") (i32.const 5))

;; the borrow; both signs of a wide product
(module $N
  (func (export "sub") (param i64 i64 i64 i64) (result i64 i64) (i64.sub128 (local.get 0) (local.get 1) (local.get 2) (local.get 3)))
  (func (export "muls") (param i64 i64) (result i64 i64) (i64.mul_wide_s (local.get 0) (local.get 1)))
  (func (export "mulu") (param i64 i64) (result i64 i64) (i64.mul_wide_u (local.get 0) (local.get 1))))
(assert_return (invoke $N "sub" (i64.const 0) (i64.const 5) (i64.const 1) (i64.const 2)) (i64.const -1) (i64.const 2))
(assert_return (invoke $N "sub" (i64.const 7) (i64.const 5) (i64.const 7) (i64.const 2)) (i64.const 0) (i64.const 3))
(assert_return (invoke $N "muls" (i64.const 3) (i64.const -2)) (i64.const -6) (i64.const -1))
(assert_return (invoke $N "muls" (i64.const -3) (i64.const -2)) (i64.const 6) (i64.const 0))
(assert_return (invoke $N "mulu" (i64.const -1) (i64.const -1)) (i64.const 1) (i64.const -2))

;; the legacy form: a delegate to a try of the function, one past it and one out of the function; rethrow by its depth
(module $L
  (import "T" "throwe" (func $throwe (param i32)))
  (tag $a (param i32)) (tag $b)
  (func $ta (param i32) (throw $a (local.get 0)))
  (func (export "delegate") (result i32)
    (try (result i32)
      (do (try (result i32) (do (call $ta (i32.const 4)) (i32.const 0)) (delegate 0)))
      (catch $a (i32.add (i32.const 10)))
      (catch_all (i32.const 1))))
  (func (export "past") (result i32)
    (try $far (result i32)
      (do (try (result i32)
            (do (try (result i32) (do (call $ta (i32.const 5)) (i32.const 0)) (delegate $far)))
            (catch $a (drop) (i32.const 1))))
      (catch $a (i32.add (i32.const 20)))))
  (func $out (result i32)
    (try (result i32) (do (try (result i32) (do (call $ta (i32.const 6)) (i32.const 0)) (delegate 1))) (catch $a (drop) (i32.const 1))))
  (func (export "out") (result i32) (try (result i32) (do (call $out)) (catch $a (i32.add (i32.const 30)))))
  ;; the outer exception thrown again from inside the inner one's handler, then the inner one
  (func $re (param i32)
    (try (do (call $ta (i32.const 7)))
      (catch $a (drop)
        (try (do (throw $b))
          (catch $b (if (local.get 0) (then (rethrow 2)) (else (rethrow 1))))))))
  (func (export "rethrow") (param i32) (result i32)
    (try (result i32) (do (call $re (local.get 0)) (i32.const 0)) (catch $a (i32.add (i32.const 40))) (catch $b (i32.const 2))))
  ;; another module's exception through a function of this one that throws nothing itself
  (func $via (call $throwe (i32.const 1)))
  (func (export "via") (result i32) (try (result i32) (do (call $via) (i32.const 0)) (catch_all (i32.const 8)))))
(assert_return (invoke $L "delegate") (i32.const 14))
(assert_return (invoke $L "past") (i32.const 25))
(assert_return (invoke $L "out") (i32.const 36))
(assert_return (invoke $L "rethrow" (i32.const 1)) (i32.const 47))
(assert_return (invoke $L "rethrow" (i32.const 0)) (i32.const 2))
(assert_return (invoke $L "via") (i32.const 8))

;; an exception that leaves the start function: no instance; one it catches itself: an instance
(assert_uninstantiable (module (tag $e) (func $s (throw $e)) (start $s)) "uncaught exception")
(module $S
  (tag $e) (global $g (mut i32) (i32.const 0))
  (func $s (block $h (try_table (catch $e $h) (throw $e))) (global.set $g (i32.const 9)))
  (start $s)
  (func (export "g") (result i32) (global.get $g)))
(assert_return (invoke $S "g") (i32.const 9))
