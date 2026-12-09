// repr/mlir's own samples for the read level (doc/mlir/SPEC.md §7; bin/repr-mlir roundtrip samples): every builtin type,
// attribute and location kind and the generic syntax's corners, in generic form, each section read, printed back byte
// for byte in mode :full and its generic print read again to the same forms.
// RUN: mlir-opt %s -split-input-file -allow-unregistered-dialect

"test.types"() {t = [i1, i32, si8, ui16, i007, index, none, token, bf16, f16, tf32, f32, f64, f80, f128]} : () -> ()
"test.floats"() {t = [f8E5M2, f8E4M3, f8E4M3FN, f8E5M2FNUZ, f8E4M3FNUZ, f8E4M3B11FNUZ, f8E3M4, f4E2M1FN, f6E2M3FN, f6E3M2FN, f8E8M0FNU]} : () -> ()
"test.shaped"() {c = complex<f32>, t0 = tuple<>, t2 = tuple<i32, tuple<f32>>, v = vector<4x[8]xf32>, v0 = vector<f32>, vs = vector<[4]x[4]xi1>,
  r = tensor<?x4x0xf32>, u = tensor<*xi8>, e = tensor<4xf32, #enc.sparse<{a = 1}>>, e2 = tensor<4xf32, "enc">,
  m = memref<4x?xf32>, m1 = memref<4xf32, 1>, m2 = memref<4x4xf32, affine_map<(d0, d1) -> (d1, d0)>, #gpu.address_space<workgroup>>,
  m3 = memref<?x?xf32, strided<[?, 1], offset: ?>>, m4 = memref<*xf32, 2>, m5 = memref<0xf32>, m6 = memref<0x4xi8>} : () -> ()
"test.fns"() {f = (i32, f32) -> (), g = () -> ((i32) -> i32), h = (i32) -> (i32, i32), k = (i32) -> (i32)} : () -> ()

// -----

// Integers and floats, with and without their types; hexadecimal spellings.
"test.numbers"() {a = 1, b = -1 : i8, c = 0x10 : i32, d = 007 : i64, e = 1.5, f = -2.0e-3 : f32, g = 0x7FC00000 : f32,
  h = 1.0E+10 : f64, i = true, j = false, k = 340282366920938463463374607431768211455 : i128, l = -0x1 : i64} : () -> ()

// -----

// Strings with escapes, symbol references, units, arrays, dictionaries, quoted keys.
"test.strings"() {"quoted key" = "a\"b\\c\n\t\00\FF", s = "x" : i32, r = @sym, n = @a::@b::@c, q = @"with space"::@x,
  u, u2 = unit, a = [], a2 = [1, [2, "x"], {}], d = {z = 1, a = 2, m}, "i32" = 1, i64, loc} : () -> ()

// -----

// Elements: dense (nested, splat, hex, strings, complex, empty), dense_resource, sparse, the typed dense form, DenseArray.
"test.elements"() {a = dense<[[1, 2], [3, -4]]> : tensor<2x2xi32>, b = dense<1.5> : tensor<4xf32>, c = dense<"0xDEADBEEF"> : tensor<2xi16>,
  d = dense<["a", "b"]> : tensor<2x!opq.string>, e = dense<[(1, 2), (3, 4)]> : tensor<2xcomplex<i32>>, f = dense<> : tensor<0xi32>,
  g = dense<true> : vector<4xi1>, h = dense_resource<blob1> : tensor<4xi32>, i = sparse<[[0, 0], [1, 2]], [1, 5]> : tensor<3x4xi32>,
  j = sparse<> : tensor<4xf32>, k = dense<tensor<2xi32> : [1 : i32, 2 : i32]>, l = array<i32: 1, -2, 0x3>, m = array<f32>, n = array<i1: true, false>,
  o = array<f64: 1.0, -2.5>, p = dense<0x0F> : tensor<i8>, q = dense<[1.0, -0.5]> : tensor<2xf64>} : () -> ()

