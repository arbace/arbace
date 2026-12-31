#![no_std]
#![allow(dead_code)]
use core::ffi::{c_char, c_int, CStr};
unsafe extern "C" {
    fn ring(bell: *const c_char) -> c_int;
}
pub fn tower() -> *const c_char {
    c"noon".as_ptr()
}
pub fn market() -> c_int {
    unsafe { ring(c"fish".as_ptr() as *const u8 as *const c_char) }
}
pub fn hour(bell: &CStr) -> *const c_char {
    bell.as_ptr()
}
pub fn needless() -> *const c_char {
    unsafe { cr"dusk".as_ptr() }
}
