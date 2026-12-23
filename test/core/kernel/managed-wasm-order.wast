;; managedc's Wasm target keeps Wasm's order of an operation's operands and of its own check (doc/core/SPEC.md §32.50;
;; wasm-diff-1223's fault 2, §22.21): in each function the first operand traps, and so would a later operand or the operation
;; itself; the first trap must win. Go orders calls among themselves, in their lexical order, so a form whose Go text writes a
;; later operand or a check of its own ahead of an operand left in place has its operands bound first (the target's
;; :in-order?): a call through a table or a reference (its callee, the last operand, looked up first: call_indirect,
;; return_call_indirect, call_ref, return_call_ref), select (its condition first; select-bounds is gc 750..799's) and
;; array.new (its length before its value). Then the forms in order already, which passed before the cure too: an if with a
;; parameter, br_if, br_table, table.set, struct.set, array.set, array.new_fixed and a store (the evaluator's step).
(module
  (type $t (func (param i32 i32) (result i32)))
  (type $s (struct (field (mut i32))))
  (type $ai (array (mut i32)))
  (table 4 funcref)
  (memory 1)
  (func $trap (param i32 i32) (result i32) unreachable)
  (func (export "call_indirect") (result i32)
    ref.null i31 i31.get_s
    i32.const 0
    i32.const 5
    call_indirect (type $t))
  (func (export "call_indirect-struct") (result i32)
    ref.null $s struct.get $s 0
    i32.const 0
    i32.const 5
    call_indirect (type $t))
  (func (export "call_indirect-div") (param i32) (result i32)
    i32.const 1 local.get 0 i32.div_u
    i32.const 0
    i32.const 5
    call_indirect (type $t))
  (func (export "return_call_indirect") (result i32)
    ref.null i31 i31.get_s
    i32.const 0
    i32.const 5
    return_call_indirect (type $t))
  (func (export "call_ref") (result i32)
    ref.null i31 i31.get_s
    i32.const 0
    ref.null $t
    call_ref $t)
  (func (export "return_call_ref") (result i32)
    ref.null i31 i31.get_s
    i32.const 0
    ref.null $t
    return_call_ref $t)
  (func (export "select-first") (result i32)
    ref.null $s struct.get $s 0
    i32.const 0
    ref.null i31 i31.get_s
    select)
  (func (export "select-second") (result i32)
    i32.const 0
    ref.null $s struct.get $s 0
    ref.null i31 i31.get_s
    select)
  (func (export "select-cast") (result i32)
    i32.const 1 ref.i31 ref.cast (ref null $s) struct.get $s 0
    i32.const 0
    ref.null i31 i31.get_s
    select)
  (func (export "select-bounds") (result i32)
    ref.null $s struct.get $s 0
    i32.const 0
    array.new_fixed $ai 0 i32.const 6 array.get $ai
    select)
  (func (export "array.new") (result i32)
    ref.null i31 i31.get_s
    ref.null $s struct.get $s 0
    array.new $ai
    array.len)
  (func (export "if-param") (result i32)
    ref.null i31 i31.get_s
    ref.null $s struct.get $s 0
    if (param i32) (result i32)
    else
    end)
  (func (export "br_if") (result i32)
    block (result i32)
      ref.null i31 i31.get_s
      ref.null $s struct.get $s 0
      br_if 0
    end)
  (func (export "br_table") (result i32)
    block (result i32)
      ref.null i31 i31.get_s
      ref.null $s struct.get $s 0
      br_table 0 0
    end)
  (func (export "table.set")
    ref.null i31 i31.get_s
    ref.null func
    table.set 0)
  (func (export "struct.set")
    ref.null $s
    ref.null i31 i31.get_s
    struct.set $s 0)
  (func (export "array.set")
    ref.null $ai
    ref.null i31 i31.get_s
    i32.const 0
    array.set $ai)
  (func (export "array.new_fixed") (result i32)
    ref.null i31 i31.get_s
    ref.null $s struct.get $s 0
    array.new_fixed $ai 2
    array.len)
  (func (export "store")
    ref.null i31 i31.get_s
    ref.null $s struct.get $s 0
    i32.store)
)
(assert_trap (invoke "call_indirect") "null i31 reference")
(assert_trap (invoke "call_indirect-struct") "null structure reference")
(assert_trap (invoke "call_indirect-div" (i32.const 0)) "integer divide by zero")
(assert_trap (invoke "return_call_indirect") "null i31 reference")
(assert_trap (invoke "call_ref") "null i31 reference")
(assert_trap (invoke "return_call_ref") "null i31 reference")
(assert_trap (invoke "select-first") "null structure reference")
(assert_trap (invoke "select-second") "null structure reference")
(assert_trap (invoke "select-cast") "cast failure")
(assert_trap (invoke "select-bounds") "null structure reference")
(assert_trap (invoke "array.new") "null i31 reference")
(assert_trap (invoke "if-param") "null i31 reference")
(assert_trap (invoke "br_if") "null i31 reference")
(assert_trap (invoke "br_table") "null i31 reference")
(assert_trap (invoke "table.set") "null i31 reference")
(assert_trap (invoke "struct.set") "null i31 reference")
(assert_trap (invoke "array.set") "null i31 reference")
(assert_trap (invoke "array.new_fixed") "null i31 reference")
(assert_trap (invoke "store") "null i31 reference")
