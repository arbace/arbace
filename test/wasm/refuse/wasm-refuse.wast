;; wasm-refuse-1225: 150 faulty modules and 10 controls (test/wasm/refuse/cases.edn: each one's fault, its expectation
;; and the clause at the spec's pin spec-wg-3.0), written by test/wasm/refuse/gen.ae; judged by bin/repr-wasm wast.
;; Chromium 159's WebAssembly.validate agreed on each that has bytes (2026-12-25).

;; enc-01: local.get's index in 6 bytes (B 5.1 BuN(32): at most ceil(32/7) = 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0e\01\0c\01\01\7f\20\80\80\80\80\80\00\1a\0b") "integer representation too long")

;; enc-02: local.get's index, 5th byte 0x10 (an unused bit) (B 5.1 BuN(32): the 5th byte is BuN(4), n < 2^4)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0d\01\0b\01\01\7f\20\80\80\80\80\10\1a\0b") "integer too large")

;; enc-03: br's label index in 6 bytes (B 5.1 BuN(32): at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0e\01\0c\00\02\40\0c\80\80\80\80\80\00\0b\0b") "integer representation too long")

;; enc-04: br_table's target count, 5th byte 0x70 (B 5.1 Blist's u32, 5th byte < 2^4)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\10\01\0e\00\02\40\41\00\0e\80\80\80\80\70\00\0b\0b") "integer too large")

;; enc-05: call's function index in 6 bytes (B 5.1 BuN(32): at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0b\01\09\00\10\80\80\80\80\80\00\0b") "integer representation too long")

;; enc-06: call_indirect's type index, 5th byte 0x10 (B 5.1 BuN(32): 5th byte < 2^4)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\04\04\01\70\00\01\0a\0d\01\0b\00\41\00\11\80\80\80\80\10\00\0b") "integer too large")

;; enc-07: global.get's index in a global's initializer in 6 bytes (B 5.1 BuN(32): at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\06\10\02\7f\00\41\00\0b\7f\00\23\80\80\80\80\80\00\0b") "integer representation too long")

;; enc-08: i32.const's 5th byte 0x4f (sign bits differ) (B 5.1 BsN(32): the 5th byte is BsN(4), in 0x00-0x07 or 0x78-0x7f)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\06\0a\01\7f\00\41\ff\ff\ff\ff\4f\0b") "integer too large")

;; enc-09: i64.const in 11 bytes (B 5.1 BsN(64): at most ceil(64/7) = 10 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\06\10\01\7e\00\42\80\80\80\80\80\80\80\80\80\80\00\0b") "integer representation too long")

;; enc-10: i64.const's 10th byte 0x02 (B 5.1 BsN(64): the 10th byte is BsN(1), 0x00 or 0x7f)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\06\0f\01\7e\00\42\80\80\80\80\80\80\80\80\80\02\0b") "integer too large")

;; enc-11: i64.const's 10th byte 0x01, in code (B 5.1 BsN(64): the 10th byte 0x00 or 0x7f)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\10\01\0e\00\42\80\80\80\80\80\80\80\80\80\01\1a\0b") "integer too large")

;; enc-12: a block's type index as s33 in 6 bytes (B 5.3 Bblocktype's Bs33: at most ceil(33/7) = 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0c\01\0a\00\02\80\80\80\80\80\00\0b\0b") "integer representation too long")

;; enc-13: a block's s33 type, 5th byte 0x10 (B 5.1 BsN(33): the 5th byte is BsN(5), in 0x00-0x0f or 0x70-0x7f)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0b\01\09\00\02\80\80\80\80\10\0b\0b") "integer too large")

;; enc-14: i32.load's alignment flags in 6 bytes (B 5.3 Bmemarg's u32 flags: at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0f\01\0d\00\41\00\28\80\80\80\80\80\00\00\1a\0b") "integer representation too long")

;; enc-15: memarg flags 128 (B 5.3 Bmemarg: n < 2^6, or 2^6 <= n < 2^7 with a memidx (decode.ml: malformed memop flags))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0b\01\09\00\41\00\28\80\01\00\1a\0b") "malformed memop flags")

;; enc-16: an i32 memory's offset 2^32 (B 5.3 Bmemarg's offset Bu32 at the pin: 5th byte < 2^4 (valid.ml reads a u64 and says offset out of range: refused either way))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0e\01\0c\00\41\00\28\02\80\80\80\80\10\1a\0b") "integer too large")

;; enc-17: an i64 memory's minimum, 10th byte 0x02 (B 5.2 Blimits' Bu64: the 10th byte is BuN(1), < 2)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\0c\01\04\80\80\80\80\80\80\80\80\80\02") "integer too large")

;; enc-18: a data segment's kind in 6 bytes (B 5.4 Bdata's u32 kind: at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0b\0b\01\80\80\80\80\80\00\41\00\0b\00") "integer representation too long")

