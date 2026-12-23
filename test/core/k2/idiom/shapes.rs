#![no_std]
#![allow(dead_code)]
static mut S: i32 = 0;
static mut RP: *mut i32 = core::ptr::null_mut::<i32>();
unsafe extern "C" {
    safe fn sabs(x: i32) -> i32;
}
unsafe fn bare_static() -> i32 {
    S
}
unsafe fn own_u() -> i32 {
    let mut x: i32 = 1;
    let p: *mut i32 = &raw mut x;
    unsafe { *p = 2 };
    x
}
unsafe fn rw_static() {
    unsafe { (&raw mut S).write((&raw const S).read().wrapping_add(1)) }
}
fn nr_match(x: i32) -> i32 {
    match x {
        0 => return 1,
        _ => return 2,
    }
}
unsafe fn nr_unsafe() -> i32 {
    unsafe {
        return S;
    }
}
unsafe fn smr_mut() {
    unsafe {
        let r = &mut S;
        *r = 1
    }
}
fn call_safe(x: i32) -> i32 {
    unsafe { sabs(x) }
}
fn not_dispatch(mut st: u32) -> u32 {
    'd: loop {
        match st {
            0 => st = 1,
            _ => break 'd,
        }
    }
    st
}
fn untyped(o: Option<i32>) -> i32 {
    o.unwrap_or(0)
}
fn cast_ty(p: *mut u8) -> usize {
    (p as usize).wrapping_add(1)
}
unsafe fn g() -> i32 {
    1
}
fn nested_two() -> i32 {
    unsafe {
        let a = unsafe { g() };
        a + unsafe { g() }
    }
}
