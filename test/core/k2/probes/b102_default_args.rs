// b102 (rust-diff-1223; rustc's output; found by the review a29f): written arguments of a type with defaulted parameters: paired from the
// first, the rest their defaults, on an enum's segment (u8 had gone to the last), a struct literal (left out), a pattern, an alias
// expect: ready
// expect: prints 8 1 200 1 200 2 8 4 1 8 8 2 14 14 16 1 4 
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
fn sz<T>(_: &T) -> i64 {
    size_of::<T>() as i64
}
use core::ops::ControlFlow;
enum Cf<B, C = u32> { Go(C), Stop(B) }
enum E<T, U = u32> { A(T), B(U), C }
struct S<T, U = u32> { a: T, b: U }
struct D<T, const N: usize = 4> { a: T, n: [u8; N] }
type G<X, Y = u64> = Cf<Y, X>;
type R<T, E = u16> = Result<T, E>;
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(sz(&Cf::<u8>::Stop(3)));
    let d = Cf::<u8>::Stop(200);
    if let Cf::Stop(x) = d { p(sz(&x)); p(x as i64); }
    let d = ControlFlow::<u8>::Break(200);
    if let ControlFlow::Break(x) = d { p(sz(&x)); p(x as i64); }
    p(sz(&d));
    p(sz(&E::<u8>::C));
    p(sz(&E::<u8, u16>::C));
    if let E::<u8>::A(x) = E::A(1) { p(sz(&x)); }
    p(sz(&E::A::<u8>(200)));
    p(sz(&E::C::<u8>));
    p(sz(&None::<u8>));
    let s = S::<u8> { a: 200, b: 2 };
    p(sz(&s.a) * 10 + sz(&s.b));
    let d = D::<u8> { a: 200, n: [1, 2, 3, 4] };
    p(sz(&d.a) * 10 + sz(&d.n));
    let x = G::<u8>::Go(200);
    p(sz(&x));
    if let Cf::Go(v) = x { p(sz(&v)); }
    let r = R::<u8>::Ok(200);
    p(sz(&r));
    0
}
