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
