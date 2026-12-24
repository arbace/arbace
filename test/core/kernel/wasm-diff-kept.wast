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
;; bulk 32
(module
  (type $t0 (func))
  (type $t1 (func (param i32 i64 i32) (result i32 i64)))
  (memory 1 2)
  (data (i32.const 137) "\0e\3d\a2\b1\89\8f\95\c3\32\a2\71\8d\d3\92\92\83\06")
  (data $d0 "\2f\47\43\0f\e4\eb\41\48\59\43\51\78\4a\f3\ec\77")
  (data $d1 "\10\73\03")
  (data $d2 "\3e\fc\e6\74\6d\99\e4\7a\75\d6\13\a8\02\3b\85\4d\1c\2e\4f\a7\37\60\fb\d3\42\9b\cd\c4\dd\c4\91\2d\2b\25\dc\80")
  (global $g0 (mut i32) (i32.const 371506023))
  (global $g1 (mut i32) (i32.const -1680074410))
  (table 2 funcref)
  (elem (i32.const 0) $f0 $f1)
  (func $sum (result i64) (local i32 i64)
    block loop
      local.get 0 memory.size i32.const 16 i32.shl i32.ge_u br_if 1
      local.get 1 local.get 0 i64.load i64.xor i64.const 1099511628211 i64.mul local.set 1
      local.get 0 i32.const 8 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $f0 (type $t0)
    return
  )
  (func $f1 (type $t1) (local i32)
    data.drop $d2
    i32.const 4096
    i32.load8_u
    block (result i32)
      local.get 0
      i32.const 32760
      i32.rotl
      if
        i32.const 152
        i32.const 157
        i32.const 13
        memory.copy
        local.get 2
        global.set $g1
        local.get 2
        i32.popcnt
        br 1
      end
      local.get 1
      i64.extend32_s
      i64.const -400555610457979796
      local.get 1
      i64.shr_s
      i64.lt_s
    end
    i32.div_s
    if
      memory.size
      i32.const 16
      i32.shl
      i32.const 0
      i32.sub
      local.get 2
      if (result i32)
        i32.const -231575098
        global.set $g0
        local.get 0
      else
        i32.const 2
        br_table 1 1
      end
      local.tee 0
      i32.const 0x7ff8
      i32.and
      i32.load8_s
      i32.const 0
      memory.fill
      i32.const 3
      local.set 3
      loop
        local.get 3
        if
          local.get 3
          i32.const 1
          i32.sub
          local.set 3
          call $f0
          local.get 1
          i64.extend32_s
          i64.eqz
          i32.const 0x7ff8
          i32.and
          i32.const 65520
          i32.const 32
          memory.copy
          br 1
        end
      end
      local.get 0
      br_table 0 0 0 0
    end
    block (result i64)
      global.get $g1
      i32.const 0x7ff8
      i32.and
      local.get 2
      i32.store16 offset=2
      local.get 1
    end
    local.tee 1
    local.get 1
    i64.eq
    i32.const 32768
    i32.const -1
    select
    local.get 1
    br 0
  )
  (func (export "run") (param i32 i64 i32) (result i32 i64) (local i32 i64)
    local.get 0
    local.get 1
    local.get 2
    call $f1
    local.set 4
    local.set 3
    local.get 3
    local.get 4
  )
  (func (export "state") (result i32 i32 i64)
    global.get $g0
    global.get $g1
    call $sum
  )
)
(assert_return (invoke "run" (i32.const 7) (i64.const 9177958285949230042) (i32.const 255)) (i32.const 0x00000001) (i64.const 0x7f5ea86f255b5bda))
(assert_return (invoke "state") (i32.const 0x1624bb67) (i32.const 0x000000ff) (i64.const 0x4e4984e41a67eb4b))
(assert_return (invoke "run" (i32.const 1073741824) (i64.const -9223372036854775807) (i32.const 619159046)) (i32.const 0x00000001) (i64.const 0x8000000000000001))
(assert_return (invoke "state") (i32.const 0x1624bb67) (i32.const 0x24e79e06) (i64.const 0xb7f4b23a8261eb4b))
(assert_return (invoke "run" (i32.const -128) (i64.const -9223372036854775807) (i32.const 2093162875)) (i32.const 0x00000001) (i64.const 0x8000000000000001))
(assert_return (invoke "state") (i32.const 0x1624bb67) (i32.const 0x7cc3217b) (i64.const 0xdba6ac4abcb0eb4b))
;; ref 25
(module
  (type $t0 (func (param i32) (result i64 i64 i32)))
  (type $t1 (func (param i64 i32) (result i64)))
  (type $t2 (func (param i64) (result i32 i32)))
  (tag $e0)
  (tag $e1)
  (tag $e2 (param i32))
  (global $g0 (mut i32) (i32.const 1482276240))
  (global $g1 (mut i64) (i64.const 1099511628211))
  (global $g2 (mut i32) (i32.const 2071904686))
  (table $r 1 2 funcref)
  (table $x 0 3 externref)
  (elem (table $r) (i32.const 0) func $h0)
  (elem $p func $h0 $h0 $h0)
  (elem declare func $h1)
  (func $maskr (result i32) (local i32 i32)
    block loop
      local.get 0 table.size $r i32.ge_u br_if 1 local.get 0 i32.const 32 i32.ge_u br_if 1
      local.get 1 local.get 0 table.get $r ref.is_null local.get 0 i32.shl i32.or local.set 1
      local.get 0 i32.const 1 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $maskx (result i32) (local i32 i32)
    block loop
      local.get 0 table.size $x i32.ge_u br_if 1 local.get 0 i32.const 32 i32.ge_u br_if 1
      local.get 1 local.get 0 table.get $x ref.is_null local.get 0 i32.shl i32.or local.set 1
      local.get 0 i32.const 1 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $h0 (type $t1)
    block
    end
    i64.const -4118655039651547228
    local.get 0
    local.get 0
    local.get 1
    select
    i32.wrap_i64
    block (result i64 i32)
      global.get $g1
      global.get $g2
      local.get 1
      br_if 0
      drop
      drop
      local.get 0
      local.get 1
    end
    drop
    global.get $g1
    i64.le_s
    i32.const 1
    select
    i32.const 65532
    i32.add
    br_if 0
    return
  )
  (func $h1 (type $t2) (local i64)
    i32.const -2147483648
    global.get $g0
    i32.const -2147483647
    select
    i32.const -113089694
    i32.shr_s
    i32.const 31
    i32.const 1
    i32.or
    i32.rem_s
    i32.extend16_s
    if
      br 0
    end
    global.get $g0
    local.get 1
    local.tee 1
    i64.const 255
    local.tee 1
    local.get 0
    global.get $g1
    i64.const 1
    i64.or
    i64.rem_s
    i64.lt_u
    i32.const 2147483647
    if (result i32)
      global.get $g0
      drop
      global.get $g1
      drop
      i32.const 65532
    else
      global.get $g0
    end
    if (result i32)
      i32.const -129
    else
      i32.const 619048276
    end
    i32.mul
    if (result i64)
      local.get 0
    else
      global.get $g1
    end
    i64.lt_u
    return
  )
  (func $f0 (type $t0) (local i32 i32)
    block
      block (result i32)
        try_table (catch $e2 0) (catch $e0 1)
          i32.const 2
          local.set 1
          loop
            local.get 1
            if
              local.get 1
              i32.const 1
              i32.sub
              local.set 1
              i32.const 2
              ref.null extern
              table.set $x
              global.get $g1
              i32.const 0
              call_indirect $r (type $t2)
              drop
              if (result i64)
                i64.const 32
              else
                local.get 1
                br_if 5
                i32.const 2
                ref.func $h1
                i32.const 2
                table.fill $r
                i64.const -64491168218385440
              end
              global.set $g1
              br 1
            end
          end
          i32.const 3
          local.set 2
          loop
            local.get 2
            if
              local.get 2
              i32.const 1
              i32.sub
              local.set 2
              global.get $g2
              local.get 1
              i32.const 15
              select (result i32)
              local.get 1
              i32.const -32768
              i32.sub
              local.get 0
              i32.const 1398767977
              i32.and
              select (result i32)
              br_if 2
              block
              end
              block
                i32.const 32767
                i32.const 2
                i32.or
                global.set $g2
                i64.const 65
                i32.const 65535
                if (result i64)
                  i64.const -4785233497114844709
                else
                  global.get $g0
                  if
                    i32.const 65535
                    throw $e2
                  end
                  i64.const 1
                end
                i64.extend16_s
                ref.null func
                ref.is_null
                i32.eqz
                br 6
              end
              br 1
            end
          end
          local.get 1
          local.get 2
          i32.add
          global.get $g2
          local.get 2
          i32.const 1
          i32.or
          i32.div_u
          i32.sub
          i64.const 255
          i64.const 0
          i64.xor
          global.get $g1
          global.get $g1
          i64.lt_u
          call_indirect $r (type $t2)
          drop
          i32.shl
          if
            local.get 2
            table.get $r
            i32.const 1
            table.grow $r
            local.set 0
            block (result i32)
              local.get 1
            end
            br_if 3
          end
        end
        br 1
      end
      global.get $g0
      i32.xor
      global.set $g0
    end
    i64.const -1278515938439623104
    global.get $g1
    i32.const -2147483647
  )
  (func (export "run") (param i32) (result i64 i64 i32) (local i64 i64 i32)
    local.get 0
    call $f0
    local.set 3
    local.set 2
    local.set 1
    local.get 1
    local.get 2
    local.get 3
  )
  (func (export "state") (result i32 i64 i32 i32 i32 i32 i32)
    global.get $g0
    global.get $g1
    global.get $g2
    table.size $r
    table.size $x
    call $maskr
    call $maskx
  )
)
(assert_trap (invoke "run" (i32.const 63)) "out of bounds table access")
(assert_return (invoke "state") (i32.const 0x5859bd90) (i64.const 0x00000100000001b3) (i32.const 0x7b7ec1ae) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000000) (i32.const 0x00000000))
(assert_trap (invoke "run" (i32.const 32)) "out of bounds table access")
(assert_return (invoke "state") (i32.const 0x5859bd90) (i64.const 0x00000100000001b3) (i32.const 0x7b7ec1ae) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000000) (i32.const 0x00000000))
(assert_trap (invoke "run" (i32.const -2147483647)) "out of bounds table access")
(assert_return (invoke "state") (i32.const 0x5859bd90) (i64.const 0x00000100000001b3) (i32.const 0x7b7ec1ae) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000000) (i32.const 0x00000000))
