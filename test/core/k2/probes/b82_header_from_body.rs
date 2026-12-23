// b82 (rust-traits-1223; rustc's output): a derived impl's header first asked for from another module's body: its names are its own module's
// expect: ready
// expect: prints 5 1|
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
mod fnb { pub struct W<F>(pub F); impl<F: Fn(i32) -> i32> W<F> { pub fn m(&self) -> i32 { (self.0)(1) } } }
mod ppp { pub struct W<T>(pub T); impl<T: Eq> W<T> { pub fn m(&self) -> i32 { 1 } } }
#[derive(PartialEq, Eq)]
struct A(u8);
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d\n".as_ptr() as *mut i8, fnb::W(|x| x + 4).m(), ppp::W(A(1)).m());
    0
}
