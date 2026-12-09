// The hand palette of MLS7's predicate tests (doc/mlir/PREDS.md, "The tests"; arbace.mlir.preds/find-cases): types,
// attributes and regions in generic form, read by repr/mlir's reader, for the leaves whose values the passing sections of
// the read level do not hold, and the types and attributes ops are built from for the op-level leaves (an op of the
// palette's types, printed and read again). Values need not verify: a predicate's negative value is often invalid IR.
// RUN: mlir-opt %s -split-input-file -allow-unregistered-dialect

// Types: builtin scalars, shaped and function types; the LLVM dialect's; other dialects' implementing builtin interfaces;
// queue 633 M3's dialects' (gpu's C++ types, transform's and test's ODS types; spellings of mlir/test's GPU, Transform and
// IR tests).
"preds.types"() {t = [i1, i8, i16, i32, i64, si32, ui32, i0, index, f16, bf16, f32, f64, f80, f128, tf32, f8E5M2, none,
  complex<f32>, complex<i32>, tuple<i32, f32>, (i32) -> f32, (i32, f32) -> (i1),
  vector<4xf32>, vector<8xf32>, vector<4xi1>, vector<4xi32>, vector<8xi32>, vector<4xi8>, vector<2xf32>, vector<1xf32>,
  vector<[4]xf32>, vector<[8]xf32>, vector<[4]xi1>, vector<4x4xf32>, vector<4x2xf32>, vector<4x8xf32>, vector<f32>, vector<2xi64>,
  vector<4xindex>, vector<4x!llvm.ptr>, vector<2xf16>, vector<3xf32>, vector<16384xf64>, vector<1x1x1x1xf32>, vector<1x1x1x1x1x1xf32>,
  tensor<4xf32>, tensor<2xf32>, tensor<?xf32>, tensor<*xf32>, tensor<4xi1>, tensor<4xi32>, tensor<4x4xf32>, tensor<f32>,
  memref<4xf32>, memref<?xf32>, memref<*xf32>, memref<4xi32>, memref<4x4xf32>, memref<4xf32, 1>, memref<4xi1>,
  memref<4x4xf32, affine_map<(d0, d1) -> (d1, d0)>>, memref<4x4xf32, affine_map<(d0, d1) -> (d0 * 4 + d1 + 2)>>,
  memref<4x4xf32, affine_map<(d0, d1) -> (d0 floordiv 2, d1)>>, memref<?xf32, strided<[1], offset: ?>>,
  !llvm.ptr, !llvm.ptr<1>, !llvm.void, !llvm.func<void ()>, !llvm.func<i32 (i32)>, !llvm.struct<(i32, i1)>,
  !llvm.struct<(f32, i1)>, !llvm.struct<"opaque_s", opaque>, !llvm.struct<(i32)>, !llvm.array<4 x i32>, !llvm.metadata,
  !llvm.label, !llvm.ppc_fp128, !llvm.x86_amx, !llvm.target<"spirv.Image">, !llvm.target<"other.ext">,
  !ptr.ptr<#llvm.address_space<0>>, !test.smpla, !gpu.async.token,
  !gpu.mma_matrix<16x16xf16, "AOp">, !gpu.mma_matrix<16x16xf32, "COp">, !gpu.mma_matrix<16x16xf64, "COp">,
  !gpu.mma_matrix<16x16xsi8, "AOp">, !gpu.mma_matrix<16x16xi32, "COp">, !gpu.mma_matrix<16x16xui8, "AOp">, !gpu.named_barrier,
  !gpu.sparse.dntensor_handle, !gpu.sparse.spmat_handle, !gpu.sparse.spgemmop_handle, !transform.test_dialect_param,
  !test.cmpnd_a<1, !test.smpla, [5, 6]>, !test.cmpnd_inner<42 <1, !test.smpla, [5, 6]>>,
  !test.cmpnd_nested_outer<i <42 <1, !test.smpla, [5, 6]>>>, tuple<i32>]} : () -> ()

// -----

