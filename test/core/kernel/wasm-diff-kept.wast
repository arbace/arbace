;; wasm-diff (arbace.kernel.wasmdiff): a module a seed, each command asserting what wai's run gave
;; mem 2
(module
  (type $t0 (func (param i64 i32 i64) (result i32 i64 i64)))
  (memory 1 2)
  (data (i32.const 233) "\89\6e\92\68\b7\c1\97\55\bb\86\35\44\af\9c\4a\ff\97\0c\4f\a2\a8\c3\8c\e2")
  (global $g0 (mut i32) (i32.const -2147483648))
  (global $g1 (mut i64) (i64.const 0))
  (global $g2 (mut i64) (i64.const 0))
  (func $sum (result i64) (local i32 i64)
    block loop
      local.get 0 memory.size i32.const 16 i32.shl i32.ge_u br_if 1
      local.get 1 local.get 0 i64.load i64.xor i64.const 1099511628211 i64.mul local.set 1
      local.get 0 i32.const 8 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $f0 (type $t0) (local i64 i64)
    block (result i32 i64)
      local.get 1
      i32.const 0xffff
      i32.and
      i64.const 4294967295
      i64.store
      local.get 0
      global.set $g1
      i32.const 8
      local.get 1
      i32.const 1
      i32.or
      i32.div_u
      i64.const 1306943389231350789
      i64.const 4294967295
      local.get 1
      select
    end
    drop
    local.tee 1
    i32.eqz
    memory.size
    local.get 1
    i32.const 7
    i32.shl
    select (result i32)
    i64.const 63
    block (result i64 i32)
      global.get $g2
      local.set 4
      global.get $g0
      local.set 1
      local.get 4
      i64.const 65
      i64.sub
      i32.const 0
      i32.const 393479657
      i32.eq
    end
    drop
    i64.popcnt
    i64.const 7
    i64.extend8_s
    i32.const 65535
    local.get 1
    i32.rotr
    local.get 1
    i32.div_u
    if (result i32)
      i32.const 1
      local.get 1
      if (result i64)
        local.get 4
        global.set $g1
        i64.const -128
      else
        local.get 1
        i32.const 0x7ff8
        i32.and
        local.get 2
        i64.store8 offset=16
        i64.const 255
        drop
        local.get 4
      end
      i64.store8
      i32.const 32767
      if (result i32)
        i64.const 9223372036854775807
        drop
        local.get 1
        global.get $g2
        i64.const 31
        i32.const 0
        br_table 2
      else
        i32.const -129
        local.set 1
        local.get 1
        global.set $g0
        i32.const -2147483648
        br 0
      end
      drop
      global.get $g2
      i64.const -6328143752840868311
      i64.ge_s
      local.get 1
      i32.shl
      br 0
    else
      i32.const 16
    end
    select (result i64)
    local.get 2
    i64.mul
    i32.const 1
    br_table 0
  )
  (func (export "run") (param i64 i32 i64) (result i32 i64 i64) (local i32 i64 i64)
    local.get 0
    local.get 1
    local.get 2
    call $f0
    local.set 5
    local.set 4
    local.set 3
    local.get 3
    local.get 4
    local.get 5
  )
  (func (export "state") (result i32 i64 i64 i64)
    global.get $g0
    global.get $g1
    global.get $g2
    call $sum
  )
)
(assert_return (invoke "run" (i64.const -4294967296) (i32.const 64) (i64.const 0)) (i32.const 0x00000001) (i64.const 0x000000000000003f) (i64.const 0x0000000000000000))
(assert_return (invoke "state") (i32.const 0x80000000) (i64.const 0xffffffff00000000) (i64.const 0x0000000000000000) (i64.const 0xa37238d293e7dcc9))
(assert_trap (invoke "run" (i64.const 65) (i32.const -1) (i64.const -2655892453079675861)) "out of bounds memory access")
(assert_return (invoke "state") (i32.const 0x80000000) (i64.const 0xffffffff00000000) (i64.const 0x0000000000000000) (i64.const 0xa37238d293e7dcc9))
(assert_return (invoke "run" (i64.const 4294967296) (i32.const 32) (i64.const -2147483648)) (i32.const 0x00000001) (i64.const 0x000000000000003f) (i64.const 0xffffffe080000000))
(assert_return (invoke "state") (i32.const 0x80000000) (i64.const 0x0000000100000000) (i64.const 0x0000000000000000) (i64.const 0xc5f1190541e63da2))
