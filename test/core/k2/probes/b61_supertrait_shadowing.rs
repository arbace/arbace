// b61 (rust-traits-1223; rustc's output): with the feature a subtrait's item shadows its supertrait's, by a method, a path and a bound
// expect: ready
// expect: prints 1122|
#![no_std]
#![no_main]
#![feature(supertrait_item_shadowing)]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
trait A { fn m(&self) -> i32 { 1 } fn f() -> i32 { 1 } }
trait B: A { fn m(&self) -> i32 { 2 } fn f() -> i32 { 2 } }
impl A for u8 {}
impl B for u8 {}
fn g<T: B>(x: T) -> i32 { x.m() * 10 + T::f() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, 1100 + 5u8.m() * 10 - 20 + u8::f() - 2 + g(5u8));
    0
}
