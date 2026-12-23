// b62 (rust-traits-1223; rustc: E0034): the feature lets a subtrait's item shadow; of two traits neither of which is above the other none does
// expect: refused E0034: multiple applicable items in scope: `m`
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
trait A { fn m(&self) -> i32 { 1 } }
trait B { fn m(&self) -> i32 { 2 } }
trait C: A { fn m(&self) -> i32 { 3 } }
impl A for u8 {}
impl B for u8 {}
impl C for u8 {}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, 5u8.m());
    0
}
