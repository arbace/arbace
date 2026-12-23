// b70 (rust-traits-1223; rustc: E0283): two bounds of one trait that nothing decides between
// expect: refused E0283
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
trait Get<X> { fn get(&self) -> X; }
fn t<X: Get<u8> + Get<i8>>(x: X) { x.get(); }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