;; enc-19: a code entry's size in 6 bytes (B 5.4 Bcode's len Bu32: at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\09\01\82\80\80\80\80\00\00\0b") "integer representation too long")

;; enc-20: ref.func's index, 5th byte 0x10 (B 5.1 BuN(32): 5th byte < 2^4)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0b\01\09\00\d2\80\80\80\80\10\1a\0b") "integer too large")

;; enc-21: table.get's table index in 6 bytes (B 5.1 BuN(32): at most 5 bytes)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\04\04\01\70\00\01\0a\0e\01\0c\00\41\00\25\80\80\80\80\80\00\1a\0b") "integer representation too long")

;; enc-22: a tag's type index, 5th byte 0x10 (B 5.2 Btagtype's Btypeidx: 5th byte < 2^4)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\0d\07\01\00\80\80\80\80\10") "integer too large")

;; sec-01: the function section before the type section (B 5.4 Bmodule: the sections in their order)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\03\02\01\00\01\04\01\60\00\00\0a\04\01\02\00\0b") "unexpected content after last section")

;; sec-02: two type sections (B 5.4 Bmodule: each section at most once)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\01\04\01\60\00\00\03\02\01\00\0a\04\01\02\00\0b") "unexpected content after last section")

;; sec-03: two memory sections (B 5.4 Bmodule: each section at most once)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\05\03\01\00\01") "unexpected content after last section")

;; sec-04: the data count section after code (B 5.4 Bmodule: the data count section before the code section)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\04\01\02\00\0b\0c\01\01\0b\03\01\01\00") "unexpected content after last section")

;; sec-05: the tag section after the global section (B 5.4 Bmodule: the tag section between memory and global)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\06\06\01\7f\00\41\00\0b\0d\03\01\00\00") "unexpected content after last section")

;; sec-06: the tag section before the memory section (B 5.4 Bmodule: the tag section after memory)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\0d\03\01\00\00\05\03\01\00\01") "unexpected content after last section")

;; sec-07: the data count section before the element section (B 5.4 Bmodule: element before data count)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0c\01\00\09\04\01\01\00\00\0a\04\01\02\00\0b") "unexpected content after last section")

;; sec-08: the start section after the element section (B 5.4 Bmodule: start before element)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\09\04\01\01\00\00\08\01\00\0a\04\01\02\00\0b") "unexpected content after last section")

;; sec-09: the export section before the global section (B 5.4 Bmodule: global before export)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\07\01\00\06\01\00") "unexpected content after last section")

;; sec-10: a custom section's size past the module's end (B 5.4 Bsection_: len bytes follow (decode.ml: length out of bounds))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\00\10\01\61") "length out of bounds")

;; sec-11: a custom section's name length past its section (bytes follow) (B 5.4 Bcustom: its Bname inside the section's len)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\00\02\05\61\01\04\01\60\00\00") "unexpected end of section or function")

;; sec-12: a custom section of size 0 (B 5.4 Bcustom = Bname Bbyte*: a name is required)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\00\00") "unexpected end of section or function")

;; sec-13: a custom section between type and function, its size past the end (B 5.4 Bsection_: len bytes follow)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\00\20\01\61\03\02\01\00\0a\04\01\02\00\0b") "length out of bounds")

;; sec-14: data count 2, one segment (B 5.4 Bmodule: n = |data*|)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0c\01\02\0b\03\01\01\00") "data count and data section have inconsistent lengths")

;; sec-15: data count 1, no data section (B 5.4 Bmodule: n = |data*| (no data section: 0))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0c\01\01") "data count and data section have inconsistent lengths")

;; sec-16: data count 0, one segment (B 5.4 Bmodule: n = |data*|)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0c\01\00\0b\03\01\01\00") "data count and data section have inconsistent lengths")

;; sec-17: two data count sections (B 5.4 Bmodule: Bdatacntsec at most once)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0c\01\01\0c\01\01\0b\03\01\01\00") "unexpected content after last section")

;; sec-18: data.drop in a block of the second function, no data count (B 5.4 Bmodule: n? =/= eps or dataidx_funcs(func*) = eps)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\03\02\00\00\05\03\01\00\01\0a\0d\02\02\00\0b\08\00\02\40\fc\09\00\0b\0b\0b\03\01\01\00") "data count section required")

;; sec-19: a section id 14 (B 5.4 Bmodule: section ids 0-13 (decode.ml: malformed section id))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\0e\00") "malformed section id")

;; sec-20: the type section's size one past its content (B 5.4 Bsection_: len = ||BX|| (decode.ml: section size mismatch))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\05\01\60\00\00\03\02\01\00\0a\04\01\02\00\0b") "section size mismatch")

;; nam-01: an export's name 0xff (B 5.1 Bname: b* = utf8(name))
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\05\01\01\ff\00\00\0a\04\01\02\00\0b") "malformed UTF-8 encoding")

;; nam-02: an export's name the overlong c0 80 (B 5.1 Bname: utf8 has no overlong form)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\06\01\02\c0\80\00\00\0a\04\01\02\00\0b") "malformed UTF-8 encoding")

