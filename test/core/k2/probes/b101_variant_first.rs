// b101 (rust-diff-1223; rustc's output): an enum's variant by its type, <E>::W and <E>::V(9), before a trait's constant or function of the
// same name, in scope (U) or not (T) (was the trait's constant, then refused: `an aggregate of`)
// expect: ready
// expect: prints 7 8 50 9 8 200 2 3 5 60 61 4 6 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
mod m { pub trait T { fn V() -> i64 { 1 } const W: i64 = 2; } impl T for super::E {} }
trait U { const Z: i64 = 4; fn W() -> i64 { 6 } }
impl U for F {}
#[derive(Clone, Copy)]
enum F { W, Z }
enum O<T> { S(T), N } trait R { const N: i64; } impl<T> R for O<T> { const N: i64 = 3; }
#[derive(Clone, Copy)] pub enum E { V(i64), W, Z { a: i64 } }
type Al = E;
fn n(e: E) -> i64 { match e { Al::V(x) => x, Al::W => 50, Al::Z { a } => a * 2 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 { p(n(E::V(7))); p(n(Al::V(8))); p(n(<E>::W)); p(n(<Al>::V(9))); p(n(Al::Z { a: 4 })); p(match <O<u8>>::S(200) { O::S(x) => x as i64, O::N => 1 }); p(match <O<u16>>::N { O::S(x) => 0, O::N => 2 }); p(<O<u8> as R>::N); if let Some(x) = <Option<i64>>::Some(5) { p(x); } p(match <F>::W { F::W => 60, F::Z => 61 }); p(match <F>::Z { F::W => 60, F::Z => 61 }); p(<F as U>::Z); p(<F as U>::W()); 0 }
