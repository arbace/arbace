// repr/mlir's samples for the oracle level (doc/mlir/ORACLE.md; queue 633 G): SSA values, results groups, block arguments,
// successors, nested and sibling regions that reuse names, in generic form, so that the judge's alpha-renaming and the controls
// have names to work on (the core tier's sections that read today have almost none). Run by the oracle's bundle as a supplement.
// RUN: mlir-opt %s -split-input-file -allow-unregistered-dialect

%a = "test.const"() {v = 1 : i32} : () -> i32
%b = "test.const"() {v = 2 : i32} : () -> i32
%c = "test.add"(%a, %b) : (i32, i32) -> i32
"test.use"(%c, %a) : (i32, i32) -> ()

// -----

%0:2 = "test.pair"() : () -> (i32, f32)
"test.use2"(%0#1, %0#0) : (f32, i32) -> ()
%x, %y = "test.two"(%0#0) : (i32) -> (i64, i64)
"test.use"(%y, %x) : (i64, i64) -> ()

// -----

"test.region"() ({
  %a = "test.inner"() : () -> i32
  %b = "test.inner3"() : () -> i32
  "test.use"(%a, %b) : (i32, i32) -> ()
}, {
  %a = "test.inner2"() : () -> f32
  "test.use"(%a) : (f32) -> ()
}) : () -> ()

// -----

%outer = "test.def"() : () -> i32
"test.holder"(%outer) ({
  %inner = "test.add"(%outer, %outer) : (i32, i32) -> i32
  "test.use"(%inner, %outer) : (i32, i32) -> ()
}) : (i32) -> ()

// -----

"test.cfg"() ({
^bb0:
  %c = "test.cond"() : () -> i1
  "test.br"()[^bb1, ^bb2] : () -> ()
^bb1(%p: i32, %q: f32):
  "test.use"(%p, %q) : (i32, f32) -> ()
  "test.br"()[^bb2] : () -> ()
^bb2:
  "test.ret"() : () -> ()
}) : () -> ()

// -----

"test.nest"() ({
  %v = "test.k"() : () -> index
  "test.nest2"(%v) ({
    ^entry(%w: index):
    %z = "test.add"(%w, %v) : (index, index) -> index
    "test.yield"(%z) : (index) -> ()
  }) : (index) -> ()
}) : () -> ()
