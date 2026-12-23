// b87 (rust-traits-2-1223; rustc's output): a returned `impl` with two bounds of one trait: the arguments, or the type expected, choose; its supertraits' bounds too
// expect: ready
// expect: prints 1 101 104 5 50|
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
trait Get<X> { type O; fn get(&self, x: X) -> Self::O; }
struct Z;
impl Get<u8> for Z { type O = i32; fn get(&self, x: u8) -> i32 { x as i32 } }
impl Get<u16> for Z { type O = u8; fn get(&self, x: u16) -> u8 { 100 } }
trait N { fn n(&self) -> i32; }
impl N for i32 { fn n(&self) -> i32 { *self } }
impl N for u8 { fn n(&self) -> i32 { *self as i32 + 1 } }
fn op() -> impl Get<u8, O = i32> + Get<u16, O = u8> { Z }
fn a() -> i32 { op().get(1u8).n() }
fn b() -> i32 { let x = op(); let y = x.get(1u16); y.n() }
trait Sup: Get<u8, O = i32> + Get<u16, O = u8> {}
impl Sup for Z {}
fn su() -> impl Sup { Z }
fn c() -> i32 { su().get(3u8).n() + su().get(3u16).n() }
trait Cv<X> { fn cv(self) -> X; }
#[derive(Clone, Copy)]
struct Y;
impl Cv<u8> for Y { fn cv(self) -> u8 { 4 } }
impl Cv<i32> for Y { fn cv(self) -> i32 { 50 } }
fn y() -> impl Cv<u8> + Cv<i32> + Copy { Y }
fn d() -> i32 { let p: u8 = y().cv(); p.n() }
fn e() -> i32 { let p: i32 = y().cv(); p.n() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, a(), b(), c(), d(), e());
    0
}
