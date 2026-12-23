;; managed-wasm's pins of the reading's H2 and LOW (wasm-gc-1223): control, traps, packed fields, constants, table.grow, tail calls, exhaustion; br_table to three depths (H2) and to a loop's label (LOW)
(module
  (type $p (struct (field (mut i8)) (field (mut i16)) (field (mut i32))))
  (type $a8 (array (mut i8)))
  (type $a16 (array (mut i16)))
  (type $ii (func (param i32) (result i32)))
  (global $g (mut i32) (i32.const 0))
  (memory 1)
  (table $t 2 10 funcref)

  ;; 2. a br with values out of a labelled loop, a loop with parameters continued with values, a br out of two levels
  (func (export "loop-br") (param $n i32) (result i32 i32)
    (local $i i32)
    block $out (result i32 i32)
      loop $l
        local.get $i i32.const 1 i32.add local.set $i
        local.get $i i32.const 10 i32.mul
        local.get $i
        local.get $i local.get $n i32.ge_s
        br_if $out
        drop drop
        br $l
      end
      unreachable
    end)
  (func (export "loop-param") (param $n i32) (result i32)
    (local $acc i32) (local $k i32)
    i32.const 0
    local.get $n
    loop $l (param i32 i32) (result i32)
      local.set $k
      local.set $acc
      local.get $k
      i32.eqz
      if (result i32)
        local.get $acc
      else
        local.get $acc local.get $k i32.add
        local.get $k i32.const 1 i32.sub
        br $l
      end
    end)
  (func (export "deep-br") (param $x i32) (result i32)
    block $a (result i32)
      block $b (result i32)
        block $c (result i32)
          i32.const 7
          local.get $x
          br_if $a
          drop
          i32.const 8
          br $b
        end
        i32.const 100 i32.add
      end
      i32.const 1000 i32.add
    end)
  ;; the old value of a local read before the local is set
  (func (export "old-local") (param i32 i32) (result i32)
    local.get 0
    local.get 1 local.set 0
    local.get 0
    i32.sub)

  ;; 3. br_table to several depths with a value; br_table whose default is a loop's label
  (func (export "table") (param $i i32) (result i32)
    block $d0 (result i32)
      block $d1 (result i32)
        block $d2 (result i32)
          i32.const 5
          local.get $i
          br_table $d2 $d1 $d0 $d1
        end
        i32.const 10 i32.add
      end
      i32.const 100 i32.add
    end)

  ;; 4. traps in the middle of a block: what was written before stays
  (func (export "trap-div") (param $x i32) (result i32)
    block $b (result i32)
      i32.const 1 global.set $g
      i32.const 0 i32.const 42 i32.store
      i32.const 10 local.get $x i32.div_s
      i32.const 2 global.set $g
    end)
  (func $inner (param $x i32) (result i32)
    i32.const 3 global.set $g
    local.get $x
    if unreachable else nop end
    i32.const 4 global.set $g
    local.get $x)
  (func (export "trap-nested") (param $x i32) (result i32)
    i32.const 1000
    local.get $x call $inner
    i32.add)
  (func (export "trap-gc") (param $k i32) (result i32)
    (local $s (ref null $p))
    i32.const 5 global.set $g
    local.get $k
    if (result i32)
      local.get $s struct.get $p 2
    else
      i32.const 3 array.new_default $a8 i32.const 3 array.get_u $a8
    end)
  (func (export "get-g") (result i32) global.get $g)
  (func (export "get-m") (result i32) i32.const 0 i32.load)
  (func $fac (export "fac") (param i64) (result i64)
    local.get 0 i64.eqz
    if (result i64) i64.const 1 else local.get 0 local.get 0 i64.const 1 i64.sub call $fac i64.mul end)

  ;; 7. packed fields
  (func (export "packed-s") (result i32 i32 i32)
    (local $s (ref null $p))
    i32.const 0x1ff i32.const 0x18000 i32.const -1 struct.new $p local.set $s
    local.get $s struct.get_s $p 0
    local.get $s struct.get_u $p 0
    local.get $s struct.get_s $p 1)
  (func (export "packed-set") (result i32 i32)
    (local $s (ref null $p))
    struct.new_default $p local.set $s
    local.get $s i32.const 0x180 struct.set $p 0
    local.get $s i32.const 0x7ffff struct.set $p 1
    local.get $s struct.get_s $p 0
    local.get $s struct.get_u $p 1)
  (func (export "packed-a") (result i32 i32 i32 i32)
    (local $a (ref null $a8)) (local $b (ref null $a16))
    i32.const 300 i32.const -1 array.new_fixed $a8 2 local.set $a
    i32.const 0x18000 i32.const 2 array.new $a16 local.set $b
    local.get $b i32.const 1 i32.const 0x1ffff array.set $a16
    local.get $a i32.const 0 array.get_u $a8
    local.get $a i32.const 1 array.get_s $a8
    local.get $b i32.const 0 array.get_s $a16
    local.get $b i32.const 1 array.get_u $a16)

  ;; constants at the edges
  (func (export "k64") (result i64 i64) i64.const 0xffffffffffffffff i64.const -9223372036854775808)
  (func (export "kf") (result f64 f32 f64) f64.const -0.0 f32.const -0x1p-149 f64.const -1.5)
  (func (export "k32") (result i32 i32) i32.const 0xffffffff i32.const -2147483648)

  ;; step 3: a primitive's call with a result (table.grow), from compiled code; past the maximum it gives -1
  (func (export "grow") (param $n i32) (result i32 i32)
    ref.null func local.get $n table.grow $t
    table.size $t)

  ;; tail calls: a million, and exhaustion
  (func $count (param $n i32) (result i32)
    local.get $n i32.eqz
    if (result i32) i32.const 77 else local.get $n i32.const 1 i32.sub return_call $count end)
  (func (export "tail") (param i32) (result i32) local.get 0 return_call $count)
  (func $run (export "runaway") call $run)
  (func $ping (param i32) (result i32) local.get 0 i32.const 1 i32.add call $pong)
  (func $pong (param i32) (result i32) local.get 0 call $ping)
  (func (export "mutual") (result i32) i32.const 0 call $ping)
)

