// t39 (rust-traits-1223, the types check; run with RF_CHECK_TYPES=1; rustc: E0308): a path's call by a parameter's one bound, its
// argument not the bound's, though another impl of the trait would take it.
// expect: refused E0308: mismatched types: argument 2: expected `u8`, found `u32`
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
trait Put<X> { fn put(&self, x: X) -> i32; }
struct C;
impl Put<u8> for C { fn put(&self, x: u8) -> i32 { 1 } }
impl Put<u32> for C { fn put(&self, x: u32) -> i32 { 2 } }
fn t<X: Put<u8>>(x: X) -> i32 { X::put(&x, 5u32) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    t(C)
}