;; nam-03: an export's name the surrogate ed a0 80 (B 5.1 Bname: no utf8 of U+D800-U+DFFF)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\07\01\03\ed\a0\80\00\00\0a\04\01\02\00\0b") "malformed UTF-8 encoding")

;; nam-04: an export's name f4 90 80 80 (U+110000) (B 5.1 Bname: characters below U+110000)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\08\01\04\f4\90\80\80\00\00\0a\04\01\02\00\0b") "malformed UTF-8 encoding")

;; nam-05: an export's name the truncated e2 82 (B 5.1 Bname: whole sequences)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\06\01\02\e2\82\00\00\0a\04\01\02\00\0b") "malformed UTF-8 encoding")

;; nam-06: an import's module name a lone continuation 80 (B 5.1 Bname)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\02\07\01\01\80\01\66\00\00") "malformed UTF-8 encoding")

;; nam-07: an import's field name the overlong e0 80 80 (B 5.1 Bname: no overlong form)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\02\09\01\01\6d\03\e0\80\80\00\00") "malformed UTF-8 encoding")

;; nam-08: a custom section's name 0xff (B 5.4 Bcustom = Bname Bbyte*)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\00\02\01\ff") "malformed UTF-8 encoding")

;; nam-09: the name section's function name 0xff (A custom.rst: errors in a custom section's data must not invalidate the module)
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\04\01\02\00\0b\00\0b\04\6e\61\6d\65\01\04\01\00\01\ff")

;; nam-10: the name section's subsections 1 then 0 (A custom.rst: a name section's errors are not the module's)
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\04\01\02\00\0b\00\0f\04\6e\61\6d\65\01\04\01\00\01\66\00\02\01\6d")

;; nam-11: a text export name \ff (T 6.1 Tname: b* = utf8(c*))
(assert_malformed (module quote "(func (export \"\\ff\"))") "malformed UTF-8 encoding")

;; nam-12: a text import module name, a surrogate in escapes (T 6.1 Tname: b* = utf8(c*))
(assert_malformed (module quote "(import \"\\ed\\a0\\80\" \"f\" (func))") "malformed UTF-8 encoding")

;; nam-13: \u{110000} (T 6.1 Tstringchar: \u{n} with n < 0x110000)
(assert_malformed (module quote "(func (export \"\\u{110000}\"))") "malformed UTF-8 codepoint")

;; nam-14: \u{d800} (T 6.1 Tstringchar: \u{n} not a surrogate)
(assert_malformed (module quote "(func (export \"\\u{d800}\"))") "malformed UTF-8 codepoint")

;; typ-01: untyped select, a funcref operand over a bottom one (V 2.3 select-impl: t <: numtype or vectype (A algorithm: is_num(t1)))
(assert_invalid (module (func (result i32) unreachable (ref.null func) (i32.const 0) select)) "type mismatch: instruction requires numeric or vector type but stack has (ref null func)")

;; typ-02: untyped select of i32 and i64 after unreachable (V 2.3 select-impl: t t i32)
(assert_invalid (module (func unreachable (i32.const 0) (i64.const 0) (i32.const 0) select drop)) "type mismatch: instruction requires [i64 i64 i32] but stack has [i32 i64 i32]")

;; typ-03: select's condition i64 over a bottom stack (V 2.3 select: the condition i32)
(assert_invalid (module (func unreachable (i64.const 0) select drop)) "type mismatch: instruction requires [bot bot i32] but stack has [bot bot i64]")

;; typ-04: typed select i32 with an f32 operand after unreachable (V 2.3 select-expl: t t i32 -> t)
(assert_invalid (module (func unreachable (f32.const 0) (i32.const 0) (select (result i32)) drop)) "type mismatch: instruction requires [i32 i32 i32] but stack has [bot f32 i32]")

;; typ-05: untyped select of v128 and i32 (V 2.3 select-impl: one t for both (A: both num or both vec))
(assert_invalid (module (func unreachable (v128.const i64x2 0 0) (i32.const 1) (i32.const 0) select drop)) "type mismatch: instruction requires [i32 i32 i32] but stack has [v128 i32 i32]")

;; typ-06: typed select externref where funcref is the result (V 2.3 select-expl, the function's result)
(assert_invalid (module (func (result funcref) unreachable (select (result externref)))) "type mismatch: instruction requires [(ref null func)] but stack has [(ref null extern)]")

;; typ-07: br_table over labels of arities 2 and 1 after unreachable (V 2.3 br_table: one t* for every label (A: label arities equal))
(assert_invalid (module (func (result i32) (block (result i32) (block (result i32 i32) unreachable (br_table 0 1)) drop))) "type mismatch: instruction requires [i32 i32] but stack has [bot]")

;; typ-08: br_table's i32 operand to an f32 label after unreachable (V 2.3 br_table: t* <: each label's type)
(assert_invalid (module (func (block (result f32) (block (result i32) unreachable (i32.const 0) (i32.const 0) (br_table 0 1)) drop (f32.const 0)) drop)) "type mismatch: instruction requires [f32] but stack has [i32]")

