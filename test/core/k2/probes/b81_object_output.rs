// b81 (rust-traits-1223; rustc's output): a trait object's associated type, its own bound's or a supertrait's clause's
// expect: ready
// expect: prints 1 1 2 3 2 8|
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
trait G<X> { type O; fn g(&self, x: X) -> Self::O; }
trait K: G<u8, O = u16> {}
trait L: G<u8, O = u16> + G<u32, O = i64> {}
struct S;
impl G<u8> for S { type O = u16; fn g(&self, x: u8) -> u16 { 7 } }
impl G<u32> for S { type O = i64; fn g(&self, x: u32) -> i64 { 8 } }
impl K for S {}
impl L for S {}
trait N { fn n(&self) -> i32; }
impl N for u16 { fn n(&self) -> i32 { 1 } }
impl N for i64 { fn n(&self) -> i32 { 2 } }
fn a(x: &dyn K) -> i32 { x.g(1).n() }
fn b(x: &dyn L) -> i32 { x.g(1u8).n() }
fn c(x: &dyn L) -> i32 { x.g(1u32).n() }
fn d(x: &dyn L) -> i32 { x.g(1u8).n() + x.g(1u32).n() }
fn e(x: &dyn G<u32, O = i64>) -> i32 { x.g(1).n() }
fn f(x: &dyn K) -> u16 { x.g(4) + 1 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, a(&S), b(&S), c(&S), d(&S), e(&S), f(&S) as i32);
    0
}
