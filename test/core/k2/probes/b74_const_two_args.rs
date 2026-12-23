// b74 (rust-traits-1223; rustc: E0283): a constant by two bounds of one trait
// expect: refused E0283: type annotations needed: `K`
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
trait C<X> { const K: i32; }
fn t<X: C<u8> + C<i8>>() -> i32 { X::K }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
