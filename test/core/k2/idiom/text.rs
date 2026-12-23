#![no_std]
#![allow(dead_code)]
#[repr(C)]
#[derive(Clone, Copy)]
pub struct R {
    pub x: i32,
    pub y: *mut i32,
}
pub extern "C" fn ext_c(a: i32) -> i32 {
    a.wrapping_add(1)
}
pub unsafe extern "C" fn ext_c_unsafe(p: *mut i32) -> i32 {
    unsafe { *p }
}
pub fn flag() -> bool {
    let t = true;
    t as bool
}
pub fn not_true() -> bool {
    !true
}
pub unsafe fn field(r: R) -> i32 {
    unsafe { *r.y }
}
pub fn arr_ptr(p: *mut [u8; 8]) -> *mut [u8; 8] {
    p as *mut [u8; 8]
}
pub fn fnp(f: Option<unsafe extern "C" fn(i32) -> i32>) -> Option<unsafe extern "C" fn(i32) -> i32> {
    f as Option<unsafe extern "C" fn(i32) -> i32>
}
pub fn zero_paren() -> *mut i32 {
    (0) as *mut i32
}
pub fn nothing() {}
pub fn calls_unit() {
    nothing()
}
pub unsafe extern "C" fn varargs(n: i32, mut c2r_va: ...) -> i32 {
    n
}
pub fn neg_lit() -> i32 {
    -1
}
pub fn neg_suffixed() -> i32 {
    -1i32
}
pub fn shadow_cast(v: Option<i32>) -> i64 {
    let x: i64 = 5;
    match v {
        Some(x) => x as i64,
        None => x,
    }
}
pub fn shadow_for(n: i64) -> i64 {
    let mut s: i64 = 0;
    let i: i64 = 1;
    for i in 0..n as i32 {
        s = s.wrapping_add(i as i64);
    }
    s + i
}
