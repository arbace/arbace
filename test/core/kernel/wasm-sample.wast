;; CR11's Wasm sample (doc/core/SPEC.md §22; bin/core-kernel wasm-sample): modules whose instructions cover each family of
;; the lowering's table, each lowered into a unit, printed, read back, checked and lifted back to the module's bytes. The first
;; module's unit is test/core/kernel/wasm-sample.core byte for byte; the controls change it.

(module
  (import "spectest" "print_i32" (func $print (param i32)))
  (type $bin (func (param i32 i32) (result i32)))
  (memory 1 2)
  (table 2 funcref)
  (global $g (mut i32) (i32.const 7))
  (global $h i64 (i64.const -3))
  (data (i32.const 16) "core\00")
  (data $p "passive")
  (elem (i32.const 0) $add $fib)
  (func $add (type $bin) (i32.add (local.get 0) (local.get 1)))
  (func $fib (export "fib") (param $n i32) (result i32)
    (if (result i32) (i32.lt_u (local.get $n) (i32.const 2))
      (then (local.get $n))
      (else (i32.add (call $fib (i32.sub (local.get $n) (i32.const 1)))
                     (call $fib (i32.sub (local.get $n) (i32.const 2)))))))
  (func $loop (export "sum") (param $n i32) (result i32) (local $s i32)
    (block $done
      (loop $next
        (br_if $done (i32.eqz (local.get $n)))
        (local.set $s (i32.add (local.get $s) (local.get $n)))
        (local.set $n (i32.sub (local.get $n) (i32.const 1)))
        (br $next)))
    (local.get $s))
  (func (export "mem") (param $a i32) (result i64)
    (i32.store offset=4 (local.get $a) (i32.const 42))
    (i64.store8 (local.get $a) (i64.const 255))
    (drop (memory.grow (i32.const 1)))
    (memory.fill (i32.const 32) (i32.const 0) (i32.const 8))
    (memory.init $p (i32.const 40) (i32.const 0) (i32.const 7))
    (data.drop $p)
    (i64.add (i64.load32_u offset=4 (local.get $a)) (i64.extend_i32_u (memory.size))))
  (func (export "num") (param f64) (result i32)
    (i32.trunc_sat_f64_s (f64.add (f64.sqrt (local.get 0)) (f64.const -0x1.8p+1)))
    (f32.const nan:0x200000)
    (f32.const -inf)
    (drop (f32.min))
    (i32.rotl (i32.const 5))
    (i32.div_s (i32.const 3))
    (i32.wrap_i64 (i64.extend_i32_s))
    (select (i32.const 1) (i32.const 0)))
  (func (export "dispatch") (param i32 i32) (result i32)
    (call_indirect (type $bin) (local.get 0) (local.get 1) (i32.const 0))
    (global.set $g (local.tee 0))
    (global.get $g)
    (br_table 0 0 0 (local.get 1)))
  (func (export "dead") (result i32)
    (unreachable)
    (i32.add)
    (drop)
    (i64.const 1)
    (return (i32.const 9)))
  (start $start)
  (func $start (call $print (i32.const 1)) (nop)))

(module
  (type $pt (struct (field $x (mut i32)) (field $y i64)))
  (type $arr (array (mut i8)))
  (func (export "gc") (param $p (ref null $pt)) (result i32)
    (local $a (ref null $arr))
    (local.set $a (array.new $arr (i32.const 3) (i32.const 4)))
    (array.set $arr (local.get $a) (i32.const 0) (i32.const 1))
    (drop (array.get_u $arr (local.get $a) (i32.const 1)))
    (struct.set $pt $x (local.get $p) (i32.const 5))
    (drop (struct.new $pt (i32.const 1) (i64.const 2)))
    (drop (ref.test (ref $pt) (local.get $p)))
    (drop (i31.get_s (ref.i31 (i32.const 9))))
    (block $l (result (ref $pt)) (br_on_non_null $l (local.get $p)) (unreachable))
    (struct.get $pt $x)
    (i32.add (array.len (local.get $a)))))

(module
  (tag $e (param i32))
  (func $throws (param i32) (throw $e (local.get 0)))
  (func (export "catch") (param i32) (result i32)
    (block $h (result i32)
      (try_table (catch $e $h) (call $throws (local.get 0)))
      (i32.const 0))))

(module
  (func (export "simd") (param v128) (result i32)
    (i32x4.extract_lane 2 (i32x4.add (local.get 0) (v128.const i32x4 1 2 3 4)))
    (i8x16.shuffle 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 (local.get 0) (local.get 0))
    (drop)
    (i8x16.splat)
    (v128.any_true)))

(module binary
  "\00asm" "\01\00\00\00"
  "\01\05\01\60\00\01\7f"
  "\03\02\01\00"
  "\07\05\01\01\66\00\00"
  "\0a\0a\01\08\00\41\85\80\80\80\00\0b"
  "\00\0b\04name\01\04\01\00\01\66")
