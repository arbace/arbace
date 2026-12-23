// b79 (rust-traits-1223; rustc's output): two bounds of one trait whose method gives an associated type: the argument decides, not the
// first bound
// expect: ready
// expect: prints 2 2 2 1 22 1|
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
trait Two<R> { type O; fn two(self, r: R) -> Self::O; }
#[derive(Clone, Copy)]
struct C(i32);
impl Two<u16> for C { type O = C; fn two(self, r: u16) -> C { C(1) } }
impl Two<u8> for C { type O = C; fn two(self, r: u8) -> C { C(2) } }
struct D;
impl Two<u16> for D { type O = i64; fn two(self, r: u16) -> i64 { 1 } }
impl Two<u8> for D { type O = u8; fn two(self, r: u8) -> u8 { 2 } }
trait N { fn n(&self) -> i32; }
impl N for i64 { fn n(&self) -> i32 { 1 } }
impl N for u8 { fn n(&self) -> i32 { 22 } }
fn a<T: Two<u16, O = T> + Two<u8, O = T>>(x: T) -> T { x.two(1u8) }
fn b<T: Two<u16, O = T> + Two<u8, O = T>>(x: T) -> T { T::two(x, 1u8) }
fn c<T: Two<u16, O = T> + Two<u8, O = T>>(x: T) -> T { let y = Two::two(x, 1u8); y }
fn d<T: Two<u16, O = T> + Two<u8, O = T>>(x: T) -> T { x.two(1u16) }
fn e<T: Two<u16, O = i64> + Two<u8, O = u8>>(x: T) -> i32 { let y = x.two(1u8); y.n() }
fn f<T: Two<u16, O = i64> + Two<u8, O = u8>>(x: T) -> i32 { x.two(1u16).n() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, a(C(0)).0, b(C(0)).0, c(C(0)).0, d(C(0)).0, e(D), f(D));
    0
}
