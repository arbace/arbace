// b75 (rust-traits-1223; rustc's output): under #![no_implicit_prelude] the prelude's traits are not in scope, in the modules within too
// expect: ready
// expect: prints 5 6 3|
#![no_std]
#![no_main]
#![allow(warnings)]
#![no_implicit_prelude]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &::core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
mod a {
    pub trait Copied { fn clone(&self) -> i32 { 5 } }
    impl Copied for u8 {}
    pub fn f() -> i32 { 3u8.clone() }
    pub trait Iterator { fn next(&mut self) -> i32 { 6 } }
    impl<T> Iterator for ::core::ops::Range<T> {}
    pub fn g() -> i32 { let mut r = 0..3; r.next() }
}
mod b { use ::core::clone::Clone; struct W(i32); impl Clone for W { fn clone(&self) -> W { W(3) } } pub fn f() -> i32 { W(0).clone().0 } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d\n".as_ptr() as *mut i8, a::f(), a::g(), b::f());
    0
}