{-#
  dialect_resources: {
    builtin: {
      blob1: "0x0400000001000000020000000300000004000000"
    }
  }
#-}

// -----

// Affine maps and sets: precedence, parentheses, negation, named dimensions, no dimensions.
#map0 = affine_map<() -> (0)>
#map1 = affine_map<(i, j)[N] -> (i + j * 2, (i + j) * 2, i - (j - N), -i, -(i + 1), i floordiv 4, (i ceildiv N) mod 3, N * i, i - -j)>
#set0 = affine_set<(d0)[s0] : (d0 >= 0, s0 - d0 - 1 >= 0, d0 * 2 == 0)>
#set1 = affine_set<() : ()>
#set2 = affine_set<(d0) : (d0 <= 4)>
"test.affine"() {m = #map1, s = #set0, inline = affine_map<(d0)[s0, s1] -> (d0 + s0 + s1)>} : () -> ()

// -----

// Locations: file, ranges, names, call sites, fused with metadata, unknown, aliases (a trailing location's alias may come later).
#loc0 = loc("a.mlir":1:2)
"test.loc1"() : () -> () loc("a.mlir":1)
"test.loc2"() : () -> () loc("a.mlir":1:2 to 3:4)
"test.loc3"() : () -> () loc("a.mlir":1:2 to :9)
"test.loc4"() : () -> () loc("name"("a.mlir":5:6))
"test.loc5"() : () -> () loc(callsite("callee" at callsite(#loc0 at unknown)))
"test.loc6"() : () -> () loc(fused<"meta">["a.mlir":1:1, unknown])
"test.loc7"() : () -> () loc(fused[])
"test.loc8"() : () -> () loc(#loc9)
"test.loc9"() {l = loc("n")} : () -> () loc(#loc0)
#loc9 = loc(unknown)

// -----

// Aliases of types and attributes, dialect symbols kept opaque, distinct attributes, strided layouts.
!ty = !llvm.struct<(i32, ptr<1>)>
!ty2 = !opq<"opaque data">
#a = #llvm.linkage<internal>
#b = #opq<"x" -> "y">
#c = #dialect.pretty
"test.dialects"() {t = !ty, t2 = !ty2, a = #a, b = #b, c = #c, d = #dialect.x<[1, 2]> : i32, e = !llvm.ptr, f = #foo<{a = (1)}>,
  g = distinct[0]<#a>, h = distinct[1]<>, s0 = strided<[]>, s1 = strided<[1, -2, ?]>, s2 = strided<[4], offset: 0>} : () -> ()

// -----

!ty3 = i32
!fnty = (i32) -> ()
// Operations: results with counts, result numbers, successors with arguments, properties, regions, blocks and their labels.
"test.func"() ({
^bb0(%arg0: i32, %arg1: memref<4xf32> loc("arg.mlir":1:1)):
  %0:2 = "test.two"(%arg0) <{p = [1, 2], q = "s"}> : (i32) -> (i32, f32)
  %1, %2 = "test.pair"(%0#0, %0#1) : (i32, f32) -> (i32, i32)
  "test.br"(%1)[^bb1, ^bb2] : (i32) -> ()
^bb1:  // pred: ^bb0
  "test.region"() ({
    "test.inner"() : () -> ()
  }, {
  }, {
  ^entry(%x: i32):
    "test.yield"(%x) : (i32) -> ()
  }) {attr} : () -> ()
  "test.ret"() : () -> ()
^bb2(%y: i32):
  "test.ret"(%y) : (i32) -> ()
}) {sym_name = "f"} : () -> ()
%c = "test.top"() <{}> : () -> !ty3
"test.alias_fn"(%c) : !fnty

// -----
// A section of comments alone.

// -----

  // Unusual spacing, kept by mode :full.
  %0   =   "test.spaced"( %a ,%b )   {  x=1 ,y = 2:i32 }:(i32,i32)->i32   loc( "s":1 : 2 )

    "test.multi"(%0)
      {a = 1}
      : (i32) -> ()
