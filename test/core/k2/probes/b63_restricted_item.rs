// b63 (rust-traits-1223; rustc's output): an inherent item `pub(super)` or `pub(in ..)` is no candidate out of its reach, where a trait's is taken
// expect: ready
// expect: prints 1 2 3 4 5|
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
trait T { fn m(&self) -> i32 { 2 } fn f() -> i32 { 4 } }
mod a {
    pub mod b {
        pub struct S;
        impl S {
            pub(super) fn m(&self) -> i32 { 1 }
            pub(in crate::a) fn f() -> i32 { 3 }
            pub(crate) fn k(&self) -> i32 { 5 }
        }
        impl crate::T for S {}
    }
    pub fn g() -> (i32, i32) { (b::S.m(), b::S::f()) }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let (m, f) = a::g();
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, m, a::b::S.m(), f, a::b::S::f(), a::b::S.k());
    0
}
