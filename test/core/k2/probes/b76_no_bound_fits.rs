// b76 (rust-traits-1223; rustc: E0277): an argument that fits neither bound of one trait
// expect: refused E0277: `put` of `Put`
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
fn t<X: Put<u8> + Put<u32>>(x: X) -> i32 { x.put(5) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
