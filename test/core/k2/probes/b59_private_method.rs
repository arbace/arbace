// b59 (rust-traits-1223; rustc: E0624): a private inherent method of another module, no trait giving one
// expect: refused E0624: `m` of `
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
mod a { pub struct S; impl S { fn m(&self) -> i32 { 1 } } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, a::S.m());
    0
}
