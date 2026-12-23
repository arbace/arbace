// rv-k2-idiom's questions for rustc 1.99.1 (58cf8f9c3, edition 2024): each case inside an `unsafe` block, so that rustc's
// unused_unsafe ("unnecessary `unsafe` block") answers whether the block is needed. Its twin idiom-q-bare.rs holds the same
// operations with no block (E0133 answers whether each is an unsafe operation). Beside each: what arbace.kernel.c2r.idiom
// (k2-idiom-1222 at a364871693) decides today.
#![allow(dead_code, unused_variables, unused_mut, static_mut_refs)]
#![warn(unused_unsafe)]
#[repr(C)]
#[derive(Clone, Copy)]
pub struct P { pub f: i32, pub a: [i32; 2] }
#[repr(C)]
#[derive(Clone, Copy)]
pub union U { pub a: i32, pub b: [i32; 2] }
pub struct H { pub p: *const i32 }
pub struct Q { pub h: *const H }
impl P { pub fn get(&self) -> i32 { self.f } }
static mut S: i32 = 0;
static mut SA: [i32; 4] = [0; 4];
static mut SP: P = P { f: 0, a: [0, 0] };
unsafe extern "C" {
    static EXT: i32;                 // an extern static, not mut
    safe fn abs(x: i32) -> i32;      // a foreign fn declared safe
    fn labs(x: i64) -> i64;
}
unsafe fn g() -> i32 { 1 }

// Q1 nested blocks. idiom: an inner block's operation counts for every block around it: no finding for either.
pub fn q1_nested_both_used(p: *const i32) -> i32 { unsafe { let a = *p; a + unsafe { g() } } }
pub fn q1_nested_outer_empty() -> i32 { unsafe { unsafe { g() } } }
// Q2 a method of a receiver the forms do not type as primitive. idiom: unknown safety, no finding.
pub unsafe extern "C" fn q2_va_next_arg(n: i32, c2r_va: ...) -> u64 {
    let mut ap: core::ffi::VaList;
    ap = c2r_va.clone();
    unsafe { ap.next_arg::<u64>() }
}
pub fn q2_own_struct_method(p: P) -> i32 { unsafe { p.get() } }
// Q3 &raw of a deref of a field. idiom: `&raw const *s.p` clean (finding); `&raw const *(*q).h` ... the inner deref unsafe.
pub fn q3_raw_deref_field(s: H) -> *const i32 { unsafe { &raw const *s.p } }
pub fn q3_raw_deref_deref(q: *const Q) -> *const H { unsafe { &raw const *(*q).h } }
// Q4 addr_of! (the reader gives (core.ptr/addr_of! S), its argument walked as a value). idiom: addr_of!(S) a static mut's use
// (no finding); addr_of!((*p).f) the deref (no finding).
pub fn q4_addr_of_static() -> *const i32 { unsafe { core::ptr::addr_of!(S) } }
pub fn q4_addr_of_mut_static() -> *mut i32 { unsafe { core::ptr::addr_of_mut!(S) } }
pub fn q4_addr_of_deref_field(p: *const P) -> *const i32 { unsafe { core::ptr::addr_of!((*p).f) } }
// Q5 extern items. idiom: EXT not mut: no unsafe operation (finding); abs `safe fn`: safe (finding); labs unsafe (no finding).
pub fn q5_extern_static() -> i32 { unsafe { EXT } }
pub fn q5_raw_extern_static() -> *const i32 { unsafe { &raw const EXT } }
pub fn q5_safe_foreign(x: i32) -> i32 { unsafe { abs(x) } }
pub fn q5_foreign(x: i64) -> i64 { unsafe { labs(x) } }
// Q6 a union member's method call and autoref. idiom: the member read, unsafe (no finding).
pub fn q6_union_method(u: U) -> i32 { unsafe { u.a.wrapping_add(1) } }
pub fn q6_union_autoref(u: U) -> usize { unsafe { u.b.len() } }
// Q7 compound assignment through a raw pointer, and to a union member directly. idiom: unsafe (no finding).
pub unsafe fn q7_compound_deref(p: *mut i32) { unsafe { *p += 1 } }
pub fn q7_compound_union(mut u: U) -> U { unsafe { u.a += 1 }; u }
// Q8 &raw of a static mut's element (an index between). idiom: E0133, use of mutable static (no finding).
pub fn q8_raw_static_index() -> *const i32 { unsafe { &raw const SA[1] } }
pub fn q8_raw_static_var_index(i: usize) -> *mut i32 { unsafe { &raw mut SA[i] } }
// Q9 raw pointer methods outside idiom's lists. idiom: `swap` safe (in its safe set: the atomics'), so a finding; `add` then
// `write` on the untyped result: add unsafe (no finding).
pub unsafe fn q9_raw_swap(p: *mut i32, q: *mut i32) { unsafe { p.swap(q) } }
pub unsafe fn q9_add_write(p: *mut i32) { unsafe { p.add(1).write(5) } }
// Q10 static_mut_refs (allowed at the top so the blocks' answers show; see idiom-q-refs.rs for the lint itself)
