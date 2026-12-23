;; wasm-diff (arbace.kernel.wasmdiff): a module a seed, each command asserting what wai's run gave
;; around 10
(module
  (type $t0 (func (param i32) (result i64 i64)))
  (type $t1 (func (param i32 i32 i32) (result i32)))
  (type $t2 (func (param i32 i64 i32) (result i64 i64 i32)))
  (memory 1 2)
  (data (i32.const 56) "\d4\84\e6\af\3a\c6\70\18\0f\45\fe\ba\b4\05\ed\7a\37\03\f1\56\b3\1d\5d\11\e1\28\cb\1e\01\84\7a\06\de\04\1c\76\d3\0e\91\0b\ec\ea\ed\86\9c\cf\91\86\32")
  (global $g0 (mut i32) (i32.const 100))
  (table 3 funcref)
  (elem (i32.const 0) $f0 $f1 $f2)
  (func $sum (result i64) (local i32 i64)
    block loop
      local.get 0 memory.size i32.const 16 i32.shl i32.ge_u br_if 1
      local.get 1 local.get 0 i64.load i64.xor i64.const 1099511628211 i64.mul local.set 1
      local.get 0 i32.const 8 i32.add local.set 0 br 0
    end end
    local.get 1)
  (func $f0 (type $t0) (local i64 i32 i32 i32 i32)
    i32.const 2
    local.set 4
    loop
      local.get 4
      if
        local.get 4
        i32.const 1
        i32.sub
        local.set 4
        local.get 2
        if (result i32)
          i32.const 65532
          global.set $g0
          i64.const 6124458451236637277
          drop
          local.get 3
        else
          i64.const 4294967295
          local.set 1
          i32.const 32
        end
        local.tee 3
        i32.ctz
        if
        end
        i32.const 1
        memory.grow
        drop
        i32.const 2
        local.set 5
        loop
          local.get 5
          if
            local.get 5
            i32.const 1
            i32.sub
            local.set 5
            global.get $g0
            global.get $g0
            i32.const 2
            select
            i32.const 0x7ff8
            i32.and
            i32.load16_u align=2
            global.set $g0
            local.get 2
            if (result i64)
              local.get 4
              local.set 3
              global.get $g0
              br_table 4 3
            else
              i32.const -2147483647
              i32.const 0x7ff8
              i32.and
              local.get 1
              i64.store align=4
              local.get 1
            end
            i64.extend8_s
            drop
            local.get 1
            i64.eqz
            if
            else
            end
            br 1
          end
        end
        br 1
      end
    end
    local.get 1
    i64.const 1047409596479656116
  )
  (func $f1 (type $t1) (local i32 i64 i32)
    block (result i32)
      global.get $g0
      global.get $g0
      global.get $g0
      i32.shr_u
      call $f0
      drop
      drop
    end
    if (result i32)
      local.get 0
      call $f0
      drop
      drop
      i32.const 1484667919
      global.get $g0
      i32.div_s
      i32.const 32760
      local.get 1
      i32.gt_s
      i32.const 1
      i32.or
      i32.div_s
      if (result i32)
        local.get 4
        drop
        local.get 2
        local.get 2
        i32.or
        local.set 0
        local.get 5
        i32.load8_u align=1
        i32.const -129
        call $f0
        drop
        drop
        i32.clz
        br 2
      else
        local.get 0
        global.get $g0
        br_if 2
        if
          i32.const 65532
          local.tee 5
          br 3
        end
        i32.const 33
        local.get 0
        i32.or
        call $f0
        drop
        drop
        local.get 0
        i32.const 0x7ff8
        i32.and
        i32.load8_s offset=7
        global.get $g0
        call $f0
        drop
        drop
        global.get $g0
        local.get 2
        call $f0
        drop
        drop
        i32.shl
        return
      end
      i32.const 0
      br_table 1
    else
      memory.size
      global.set $g0
      local.get 0
      global.get $g0
      i32.const 16
      call $f0
      drop
      drop
      if (result i32)
        local.get 0
        if (result i32)
          local.get 5
          call $f0
          drop
          drop
          i32.const -394705982
          global.set $g0
          global.get $g0
          br 3
        else
          global.get $g0
          global.set $g0
          i32.const 2147483647
          call $f0
          drop
          drop
          local.get 0
        end
      else
        global.get $g0
        call $f0
        drop
        drop
        local.get 4
        drop
        global.get $g0
        i32.const -129
        br_if 2
        i32.const 0
        br_table 0 0
      end
      br_if 1
    end
    if
    else
    end
    global.get $g0
  )
  (func $f2 (type $t2) (local i64)
    global.get $g0
    local.get 0
    i32.const 0x7ff8
    i32.and
    i64.load32_u
    local.get 2
    call $f0
    drop
    drop
    i64.eqz
    i32.ctz
    i32.const 1165316628
    i32.const 0x7ff8
    i32.and
    i32.load16_u
    local.get 2
    local.get 2
    global.get $g0
    call $f1
    drop
    local.get 2
    i32.const 2
    i32.ge_u
    global.get $g0
    local.get 0
    i32.xor
    call $f1
    i32.clz
    block (result i32 i32)
      local.get 3
      i64.const -459222395287036262
      i64.shl
      local.set 1
      local.get 3
      local.get 1
      i64.rotr
      i64.popcnt
      memory.size
      i32.const 0
      call_indirect (type $t0)
      drop
      global.get $g0
      local.get 3
      i64.eqz
      i32.const 255
      i32.load8_s align=1
      local.get 0
      global.get $g0
      local.get 2
      call $f1
      drop
      select
      global.get $g0
      global.get $g0
      global.get $g0
      select (result i32)
      br_table 1 1
    end
    drop
    call $f1
    drop
    local.get 2
    global.get $g0
    call $f1
    drop
    local.get 3
    i64.const 9223372036854775807
    local.get 2
  )
  (func (export "run") (param i32 i64 i32) (result i64 i64 i32) (local i64 i64 i32)
    local.get 0
    local.get 1
    local.get 2
    call $f2
    local.set 5
    local.set 4
    local.set 3
    local.get 3
    local.get 4
    local.get 5
  )
  (func (export "state") (result i32 i64)
    global.get $g0
    call $sum
  )
)
(assert_return (invoke "run" (i32.const -129) (i64.const -1) (i32.const -2147483647)) (i64.const 0x0000000000000000) (i64.const 0x00000000ffffffff) (i32.const 0x00000001))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i64.const 0xcf89ef73c50b6cf8))
(assert_return (invoke "run" (i32.const 32767) (i64.const 7) (i32.const 8)) (i64.const 0x0000000000000000) (i64.const 0x00000000ffffffff) (i32.const 0x00000001))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i64.const 0xcf89ef73c50b6cf8))
(assert_return (invoke "run" (i32.const 1815262606) (i64.const -614641802288987437) (i32.const -128)) (i64.const 0x0000000000000000) (i64.const 0x00000000ffffffff) (i32.const 0x00000001))
(assert_return (invoke "state") (i32.const 0x0000ffff) (i64.const 0xcf89ef73c50b6cf8))
