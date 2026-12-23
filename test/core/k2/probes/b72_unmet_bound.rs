// b72 (rust-traits-1223; rustc: E0599): an inherent method whose impl's bounds are not met
// expect: refused E0599: `i` of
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
struct N; struct D<P>(P);
impl<P: Copy> D<P> { fn i(&self) -> i32 { 5 } }
fn t(x: D<N>) -> i32 { x.i() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