(assert_return (invoke "loop-br" (i32.const 3)) (i32.const 30) (i32.const 3))
(assert_return (invoke "loop-param" (i32.const 4)) (i32.const 10))
(assert_return (invoke "deep-br" (i32.const 1)) (i32.const 7))
(assert_return (invoke "deep-br" (i32.const 0)) (i32.const 1008))
(assert_return (invoke "old-local" (i32.const 10) (i32.const 3)) (i32.const 7))
(assert_return (invoke "table" (i32.const 0)) (i32.const 115))
(assert_return (invoke "table" (i32.const 1)) (i32.const 105))
(assert_return (invoke "table" (i32.const 2)) (i32.const 5))
(assert_return (invoke "table" (i32.const 7)) (i32.const 105))
(assert_trap (invoke "trap-div" (i32.const 0)) "integer divide by zero")
(assert_return (invoke "get-g") (i32.const 1))
(assert_return (invoke "get-m") (i32.const 42))
(assert_return (invoke "trap-div" (i32.const 5)) (i32.const 2))
(assert_return (invoke "get-g") (i32.const 2))
(assert_trap (invoke "trap-nested" (i32.const 1)) "unreachable")
(assert_return (invoke "get-g") (i32.const 3))
(assert_return (invoke "trap-nested" (i32.const 0)) (i32.const 1000))
(assert_return (invoke "get-g") (i32.const 4))
(assert_return (invoke "fac" (i64.const 20)) (i64.const 2432902008176640000))
(assert_trap (invoke "trap-gc" (i32.const 1)) "null structure reference")
(assert_return (invoke "get-g") (i32.const 5))
(assert_trap (invoke "trap-gc" (i32.const 0)) "out of bounds array access")
(assert_return (invoke "fac" (i64.const 5)) (i64.const 120))
(assert_return (invoke "packed-s") (i32.const -1) (i32.const 255) (i32.const -32768))
(assert_return (invoke "packed-set") (i32.const -128) (i32.const 0xffff))
(assert_return (invoke "packed-a") (i32.const 44) (i32.const -1) (i32.const -32768) (i32.const 0xffff))
(assert_return (invoke "k64") (i64.const -1) (i64.const -9223372036854775808))
(assert_return (invoke "kf") (f64.const -0.0) (f32.const -0x1p-149) (f64.const -1.5))
(assert_return (invoke "k32") (i32.const -1) (i32.const -2147483648))
(assert_return (invoke "grow" (i32.const 3)) (i32.const 2) (i32.const 5))
(assert_return (invoke "grow" (i32.const 6)) (i32.const -1) (i32.const 5))
(assert_return (invoke "grow" (i32.const 5)) (i32.const 5) (i32.const 10))
(assert_return (invoke "tail" (i32.const 1000000)) (i32.const 77))
(assert_exhaustion (invoke "runaway") "call stack exhausted")
(assert_exhaustion (invoke "mutual") "call stack exhausted")
(assert_return (invoke "fac" (i64.const 3)) (i64.const 6))

;; br_table whose default is a loop's label, in a module of its own (the LOW: refused as scf.break to a loop's label until the cure)
(module
  (func (export "table-loop") (param $n i32) (result i32)
    (local $k i32)
    block $done (result i32)
      i32.const 0
      loop $l (param i32) (result i32)
        local.get $k i32.const 1 i32.add local.set $k
        local.get $k i32.add
        local.get $k local.get $n i32.lt_s
        br_table $done $l
      end
    end))
(assert_return (invoke "table-loop" (i32.const 4)) (i32.const 10))