// Attributes: builtin integers, floats, strings, symbols, arrays, dictionaries, elements, dense arrays, maps; enum
// attributes as their integers; the core dialects' attributes; queue 633 M3's dialects' (nvvm, gpu, transform, xevm, test).
"preds.attrs"() {a = 0 : i64, b = 1 : i64, c = 3 : i64, d = 4 : i64, e = -1 : i64, f = 7 : i64, g = 8 : i64, h = 0 : i32, i = 2 : i32,
  j = 5 : i32, k = 1 : i1, l = 0 : i8, m = 16 : i64, n = 3 : index, o = 1 : si32, p = 1.5 : f32, q = 2.0 : f64, r = 0x7FC00000 : f32,
  s = "s", t = @sym, u = @a::@b, v = unit, w = [], x = [1 : i32, 2 : i32], y = [1 : i64, 2 : i64], z = [@a, @b], aa = ["a", "b"],
  ab = [true, false], ac = [i32, f32], ad = {k = 1}, ae = [{k = 1}], af = true, ag = false, ah = i32, ai = (i32) -> (), aj = memref<4xf32>,
  ak = !llvm.func<void ()>, al = dense<[1, 2]> : tensor<2xi32>, am = dense<[1, 2]> : tensor<2xi64>, an = dense<1.0> : tensor<2xf32>,
  ao = dense<[1, 2, 3]> : vector<3xi32>, ap = dense<[1]> : tensor<1xi64>, aq = dense<[1, 2, 3]> : tensor<3xi64>,
  ar = array<i32: 1, 2>, as = array<i64: 1, 2>, at = array<i64: 2, 1>, au = array<i64: 1, 1>, av = array<i16: 1, 2>, aw = array<i16: 2, 2>,
  ax = array<i64: 0, 1>, ay = array<i64: -1, 1>, az = array<i1: true>, ba = array<f32: 1.0>, bb = array<i8: 1>,
  bc = affine_map<(d0) -> (d0)>, bd = affine_set<(d0) : (d0 >= 0)>, be = [affine_map<(d0) -> (d0)>], bf = 1 : i16, bg = 10 : i32,
  bh = 31 : i64, bi = 23 : i64, bj = 16 : i64, bk = 2 : i64, bl = 255 : i64, bm = 9 : i64, bn = 10 : i64, bo = 15 : i64, bp = 22 : i64,
  bq = 3 : i32, br = 4 : i32,
  ca = #llvm.linkage<internal>, cb = #llvm.cconv<ccc>, cc = #llvm.fastmath<fast>, cd = #llvm.framePointerKind<all>,
  ce = #llvm.tailcallkind<tail>, cf = #llvm.uwtableKind<sync>, cg = #llvm.memory_effects<other = none, argMem = none, inaccessibleMem = none, errnoMem = none, targetMem0 = none, targetMem1 = none>,
  ch = #llvm.vscale_range<minRange = 1, maxRange = 16>, ci = #llvm.target_features<["+sse"]>, cj = #llvm<comdat any>,
  ck = #llvm.di_expression<>, cl = #llvm.loop_annotation<disableNonforced = true>, cm = #llvm.dereferenceable<bytes = 8>,
  cn = #llvm.denormal_fpenv<default_output_mode = ieee, default_input_mode = ieee, float_output_mode = ieee, float_input_mode = ieee>, co = #llvm.function_entry_count<entry_count = 1>, cp = #llvm.vec_type_hint<hint = i32>, cq = #llvm.md_const<1 : i32>,
  cr = #llvm.md_string<"s">, cs = #llvm.md_func<@f>, ct = #llvm.md_node<>, cu = #llvm.blockaddress<function = @f, tag = <id = 1>>,
  cv = #llvm.blocktag<id = 1>, cw = #llvm.access_group<id = distinct[0]<>>, cx = #llvm.alias_scope<id = distinct[1]<>, domain = #llvm.alias_scope_domain<id = distinct[2]<>>>,
  cy = [#llvm.access_group<id = distinct[0]<>>], cz = #llvm.tbaa_tag<base_type = #llvm.tbaa_type_desc<id = "c", members = {<#llvm.tbaa_root, 0>}>, access_type = #llvm.tbaa_type_desc<id = "c", members = {<#llvm.tbaa_root, 0>}>, offset = 0>,
  da = [#llvm.tbaa_tag<base_type = #llvm.tbaa_type_desc<id = "c", members = {<#llvm.tbaa_root, 0>}>, access_type = #llvm.tbaa_type_desc<id = "c", members = {<#llvm.tbaa_root, 0>}>, offset = 0>],
  db = #llvm.di_label<scope = #llvm.di_file<"f" in "d">, name = "l">, dc = #llvm.di_local_variable<scope = #llvm.di_file<"f" in "d">, name = "v">, dd = [#llvm.di_global_variable_expression<var = <name = "g", file = #llvm.di_file<"f" in "d">, line = 1, type = #llvm.di_basic_type<tag = DW_TAG_base_type, name = "int">>>],
  dd2 = [#llvm.alias_scope<id = distinct[1]<>, domain = #llvm.alias_scope_domain<id = distinct[2]<>>>],
  ea = #arith.fastmath<fast>, eb = #arith.overflow<nsw>, ec = #index<cmp_predicate slt>, ed = #linalg.elementwise_kind<add>,
  ee = [#linalg.iterator_type<parallel>], ef = #linalg.type_fn<cast_signed>, eg = #ub.poison, eh = #vector.kind<add>,
  ei = [#vector.iterator_type<parallel>], ej = #vector.punctuation<newline>, ek = #vector.punctuation<comma>,
  el = [#gpu.block<x>], em = [#gpu.mask<0>], en = #complex.number<:f32 1.0, 0.0> : complex<f32>, eo = #ptr.address<0> : !ptr.ptr<#llvm.address_space<0>>,
  fa = [#gpu.thread<x>], fb = [i32],
  ga = #nvvm.wgmma_scale_in<one>, gb = #nvvm.wgmma_scale_out<one>, gc = #nvvm.wgmma_type<f16>, gd = #gpu<all_reduce_op add>,
  ge = #gpu<broadcast first_active_lane>, gf = #gpu<mma_element_wise addf>, gg = #gpu<prune_2to4_spmat_flag PRUNE_ONLY>,
  gh = #gpu<shuffle_mode xor>, gi = #gpu<spgemm_work_estimation_or_compute_kind COMPUTE>, gj = #gpu<mat_transpose_mode TRANSPOSE>,
  gk = #transform.test_counting_normal_form, gl = #xevm.store_cache_control<L1uc_L2uc_L3uc>,
  gm = #test.cmpnd_a<1, !test.smpla, [5, 6]>, gn = #test.cmpnd_nested<nested = <1, !test.smpla, [5, 6]>>,
  go = #test.cmpnd_nested_inner<42 <1, !test.smpla, [5, 6]>>, gp = #test.cmpnd_nested_outer<i <42 <1, !test.smpla, [5, 6]>>>,
  gq = #test<enum first>, gr = #test.memref_layout<"hello">} : () -> ()

// -----

// Regions: none, one block, two blocks.
"preds.regions"() ({
}, {
  "preds.op"() : () -> ()
}, {
  "preds.op"() : () -> ()
^bb1:
  "preds.op"() : () -> ()
}) : () -> ()

// -----

// Queue 633 M4's dialects (acc, arm_sme, omp, shard): their types and enum attributes, which the tier's sections do not
// hold (spellings of the dialects' assembly formats; acc's par_dim and par_dims the reader does not read: left).
"preds.m4"() {t = [!acc.data_bounds_ty, !acc.declare_token, !acc.private_type<memref<f32>>],
  ha = #acc<defaultvalue none>, hb = #acc.combined_constructs<kernels_loop>, hc = #acc.device_type<none>,
  hf = #acc.gang_arg_type<Num>, hg = #acc.reduction_operator<add>, ia = #arm_sme.kind<add>, ib = #arm_sme.layout<horizontal>,
  ic = #arm_sme.type_size<byte>, ja = #omp<access_group_modifier(cgroup)>, jb = #omp<bindkind thread>,
  jc = #omp<grainsizetype strict>, jd = #omp<numtaskstype strict>, je = #omp<fallback_modifier(abort)>,
  jf = #omp<order_mod reproducible>, ka = #shard<partial sum>} : () -> ()

// -----

// Queue 633 M4: arm_sme ops for the hand leaves op-candidates does not reach (its cap spends on the attributes before the
// one-off types; it writes the optional operands all present or all absent): an outer product whose result is a tile
// (OuterProductResultTileTypeConstraint's positive, ArmSMEOps.td:694-702), one with lhsMask and no rhsMask (the masks'
// presence, :714), a tile_load with padding and no mask (:327-330). Generic text; they need not verify.
"preds.m4_ops"() ({
^bb0(%a: vector<[4]xf32>, %k: vector<[4]xi1>, %m: memref<?x?xf32>, %i: index, %p: f32):
  %0 = "arm_sme.outerproduct"(%a, %a) <{kind = #arm_sme.kind<add>, operandSegmentSizes = array<i32: 1, 1, 0, 0, 0>}> : (vector<[4]xf32>, vector<[4]xf32>) -> vector<[4]x[4]xf32>
  %1 = "arm_sme.outerproduct"(%a, %a, %k) <{kind = #arm_sme.kind<add>, operandSegmentSizes = array<i32: 1, 1, 1, 0, 0>}> : (vector<[4]xf32>, vector<[4]xf32>, vector<[4]xi1>) -> vector<[4]x[4]xf32>
  %2 = "arm_sme.tile_load"(%m, %i, %i, %p) <{layout = #arm_sme.layout<horizontal>, operandSegmentSizes = array<i32: 1, 2, 1, 0>}> : (memref<?x?xf32>, index, index, f32) -> vector<[4]x[4]xf32>
  "preds.op"() : () -> ()
}) : () -> ()

// -----

// Queue 633 M7's dialects (tier 2's, item 5): values their predicates' leaves need that neither the tier's sections nor
// tier 2's of the same dialects (test/mlir/preds-tier2.tsv) hold: signed and unsigned integers, wide vectors, SPIR-V
// cooperative matrices of more element types, arm tensors with dynamic dimensions, the dialects' types as mlir/test spells
// them (`!wasmssa.funcref`, `!tosa.mxint8`, `!nvgpu.mbarrier.token`), a sparse encoding, a ptr ordering's value.
"preds.m7"() {t = [si1, si4, si8, si16, si64, ui1, ui4, i128, vector<5xf32>, vector<7xf32>, vector<1x1x1x1x1x1x1xf32>,
    vector<1x1x1x1x1x1x1x1xf32>, !spirv.coopmatrix<8x8xf64, Subgroup, MatrixA>,
    !spirv.coopmatrix<8x8xi16, Subgroup, MatrixA>, !spirv.coopmatrix<8x8xi8, Subgroup, MatrixA>,
    !spirv.coopmatrix<8x8xbf16, Subgroup, MatrixA>, !spirv.coopmatrix<8x8xf8E4M3FN, Subgroup, MatrixA>,
    !spirv.coopmatrix<8x8xf8E5M2, Subgroup, MatrixA>, !spirv.arm.tensor<1x1x1x?x?x?xf32>, !spirv.arm.tensor<1x2x3x4x5x6xf32>,
    !spirv.arm.tensor<?x?x?x?x?x?xf32>, !spirv.arm.tensor<?x?x?xbf16>,
    !nvgpu.mbarrier.token, !wasmssa.funcref, !wasmssa.externref, !wasmssa<limit[2:]>, tensor<4x32x!tosa.mxint8>,
    tensor<4x!quant.uniform<i4:f32, 1.0>>],
  ta = i128, tb = !wasmssa.funcref, tc = !wasmssa.externref, fa = 1.0 : bf16, fb = 1.0 : f16, pa = 6 : i32,
  sa = #sparse_tensor.encoding<{map = (d0) -> (d0 : compressed)}>, da = dense<1> : !spirv.arm.tensor<5xi32>} : () -> ()

// -----

// Queue 633 M7: SPIR-V ops for the leaves of its dynamic vector access, which the ops built from the palette do not reach
// (their uniform and one-off typings never pair a vector with its element type). Generic text; they need not verify.
"preds.m7_ops"() ({
^bb0(%v: vector<4xf32>, %f: f32, %i: i32):
  %0 = "spirv.VectorExtractDynamic"(%v, %i) : (vector<4xf32>, i32) -> f32
  %1 = "spirv.VectorInsertDynamic"(%v, %f, %i) : (vector<4xf32>, f32, i32) -> vector<4xf32>
  "preds.op"() : () -> ()
}) : () -> ()