;; typ-09: br_table's i64 operand to a loop of param i32 (V 2.3 br_table: a loop's label is its parameters)
(assert_invalid (module (func (i32.const 0) (loop (param i32) drop (block (result i64) (i64.const 0) (i32.const 0) (br_table 0 1)) drop))) "type mismatch: instruction requires [i32] but stack has [i64]")

;; typ-10: br_table's default label 2 of 2 after unreachable (V 2.3 br_table: C.LABELS[l] exists)
(assert_invalid (module (func (block unreachable (br_table 0 2)))) "unknown label 2")

;; typ-11: br_table's nullable funcref to a (ref func) label (V 2.3 br_table: t* <: (ref func))
(assert_invalid (module (func (block (result (ref func)) (block (result funcref) (ref.null func) (i32.const 0) (br_table 0 1)) unreachable) drop)) "type mismatch: instruction requires [(ref func)] but stack has [(ref null func)]")

;; typ-12: v128.load16_lane align=4 (V 2.3 vload_lane: 2^align <= N/8)
(assert_invalid (module (memory 1) (func (drop (v128.load16_lane align=4 0 (i32.const 0) (v128.const i64x2 0 0))))) "alignment must not be larger than natural")

;; typ-13: v128.load32_zero align=8 (V 2.3 vload zero: 2^align <= N/8)
(assert_invalid (module (memory 1) (func (drop (v128.load32_zero align=8 (i32.const 0))))) "alignment must not be larger than natural")

;; typ-14: v128.load8x8_s align=16 (V 2.3 vload shape: 2^align <= M/8 * N)
(assert_invalid (module (memory 1) (func (drop (v128.load8x8_s align=16 (i32.const 0))))) "alignment must not be larger than natural")

;; typ-16: typed select of no types after unreachable (V 2.3 select-expl: one t (valid.ml: invalid result arity))
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\07\01\05\00\00\1c\00\0b") "invalid result arity other than 1 is not (yet) allowed")

;; typ-17: typed select of two types after unreachable (V 2.3 select-expl: one t)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\09\01\07\00\00\1c\02\7f\7f\0b") "invalid result arity other than 1 is not (yet) allowed")

;; typ-18: untyped select, a funcref operand after unreachable (binary) (V 2.3 select-impl: t <: numtype or vectype)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0b\01\09\00\00\d0\70\41\00\1b\1a\0b") "type mismatch: instruction requires numeric or vector type but stack has (ref null func)")

;; typ-19: i32.load16_u align 4 through flags 0x42 (memidx 0) (V 2.3 load pack: 2^align <= 16/8)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0b\01\09\00\41\00\2f\42\00\00\1a\0b") "alignment must not be larger than natural")

;; typ-20: i32.load align 2^63 (V 2.3 load: 2^align <= 4 (valid.ml: 1 lsl align >= 1 too))
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0a\01\08\00\41\00\28\3f\00\1a\0b") "alignment must not be larger than natural")

;; typ-21: i32.load align 2^63 with memidx 0 (flags 0x7f) (V 2.3 load: 2^align <= 4)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0b\01\09\00\41\00\28\7f\00\00\1a\0b") "alignment must not be larger than natural")

