// b86 (rust-traits-2-1223; rustc's output): a projection asked for while it is being normalized is left as it is (`A::Output: Add<B, Output = A::Output>`, rustc's InProgress)
// expect: ready
// expect: prints 5 8 22 -3 12|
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
use core::ops::{Add, Mul, Neg};
fn a<A, B: Copy>(a: A, b: B) -> A::Output where A: Add<B>, A::Output: Add<B, Output = A::Output> { let c = a + b; c + b }
fn b<A: Add<B>, B: Copy>(a: A, b: B) -> A::Output where A::Output: Add<B, Output = A::Output> + Clone { let c = a + b; c.clone().add(b) }
trait Nx { type N: Nx<N = Self::N>; fn n(self) -> Self::N; }
impl Nx for u8 { type N = i32; fn n(self) -> i32 { self as i32 + 1 } }
impl Nx for i32 { type N = i32; fn n(self) -> i32 { self + 10 } }
fn c<T: Nx>(t: T) -> T::N { t.n().n().n() }
#[derive(Clone, Copy)]
struct I(i32);
impl Add<I> for I { type Output = I; fn add(self, x: I) -> I { I(self.0 + x.0) } }
impl Mul<I> for I { type Output = I; fn mul(self, x: I) -> I { I(self.0 * x.0) } }
impl Neg for I { type Output = I; fn neg(self) -> I { I(-self.0) } }
fn d<T>(x: T) -> T::Output where T: Neg, T::Output: Neg<Output = T::Output> { let y = -x; let z = -y; -z }
fn e<T: Mul>(x: T, y: T) -> <T::Output as Add>::Output where T::Output: Add + Copy { let z = x * y; z + z }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, a(I(1), I(2)).0, b(I(4), I(2)).0, c(1u8), d(I(3)).0, e(I(2), I(3)).0);
    0
}
