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
;; bulk 38
(module
  (type $t0 (func (param i32) (result i64)))
  (memory 1 2)
  (data (i32.const 198) "\78\da\56\93\b4\d4\fc\92\17\11\33\b4\1c\97\41\83\f5")
  (data $d0 "\ab\f9\3e\83\10\f0\a2\4a\8d\e3\23\7a")
  (data $d1 "\ae\ac\5f\86\ad\cb\05\40\65")
  (global $g0 (mut i32) (i32.const 65535))
  (global $g1 (mut i32) (i32.const 1223622630))
  (global $g2 (mut i64) (i64.const -9153277289167617914))
  (global $g3 (mut i64) (i64.const -3417926865177829706))
  (func $sum (result i64) (local i32 i64)
    block loop
      local.get 0 memory.size i32.const 16 i32.shl i32.ge_u br_if 1
      local.get 1 local.get 0 i64.load i64.xor i64.const 1099511628211 i64.mul local.set 1
      local.get 0 i32.const 8 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $f0 (type $t0) (local i32 i64 i64 i32 i32)
    i32.const 3
    local.set 4
    loop (result i64)
      local.get 4
      if
        local.get 4
        i32.const 1
        i32.sub
        local.set 4
        i32.const 204
        i32.const 208
        i32.const 7
        memory.copy
        local.get 1
        local.get 0
        i32.shl
        local.tee 0
        i32.const 0xffff
        i32.and
        global.get $g2
        i64.clz
        i64.extend32_s
        i64.store32 offset=3 align=1
        br 1
      end
      i32.const -644223676
      i32.extend16_s
      if (result i64)
        local.get 2
        global.set $g2
        i32.const 0
        i32.const 0x7ff8
        i32.and
        local.get 0
        i32.store8
        i32.const 3
        local.set 5
        loop (result i64)
          local.get 5
          if
            local.get 5
            i32.const 1
            i32.sub
            local.set 5
            global.get $g1
            i32.const 0x7ff8
            i32.and
            i32.const 256
            i32.store16 offset=4095
            br 1
          end
          global.get $g2
        end
      else
        local.get 3
        local.set 3
        i32.const 255
        i32.const 0x7ff8
        i32.and
        local.get 1
        i32.store
        block (result i64)
          i64.const 2147483647
        end
      end
      memory.size
      i64.extend_i32_u
      i64.xor
    end
    i64.ctz
    return
  )
  (func (export "run") (param i32) (result i64) (local i64)
    local.get 0
    call $f0
    local.set 1
    local.get 1
  )
  (func (export "state") (result i32 i32 i64 i64 i64)
    global.get $g0
    global.get $g1
    global.get $g2
    global.get $g3
    call $sum
  )
)
(assert_return (invoke "run" (i32.const 276047550)) (i64.const 0x0000000000000000))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i32.const 0x48eeffe6) (i64.const 0x0000000000000000) (i64.const 0xd09115a004cf9eb6) (i64.const 0x171682becb7ac5fa))
(assert_return (invoke "run" (i32.const 2)) (i64.const 0x0000000000000000))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i32.const 0x48eeffe6) (i64.const 0x0000000000000000) (i64.const 0xd09115a004cf9eb6) (i64.const 0x5af458b68b7ac5fa))
(assert_return (invoke "run" (i32.const -1964994202)) (i64.const 0x0000000000000000))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i32.const 0x48eeffe6) (i64.const 0x0000000000000000) (i64.const 0xd09115a004cf9eb6) (i64.const 0x5af458b68b7ac5fa))
;; ref 44
(module
  (type $t0 (func (param i64 i32) (result i64 i32)))
  (type $t1 (func (param i32 i32) (result i64)))
  (type $t2 (func (param i64) (result i32)))
  (type $t3 (func (param i32 i64) (result i64)))
  (tag $e0)
  (tag $e1 (param i64))
  (global $g0 (mut i32) (i32.const 65532))
  (global $g1 (mut i64) (i64.const -935175854516241000))
  (global $g2 (mut i64) (i64.const -4294967296))
  (table $r 5 6 funcref)
  (table $x 1 2 externref)
  (elem (table $r) (i32.const 0) func $h1 $h0 $h1 $h1 $h0)
  (elem $p func $h0 $h0)
  (elem declare func $h2)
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
  (func $h0 (type $t1) (local exnref)
    block
      block (result i64)
        try_table (catch $e1 0) (catch $e0 1)
          block (result i32)
            block
              block (result i64 exnref)
                try_table (catch_ref $e1 0) (catch $e0 1)
                  local.get 0
                  br_if 0
                  i32.const -1268524957
                  local.set 0
                end
                br 1
              end
              local.set 2
              i32.wrap_i64
              global.get $g0
              i32.xor
              global.set $g0
              block (result i32 i32)
                local.get 0
                local.get 0
              end
              drop
              if
                local.get 2
                throw_ref
              end
            end
            block
              block (result i64)
                try_table (catch $e1 0) (catch $e0 1)
                  i64.const 255
                  global.get $g0
                  br_if 1
                  drop
                  local.get 0
                  global.set $g0
                end
                br 1
              end
              i32.wrap_i64
              global.get $g0
              i32.xor
              global.set $g0
            end
            global.get $g0
          end
          br_if 2
        end
        br 1
      end
      i32.wrap_i64
      global.get $g0
      i32.xor
      global.set $g0
    end
    global.get $g2
  )
  (func $h1 (type $t2) (local i32 i32)
    i32.const 0
    if (result i64)
      global.get $g2
      i32.const -1107799989
      br_if 0
    else
      global.get $g0
      i32.const 32767
      br_if 1
      drop
      throw $e0
    end
    i32.wrap_i64
    if (result i32)
      i32.const 2
      local.set 1
      loop
        local.get 1
        if
          local.get 1
          i32.const 1
          i32.sub
          local.set 1
          i32.const 1
          local.set 2
          loop
            local.get 2
            if
              local.get 2
              i32.const 1
              i32.sub
              local.set 2
              local.get 0
              local.set 0
              i64.const 9223372036854775807
              global.set $g1
              br 1
            end
          end
          br 1
        end
      end
      local.get 1
    else
      i32.const -2147483648
    end
    local.get 2
    i32.rem_u
    br 0
  )
  (func $h2 (type $t3) (local i64 exnref)
    global.get $g0
    local.set 0
    block
      block
        try_table (catch $e0 0) (catch_all 1)
          block
            br 1
          end
          block
            block (result i64 exnref)
              try_table (catch_ref $e1 0) (catch_all 1) (catch $e0 1)
                local.get 1
                i64.extend32_s
                local.get 0
                local.tee 0
                br_if 6
                i32.const 1073741824
                i32.extend8_s
                local.get 0
                i32.popcnt
                i32.shr_u
                br_if 6
                drop
                i32.const 15
                local.set 0
              end
              br 1
            end
            local.set 3
            i32.wrap_i64
            global.get $g0
            i32.xor
            global.set $g0
            local.get 0
            local.get 0
            i32.or
            if (result i32)
              local.get 0
            else
              local.get 0
            end
            local.get 0
            i32.const -68667663
            select
            if
              local.get 3
              throw_ref
            end
          end
        end
        br 1
      end
    end
    local.get 2
  )
  (func $f0 (type $t0) (local i32 i64 funcref funcref i32)
    i32.const 32760
    i32.const 33
    if (result i32)
      i32.const 65536
      global.set $g0
      local.get 1
    else
      i32.const 1482936867
      drop
      local.get 3
      i32.const 0
      local.get 1
      br_if 1
      drop
      drop
      global.get $g0
    end
    i32.shr_u
    local.get 4
    i32.const 0
    table.grow $r
    local.get 2
    i32.shr_s
    i32.const 1
    i32.or
    i32.rem_u
    if (result i32)
      block
        ref.func $h0
        i32.const 1
        table.grow $r
        global.set $g0
        i32.const 65535
        i32.const 63
        i32.rotr
        if
          throw $e0
        end
      end
      i32.const 2
      local.set 6
      loop (result i64)
        local.get 6
        if
          local.get 6
          i32.const 1
          i32.sub
          local.set 6
          local.get 1
          global.set $g0
          br 1
        end
        block (result i64 i32)
          elem.drop $p
          local.get 0
          local.get 1
        end
        drop
      end
      local.get 3
      i32.const 7
      select (result i64)
      global.get $g0
      i32.const 15
      br_table 1
    else
      local.get 6
    end
    ref.null extern
    table.set $x
    i64.const 63
    local.get 1
  )
  (func (export "run") (param i64 i32) (result i64 i32) (local i64 i32)
    local.get 0
    local.get 1
    call $f0
    local.set 3
    local.set 2
    local.get 2
    local.get 3
  )
  (func (export "state") (result i32 i64 i64 i32 i32 i32 i32)
    global.get $g0
    global.get $g1
    global.get $g2
    table.size $r
    table.size $x
    call $maskr
    call $maskx
  )
)
(assert_return (invoke "run" (i64.const -4294967296) (i32.const 2)) (i64.const 0x000000000000003f) (i32.const 0x00000002))
(assert_return (invoke "state") (i32.const 0x00010000) (i64.const 0xf3059683dd097d98) (i64.const 0xffffffff00000000) (i32.const 0x00000005) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000001))
(assert_return (invoke "run" (i64.const 8926247051817970058) (i32.const 33)) (i64.const 0x000000000000003f) (i32.const 0x00000021))
(assert_return (invoke "state") (i32.const 0x00010000) (i64.const 0xf3059683dd097d98) (i64.const 0xffffffff00000000) (i32.const 0x00000005) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000001))
(assert_return (invoke "run" (i64.const 2) (i32.const 64)) (i64.const 0x000000000000003f) (i32.const 0x00000040))
(assert_return (invoke "state") (i32.const 0x00010000) (i64.const 0xf3059683dd097d98) (i64.const 0xffffffff00000000) (i32.const 0x00000005) (i32.const 0x00000001) (i32.const 0x00000000) (i32.const 0x00000001))