;; idx-01: an i32 address into an i64 memory (V 2.3 load: at -> t, at the memory's addrtype)
(assert_invalid (module (memory i64 1) (func (drop (i32.load (i32.const 0))))) "type mismatch: instruction requires [i64] but stack has [i32]")

;; idx-02: an i64 address into an i32 memory (V 2.3 load: at = i32)
(assert_invalid (module (memory 1) (func (drop (i32.load (i64.const 0))))) "type mismatch: instruction requires [i32] but stack has [i64]")

;; idx-03: memory.grow of an i64 memory by an i32 (V 2.3 memory.grow: at -> at)
(assert_invalid (module (memory i64 1) (func (drop (memory.grow (i32.const 1))))) "type mismatch: instruction requires [i64] but stack has [i32]")

;; idx-04: an i64 memory's size as i32 (V 2.3 memory.size: -> at)
(assert_invalid (module (memory i64 1) (func (result i32) (memory.size))) "type mismatch: instruction requires [i32] but stack has [i64]")

;; idx-05: memory.fill of an i64 memory with an i32 length (V 2.3 memory.fill: at i32 at)
(assert_invalid (module (memory i64 1) (func (memory.fill (i64.const 0) (i32.const 0) (i32.const 1)))) "type mismatch: instruction requires [i64 i32 i64] but stack has [i64 i32 i32]")

;; idx-06: memory.copy i64 <- i32 with an i64 length (V 2.3 memory.copy: at_1 at_2 minat(at_1, at_2))
(assert_invalid (module (memory i64 1) (memory 1) (func (memory.copy 0 1 (i64.const 0) (i32.const 0) (i64.const 1)))) "type mismatch: instruction requires [i64 i32 i32] but stack has [i64 i32 i64]")

;; idx-07: an i64 offset into an i32 memory (V 2.4 Datamode_ok: the offset of the memory's addrtype)
(assert_invalid (module (memory 1) (data (i64.const 0) "a")) "type mismatch: instruction requires [i32] but stack has [i64]")

;; idx-08: an i32 offset into an i64 memory (V 2.4 Datamode_ok: the offset at)
(assert_invalid (module (memory i64 1) (data (i32.const 0) "a")) "type mismatch: instruction requires [i64] but stack has [i32]")

;; idx-09: i32.load of memory 1 of 1 (V 2.3 load: C.MEMS[x] exists)
(assert_invalid (module (memory 1) (func (drop (i32.load 1 (i32.const 0))))) "unknown memory 1")

;; idx-10: memory.init into memory 2 of 2 (V 2.3 memory.init: C.MEMS[x] exists)
(assert_invalid (module (memory 1) (memory 1) (data "a") (func (memory.init 2 0 (i32.const 0) (i32.const 0) (i32.const 0)))) "unknown memory 2")

;; idx-11: an active segment for memory 1 of 1 (V 2.4 Datamode_ok: C.MEMS[x] exists)
(assert_invalid (module (memory 1) (data (memory 1) (i32.const 0) "")) "unknown memory 1")

;; idx-12: memory.copy from memory 1 of 1 (V 2.3 memory.copy: C.MEMS[x_2] exists)
(assert_invalid (module (memory 1) (func (memory.copy 0 1 (i32.const 0) (i32.const 0) (i32.const 0)))) "unknown memory 1")

;; idx-13: an i32 address into the second, i64, memory (V 2.3 load: memory 1's addrtype)
(assert_invalid (module (memory 1) (memory i64 1) (func (drop (i32.load 1 (i32.const 0))))) "type mismatch: instruction requires [i64] but stack has [i32]")

;; idx-14: v128.load8_lane with an i32 address into an i64 memory (V 2.3 vload_lane: at)
(assert_invalid (module (memory i64 1) (func (drop (v128.load8_lane 0 (i32.const 0) (v128.const i64x2 0 0))))) "type mismatch: instruction requires [i64 v128] but stack has [i32 v128]")

;; idx-15: memory.copy into the i64 memory from an i32 address (V 2.3 memory.copy: the destination at_1 = i64)
(assert_invalid (module (memory 1) (memory i64 1) (func (memory.copy 1 0 (i32.const 0) (i32.const 0) (i32.const 0)))) "type mismatch: instruction requires [i64 i32 i32] but stack has [i32 i32 i32]")

;; idx-16: memarg flags 0x42 naming memory 1 of 1 (V 2.3 load: C.MEMS[1])
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0b\01\09\00\41\00\28\42\01\00\1a\0b") "unknown memory 1")

;; idx-17: memory.size of memory 1 of 1 (V 2.3 memory.size: C.MEMS[1])
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\07\01\05\00\3f\01\1a\0b") "unknown memory 1")

;; idx-18: memory.grow of memory 1 of 1, the index 81 00 (V 2.3 memory.grow: C.MEMS[1] (its memidx a u32, 2 bytes fine))
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\05\03\01\00\01\0a\0a\01\08\00\41\01\40\81\00\1a\0b") "unknown memory 1")

;; idx-19: data kind 2 naming memory 1 of 1 (V 2.4 Datamode_ok: C.MEMS[1])
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0b\07\01\02\01\41\00\0b\00") "unknown memory 1")

;; tab-01: a funcref segment into an externref table (V 2.4 Elemmode_ok: rt <: the table's type)
(assert_invalid (module (table 1 externref) (func $f) (elem (table 0) (i32.const 0) func $f)) "type mismatch: element segment's type (ref func) does not match table's element type (ref null extern)")

;; tab-02: an externref segment into a funcref table (V 2.4 Elemmode_ok: rt <: the table's type)
(assert_invalid (module (table 1 funcref) (elem (table 0) (i32.const 0) externref (ref.null extern))) "type mismatch: element segment's type (ref null extern) does not match table's element type (ref null func)")

;; tab-03: a typed segment into a table of another function type (V 2.4 Elemmode_ok: (ref null 1) <: (ref null 0) fails)
(assert_invalid (module (type (func)) (type (func (param i32))) (table 1 (ref null 0)) (elem (table 0) (i32.const 0) (ref null 1) (ref.null 1))) "type mismatch: element segment's type (ref null 1) does not match table's element type (ref null 0)")

;; tab-04: a non-null table without an initializer (V 2.4 Table_ok: the init (ref.null func) : (ref func))
(assert_invalid (module (table 1 (ref func))) "type mismatch: instruction requires [(ref func)] but stack has [(ref null func)]")

;; tab-05: a funcref table initialized by ref.null extern (V 2.4 Table_ok: expr : the element type)
(assert_invalid (module (table 1 funcref (ref.null extern))) "type mismatch: instruction requires [(ref null func)] but stack has [(ref null extern)]")

;; tab-06: a passive funcref segment holding an i32 (V 2.4 Elem_ok: each expr : rt)
(assert_invalid (module (elem funcref (i32.const 0))) "type mismatch: instruction requires [(ref null func)] but stack has [i32]")

;; tab-07: table.init of a funcref passive segment into an externref table (V 2.3 table.init: C.ELEMS[y] <: the table's type)
(assert_invalid (module (table 1 externref) (elem funcref (ref.null func)) (func (table.init 0 0 (i32.const 0) (i32.const 0) (i32.const 0)))) "type mismatch: element segment's type (ref null extern) does not match table's element type (ref null func)")

;; tab-08: elem.drop 1 of 1 (V 2.3 elem.drop: C.ELEMS[x] exists)
(assert_invalid (module (elem funcref) (func (elem.drop 1))) "unknown elem segment 1")

;; tab-09: memory.init of passive segment 1 of 1 (V 2.3 memory.init: C.DATAS[y] exists)
(assert_invalid (module (memory 1) (data "a") (func (memory.init 1 (i32.const 0) (i32.const 0) (i32.const 0)))) "unknown data segment 1")

;; tab-10: ref.func of a function named only by start (V 2.4 Module_ok: REFS = funcidx_nonfuncs(global* mem* table* elem*), start not among them)
(assert_invalid (module (func $f) (start $f) (func (drop (ref.func $f)))) "undeclared function reference 0")

;; tab-11: table.copy from an externref table to a funcref one (V 2.3 table.copy: rt_2 <: rt_1)
(assert_invalid (module (table 1 funcref) (table 1 externref) (func (table.copy 0 1 (i32.const 0) (i32.const 0) (i32.const 0)))) "type mismatch: source element type (ref null func) does not match destination element type (ref null extern)")

;; tab-12: table.get of an i64 table at an i32 (V 2.3 table.get: at -> rt)
(assert_invalid (module (table i64 1 funcref) (func (drop (table.get 0 (i32.const 0))))) "type mismatch: instruction requires [i64] but stack has [i32]")

;; tab-13: an i32 offset into an i64 table (V 2.4 Elemmode_ok: the offset at)
(assert_invalid (module (table i64 1 funcref) (func $f) (elem (table 0) (i32.const 0) func $f)) "type mismatch: instruction requires [i64] but stack has [i32]")

;; tab-14: table.copy i32 <- i64 with an i64 length (V 2.3 table.copy: at_1 at_2 minat(at_1, at_2))
(assert_invalid (module (table 1 funcref) (table i64 1 funcref) (func (table.copy 0 1 (i32.const 0) (i64.const 0) (i64.const 0)))) "type mismatch: instruction requires [i32 i64 i32] but stack has [i32 i64 i64]")

;; tab-15: table.fill of a funcref table with ref.null extern (V 2.3 table.fill: at rt at)
(assert_invalid (module (table 1 funcref) (func (table.fill 0 (i32.const 0) (ref.null extern) (i32.const 1)))) "type mismatch: instruction requires [i32 (ref null func) i32] but stack has [i32 (ref null extern) i32]")

;; tab-16: a passive segment's element kind 0x01 (B 5.4 Belemkind = 0x00)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\09\04\01\01\01\00") "malformed element kind")

;; tab-17: an element segment kind 8 (B 5.4 Belem: kinds 0-7)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\09\03\01\08\00") "malformed elements segment kind")

;; tab-18: a data segment kind 3 (B 5.4 Bdata: kinds 0-2)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\00\01\0b\03\01\03\00") "malformed data segment kind")

;; tab-19: a passive externref segment of ref.func (V 2.4 Elem_ok: each expr : rt)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\09\07\01\05\6f\01\d2\00\0b\0a\04\01\02\00\0b") "type mismatch: instruction requires [(ref null extern)] but stack has [(ref (exact 0))]")

;; tab-20: segment kind 4 (funcref) into an externref table (V 2.4 Elemmode_ok: (ref null func) <: externref fails)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\04\04\01\6f\00\01\09\09\01\04\41\00\0b\01\d0\70\0b") "type mismatch: element segment's type (ref null func) does not match table's element type (ref null extern)")

;; tab-21: a table with initializer, 0x40 0x01 (B 5.4 Btable: 0x40 0x00 tt e)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\04\09\01\40\01\70\00\01\d0\70\0b") "zero byte expected")

;; lim-01: start of a function of type (param i32) by its type index (V 2.4 Start_ok: FUNC eps -> eps)
(assert_invalid (module (type $t (func (param i32))) (func $f (type $t) unreachable) (start $f)) "start function must not have parameters or results")

;; lim-02: start of a function with a result (V 2.4 Start_ok: FUNC eps -> eps)
(assert_invalid (module (func $f (result i32) (i32.const 0)) (start $f)) "start function must not have parameters or results")

;; lim-03: start of an imported function with a parameter (V 2.4 Start_ok: FUNC eps -> eps)
(assert_invalid (module (import "m" "f" (func $f (param i64))) (start $f)) "start function must not have parameters or results")

;; lim-04: start 3 of 1 function (V 2.4 Start_ok: C.FUNCS[x] exists)
(assert_invalid (module (func) (start 3)) "unknown function 3")

;; lim-05: an i32 memory's maximum 65537 (V 2.1 Memtype_ok: m <= 2^16 (i32))
(assert_invalid (module (memory 1 65537)) "memory size must be at most 2^16 pages (4 GiB) for i32")

;; lim-06: an i64 memory's minimum above its maximum (V 2.1 Limits_ok: n <= m)
(assert_invalid (module (memory i64 1 0)) "size minimum must not be greater than maximum")

;; lim-07: an i64 table's minimum above its maximum (V 2.1 Limits_ok: n <= m)
(assert_invalid (module (table i64 3 2 funcref)) "size minimum must not be greater than maximum")

;; lim-08: an i32 table's minimum 2^32 (V 2.1 Tabletype_ok: n <= 2^32-1 (i32))
(assert_invalid (module (table 0x1_0000_0000 funcref)) "table size must be at most 2^32-1 for i32")

;; lim-09: an imported memory's maximum 65537 (V 2.1 Externtype_ok/mem: Memtype_ok)
(assert_invalid (module (import "m" "mem" (memory 0 65537))) "memory size must be at most 2^16 pages (4 GiB) for i32")

;; lim-10: an i64 memory's minimum 2^48+1 (V 2.1 Memtype_ok (valid.ml: 2^48 for i64; the pin's spectec 2^16))
(assert_invalid (module (memory i64 0x1_0000_0000_0001)) "memory size must be at most 2^48 pages (256 TiB) for i64")

;; lim-11: an i64 memory's maximum 2^48+1 (V 2.1 Memtype_ok (valid.ml: 2^48 for i64))
(assert_invalid (module (memory i64 1 0x1_0000_0000_0001)) "memory size must be at most 2^48 pages (256 TiB) for i64")

;; lim-12: an imported table's minimum above its maximum (V 2.1 Externtype_ok/table: Limits_ok n <= m)
(assert_invalid (module (import "m" "t" (table 2 1 funcref))) "size minimum must not be greater than maximum")

;; lim-13: start of a function of type (param i32) (V 2.4 Start_ok: FUNC eps -> eps)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\01\05\01\60\01\7f\00\03\02\01\00\08\01\00\0a\04\01\02\00\0b") "start function must not have parameters or results")

;; lim-14: a memory min 3 max 2 (V 2.1 Limits_ok: n <= m)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\05\04\01\01\03\02") "size minimum must not be greater than maximum")

;; lim-15: memory limits flags 0x08 (B 5.2 Blimits: flags 0x00, 0x01, 0x04, 0x05)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\05\03\01\08\00") "unexpected end of section or function")

;; lim-16: an i32 table's maximum 2^32 (V 2.1 Tabletype_ok: m <= 2^32-1 (Blimits' Bu64 reads it))
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\04\09\01\70\01\00\80\80\80\80\10") "table size must be at most 2^32-1 for i32")

;; ini-01: a global naming itself (V 2.4 Globals_ok: a global sees only those before it)
(assert_invalid (module (global $a i32 (global.get $a))) "unknown global 0")

;; ini-02: a table's initializer naming a defined global (V 2.4 Module_ok: Table_ok under C', GLOBALS gt_I* (imports only))
(assert_invalid (module (global $g funcref (ref.null func)) (table 1 funcref (global.get $g))) "unknown global 0")

;; ini-03: a segment's item naming a mutable global (V 2.3 Instr_const/global.get: C.GLOBALS[x] = t (immutable))
(assert_invalid (module (global $m (mut funcref) (ref.null func)) (table 1 funcref) (elem (table 0) (i32.const 0) funcref (global.get $m))) "constant expression required")

;; ini-04: a data offset naming a mutable global (V 2.3 Instr_const/global.get: immutable)
(assert_invalid (module (memory 1) (global $m (mut i32) (i32.const 0)) (data (global.get $m) "a")) "constant expression required")

;; ini-05: i32.div_s in a global's initializer (V 2.3 Instr_const: binop add, sub, mul only)
(assert_invalid (module (global i32 (i32.div_s (i32.const 1) (i32.const 1)))) "constant expression required")

;; ini-06: an extended-const initializer naming a later global (V 2.4 Globals_ok: only earlier globals)
(assert_invalid (module (global i64 (i64.mul (i64.const 2) (global.get $h))) (global $h i64 (i64.const 3))) "unknown global 1")

;; ini-07: a funcref global initialized by ref.null extern (V 2.4 Global_ok: expr : t)
(assert_invalid (module (global (ref null func) (ref.null extern))) "type mismatch: instruction requires [(ref null func)] but stack has [(ref null extern)]")

;; ini-08: local.get in a global's initializer (V 2.3 Instr_const: no local.get)
(assert_invalid (module (global i32 (local.get 0))) "constant expression required")

;; ini-09: a global's initializer leaving two values (V 2.4 Global_ok: expr : [t])
(assert_invalid (module (global i32 (i32.const 0) (i32.const 1))) "type mismatch: block requires [i32] but stack has [i32 i32]")

;; ini-10: a global with an empty initializer (V 2.4 Global_ok: expr : [t])
(assert_invalid (module (global i32)) "type mismatch: instruction requires [i32] but stack has []")

;; ini-11: an initializer naming an imported mutable global (V 2.3 Instr_const/global.get: immutable)
(assert_invalid (module (import "m" "g" (global (mut i32))) (global i32 (global.get 0))) "constant expression required")

;; ini-12: an inline import after a global that names it (T 6.3 modules: $ordered, imports before any definition)
(assert_malformed (module quote "(global $g i32 (global.get $h)) (global $h (import \"m\" \"h\") i32)") "import after global definition")

;; ini-13: a block in a global's initializer (V 2.3 Instr_const: no block)
(assert_invalid (module (global i32 (block (result i32) (i32.const 0)))) "constant expression required")

;; ini-14: struct.new in an initializer naming a later global (V 2.4 Globals_ok: only earlier globals)
(assert_invalid (module (type $s (struct (field i32))) (global (ref $s) (struct.new $s (global.get $later))) (global $later i32 (i32.const 0))) "unknown global 1")

;; ini-15: an extended-const add over a mutable global (V 2.3 Instr_const/global.get: immutable)
(assert_invalid (module (global $g (mut i32) (i32.const 0)) (global i32 (i32.add (i32.const 1) (global.get $g)))) "constant expression required")

;; ini-16: global 0 naming global 1 (V 2.4 Globals_ok: only earlier globals)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\06\0b\02\7f\00\23\01\0b\7f\00\41\00\0b") "unknown global 1")

;; ini-17: local.get 0 in a global's initializer (V 2.3 Instr_const: no local.get)
(assert_invalid (module binary "\00\61\73\6d\01\00\00\00\06\06\01\7f\00\20\00\0b") "constant expression required")

;; ini-18: a global's initializer without its end (B 5.3 Bexpr = Binstr* 0x0B)
(assert_malformed (module binary "\00\61\73\6d\01\00\00\00\06\05\01\7f\00\41\00") "unexpected end of section or function")

;; ctl-01: none: br_table to i64 and i32 labels over a bottom stack (V 2.3 br_table, t* = [bot] (A algorithm))
(module (func (block (result i32) (block (result i64) unreachable (br_table 0 1)) drop (i32.const 0)) drop))

;; ctl-02: none: untyped select over a bottom stack, then ref.is_null (V 2.3 select-impl with t = bot)
(module (func (result i32) unreachable select ref.is_null))

;; ctl-03: none: memory.copy i64 <- i32, i32 length (V 2.3 memory.copy minat)
(module (memory i64 1) (memory 1) (func (memory.copy 0 1 (i64.const 0) (i32.const 0) (i32.const 1))))

;; ctl-04: none: two custom sections of one name (B 5.4 Bcustomsec* anywhere)
(module binary "\00\61\73\6d\01\00\00\00\00\02\01\61\01\04\01\60\00\00\00\02\01\61")

;; ctl-05: none: an export named U+10FFFF (B 5.1 Bname: U+10FFFF)
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\07\08\01\04\f4\8f\bf\bf\00\00\0a\04\01\02\00\0b")

;; ctl-06: none: extended const (V 2.3 Instr_const/binop)
(module (global i32 (i32.add (i32.const 1) (i32.mul (i32.const 2) (i32.const 3)))))

;; ctl-07: none: a declarative externref segment (V 2.4 Elemmode_ok/declare: any rt)
(module (elem declare externref (ref.null extern)))

;; ctl-08: none: a padded local count and a 5-byte i32.const -1 (B 5.1 BuN, BsN: padded forms within ceil(N/7) bytes)
(module binary "\00\61\73\6d\01\00\00\00\01\04\01\60\00\00\03\02\01\00\0a\0c\01\0a\80\00\41\ff\ff\ff\ff\7f\1a\0b")

;; ctl-09: none: a table's initializer naming an imported global (V 2.4 Module_ok: C' holds the imported globals)
(module (import "m" "g" (global $g funcref)) (table 1 funcref (global.get $g)))

;; ctl-10: none: an initializer naming an earlier defined global (V 2.3 Instr_const/global.get: any earlier immutable global)
(module (global $g i32 (i32.const 1)) (global i32 (global.get $g)))
