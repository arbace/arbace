// The twin of idiom-q.rs: the same operations with no `unsafe` block, in safe fns (E0133 when an operation is unsafe).
#![allow(dead_code, unused_variables, unused_mut, static_mut_refs)]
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
unsafe extern "C" {
    static EXT: i32;
    safe fn abs(x: i32) -> i32;
}
pub unsafe extern "C" fn q2_va_next_arg(n: i32, c2r_va: ...) -> u64 {
    let mut ap: core::ffi::VaList;
    ap = c2r_va.clone();
    ap.next_arg::<u64>()             // in an unsafe fn: unsafe_op_in_unsafe_fn when unsafe (run with -D unsafe_op_in_unsafe_fn)
}
pub fn q2_own_struct_method(p: P) -> i32 { p.get() }
pub fn q3_raw_deref_field(s: H) -> *const i32 { &raw const *s.p }
pub fn q3_raw_deref_deref(q: *const Q) -> *const H { &raw const *(*q).h }
pub fn q4_addr_of_static() -> *const i32 { core::ptr::addr_of!(S) }
pub fn q4_addr_of_mut_static() -> *mut i32 { core::ptr::addr_of_mut!(S) }
pub fn q4_addr_of_deref_field(p: *const P) -> *const i32 { core::ptr::addr_of!((*p).f) }
pub fn q5_extern_static() -> i32 { EXT }
pub fn q5_raw_extern_static() -> *const i32 { &raw const EXT }
pub fn q5_safe_foreign(x: i32) -> i32 { abs(x) }
pub fn q6_union_method(u: U) -> i32 { u.a.wrapping_add(1) }
pub fn q6_union_autoref(u: U) -> usize { u.b.len() }
pub fn q7_compound_union(mut u: U) -> U { u.a += 1; u }
pub fn q8_raw_static_index() -> *const i32 { &raw const SA[1] }
pub fn q8_raw_static_var_index(i: usize) -> *mut i32 { &raw mut SA[i] }
pub fn q9_raw_swap(p: *mut i32, q: *mut i32) { p.swap(q) }
pub fn q9_add(p: *mut i32) -> *mut i32 { p.add(1) }
