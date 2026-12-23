// b73 (rust-traits-1223; rustc: E0599): an associated type's bound is no candidate where its trait is not in scope
// expect: refused E0599: no `u` found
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
mod a { pub trait T { fn u(&self) -> i32 { 3 } } impl T for u8 {} pub trait K { type A: T; fn a(&self) -> Self::A; } }
fn t<X: a::K>(x: X) -> i32 { use a::K; x.a().u() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
