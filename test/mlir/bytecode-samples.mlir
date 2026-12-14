// repr/mlir's own samples for the bytecode level (doc/mlir/BYTECODE.md §11; bin/repr-mlir bytecode text samples): the
// native properties the corpora do not reach, in generic form (OptionalProp, ArrayProp of every element, nested arrays
// and optionals, a DefaultValuedProp with a storage default, the test dialect's own C++ properties), each section written
// to bytecode, read back to the same normal form and written again to the same bytes. Queue 633, track L (L4).
// RUN: mlir-opt %s -split-input-file

"test.with_optional_properties"() <{simple = [42], simplei8 = [-3 : i8], simpleui8 = [100 : i8], nonTrivialStorage = ["foo"], hasDefault = [0], nested = [[7]], longSyntax = ["bar"], hasUnit, maybeUnit = [unit]}> : () -> ()

// -----

"test.with_optional_properties"() <{simple = [], simplei8 = [], simpleui8 = [], nonTrivialStorage = [], hasDefault = [], nested = [[]], longSyntax = [], maybeUnit = [false]}> : () -> ()

// -----

"test.with_optional_properties"() <{nested = []}> : () -> ()

// -----

"test.with_array_properties"() <{ints = [1, -2, 3], strings = ["a", "", "c"], nested = [[1 : i32, 2 : i32], [], [-3 : i32]], opt = [[4 : i32, 5 : i32]], explicitOptions = [[6], [], [-7]], explicitUnits = [unit, false, unit], hasDefault = [8, 9]}> : () -> ()

// -----

"test.with_array_properties"() <{ints = [], strings = [], nested = [], opt = [], explicitOptions = [], explicitUnits = []}> : () -> ()

// -----

"test.with_array_properties"() : () -> ()

// -----

"test.op_with_property_predicates"() <{scalar = 1, optional = [2], defaulted = 3, more_constrained = 4, array = [5, 6], non_empty_unconstrained = [-7], non_empty_constrained = [8], non_empty_optional = [[9, 10]], unconstrained = -11}> : () -> ()

// -----

"test.format_optional_prop_dict"() <{a = ["x"], b = 12 : i32}> : () -> ()

// -----

"test.with_nice_properties"() <{prop = {label = "foo bar", value = -3 : i32}}> : () -> ()

// -----

"test.with_wrapped_properties"() <{prop = "content for properties"}> : () -> ()

// -----

"test.with_wrapped_properties2"() <{prop = ""}> : () -> ()

// -----

func.func @ptr_load(%p: !ptr.ptr<#ptr.generic_space>) -> i32 {
  %0 = "ptr.load"(%p) <{alignment = [8]}> : (!ptr.ptr<#ptr.generic_space>) -> i32
  %1 = "ptr.load"(%p) <{alignment = [], volatile_}> : (!ptr.ptr<#ptr.generic_space>) -> i32
  %2 = "ptr.load"(%p) : (!ptr.ptr<#ptr.generic_space>) -> i32
  return %0 : i32
}

// -----

// Use-list orders (L7, DECISION 633-L16): a value used inside an op's region and by the op itself and after it; the parse
// makes the nested use first, so its in-memory order is not the descending use IDs and mlir-opt writes an order.
func.func @uselist_nested(%n: index, %x: i32) -> i32 {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %r = scf.for %i = %c0 to %n step %c1 iter_args(%acc = %x) -> (i32) {
    %y = arith.addi %acc, %x : i32
    scf.yield %y : i32
  }
  %z = arith.addi %r, %x : i32
  return %z : i32
}

// -----

// Use-list orders: forward references (uses of %v before its block): replaceAllUsesWith leaves them in their own order.
func.func @uselist_forward(%a: i32) -> i32 {
  cf.br ^bb2
^bb1:
  %u = arith.addi %v, %v : i32
  %w = arith.muli %v, %u : i32
  return %w : i32
^bb2:
  %v = arith.addi %a, %a : i32
  cf.br ^bb1
}

// -----

// Use-list orders: an op of two results, both with an order (the count of values written), and a block argument's order
// (the block's use-list orders after its arguments).
"foo.region"() ({
^bb0(%x: i32):
  %a:2 = "foo.two"() : () -> (i32, i32)
  "foo.outer"(%a#0, %a#1, %x) ({
    "foo.use"(%a#1, %a#0, %x) : (i32, i32, i32) -> ()
  }) : (i32, i32, i32) -> ()
  "foo.use"(%a#0, %a#1, %x, %x) : (i32, i32, i32, i32) -> ()
}) : () -> ()

// -----

// Use-list orders: six uses, two of them out of place (index pairs, fewer than half the uses moved).
"foo.region"() ({
^bb0(%x: i32):
  "foo.outer"(%x) ({
    "foo.use"(%x) : (i32) -> ()
  }) : (i32) -> ()
  "foo.use"(%x, %x) : (i32, i32) -> ()
  "foo.use"(%x, %x) : (i32, i32) -> ()
}) : () -> ()

// -----

// Use-list orders: eight uses, three of them in a cycle (index pairs that are not a swap, as fewer than 8 / 2 move: the two
// uses inside foo.outer's region are made before it, in their order).
"foo.region"() ({
^bb0(%x: i32):
  "foo.outer"(%x) ({
    "foo.use"(%x) : (i32) -> ()
    "foo.use"(%x) : (i32) -> ()
  }) : (i32) -> ()
  "foo.use"(%x, %x) : (i32, i32) -> ()
  "foo.use"(%x, %x) : (i32, i32) -> ()
  "foo.use"(%x) : (i32) -> ()
}) : () -> ()
