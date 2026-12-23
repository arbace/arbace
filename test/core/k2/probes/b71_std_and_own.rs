// b71 (rust-traits-1223; rustc: E0034): a method of a stable trait of std's and of the crate's
// expect: refused E0034: multiple applicable items in scope: `count`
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
trait It: Iterator { fn count(self) -> i32 where Self: Sized { 4 } }
impl<I: Iterator> It for I {}
fn t(x: core::ops::Range<i32>) { x.count(); }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
