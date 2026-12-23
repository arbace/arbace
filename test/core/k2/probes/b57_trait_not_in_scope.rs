// b57 (rust-traits-1223; rustc: E0599): a method whose trait is in another module's scope, a block's import ended
// expect: refused E0599: no `m` found for `u8` in the current scope (`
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
mod a { pub trait A { fn m(&self) -> i32 { 1 } fn f() -> i32 { 1 } } impl A for u8 {} }
mod b { pub trait B { fn m(&self) -> i32 { 2 } fn f() -> i32 { 2 } } impl B for u8 {} }
fn g() -> i32 { use b::B; 5u8.m() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, g() + 5u8.m());
    0
}
