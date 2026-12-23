// b60 (rust-traits-1223; rustc: E0034): a method two bounds of a parameter give
// expect: refused E0034: multiple applicable items in scope: `m`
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
fn g<T: a::A + b::B>(x: T) -> i32 { x.m() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, g(5u8));
    0
}
