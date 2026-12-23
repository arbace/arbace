// b67 (rust-traits-1223; rustc's output): an unstable method of std's is passed over for a trait's, a stable one is not
// expect: ready
// expect: prints 1000 1001 2 6|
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
trait Num { fn div_floor(self, o: Self) -> i32; fn truncate(self) -> i32; fn checked_add(self, o: Self) -> i32; }
impl Num for i32 { fn div_floor(self, o: i32) -> i32 { 1000 } fn truncate(self) -> i32 { 1001 } fn checked_add(self, o: i32) -> i32 { 1002 } }
trait It: Iterator { fn eq_by(self, x: i32) -> i32 where Self: Sized { 6 } }
impl<I: Iterator> It for I {}
struct E;
impl Iterator for E { type Item = i32; fn next(&mut self) -> Option<i32> { None } }
fn e<I: Iterator>(i: I) -> i32 { i.eq_by(1) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d\n".as_ptr() as *mut i8, (-7i32).div_floor(2) as i32, 1i32.truncate(), match 1i32.checked_add(1) { Some(x) => x, None => 9 }, e(E));
    0
}
