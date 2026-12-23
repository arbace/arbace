#![no_std]
#![allow(dead_code)]
pub unsafe fn core_read(p: *const i32) -> i32 {
    core::ptr::read(p)
}
pub fn core_write_volatile(p: *mut i32, v: i32) {
    unsafe { core::ptr::write_volatile(p, v) }
}
pub fn core_transmute(x: i32) -> u32 {
    unsafe { core::mem::transmute::<i32, u32>(x) }
}
pub fn core_null(p: *mut i32) -> *mut i32 {
    unsafe { core::ptr::null_mut::<i32>() }
}
