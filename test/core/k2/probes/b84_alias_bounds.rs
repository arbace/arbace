// b84 (rust-traits-1223; rustc's output): an associated type's bounds, its own or their supertraits': their arguments reach the call; two
// of one trait leave them to the argument or the type expected
// expect: ready
// expect: prints 8 2 1 2 1 4|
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
trait Cv<X> { fn cv(self) -> X; }
trait V: Cv<i32> { type A: V; fn w(self) -> Self::A; }
impl Cv<i32> for u8 { fn cv(self) -> i32 { self as i32 } }
impl Cv<i64> for u8 { fn cv(self) -> i64 { 100 } }
impl V for u8 { type A = u8; fn w(self) -> u8 { self } }
fn a<T: V>(x: T) -> i32 { let y = x.w().w().cv(); 1 + y }
trait Two<R> { type O; fn two(&self, r: R) -> Self::O; }
trait N { fn n(&self) -> i32; }
impl N for i64 { fn n(&self) -> i32 { 1 } }
impl N for u8 { fn n(&self) -> i32 { 2 } }
impl Two<u16> for u8 { type O = i64; fn two(&self, r: u16) -> i64 { 5 } }
impl Two<u8> for u8 { type O = u8; fn two(&self, r: u8) -> u8 { 6 } }
trait H { type A: Two<u16, O = i64> + Two<u8, O = u8>; fn a(&self) -> Self::A; }
trait S: Two<u16, O = i64> + Two<u8, O = u8> {}
impl S for u8 {}
trait K { type A: S; fn a(&self) -> Self::A; }
struct C;
impl H for C { type A = u8; fn a(&self) -> u8 { 0 } }
impl K for u16 { type A = u8; fn a(&self) -> u8 { 0 } }
fn b<T: H>(x: T) -> i32 { x.a().two(1u8).n() }
fn c<T: H>(x: T) -> i32 { let y = x.a().two(1u16); y.n() }
fn d<T: K>(x: T) -> i32 { x.a().two(1u8).n() }
fn e<T: K>(x: T) -> i32 { x.a().two(1u16).n() }
trait Get<R> { fn get(&self) -> R; }
impl Get<u8> for u8 { fn get(&self) -> u8 { 3 } }
impl Get<i64> for u8 { fn get(&self) -> i64 { 4 } }
trait G { type A: Get<u8> + Get<i64>; fn a(&self) -> Self::A; }
impl G for C { type A = u8; fn a(&self) -> u8 { 0 } }
fn f<T: G>(x: T) -> i32 { let y = x.a().get(); let z: i64 = y; z as i32 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, a(7u8), b(C), c(C), d(0u16), e(0u16), f(C));
    0
}
