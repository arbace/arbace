// b100 (rust-diff-1223; rustc's output): a program's own const fn called where a constant is evaluated: a trait's default and a generic
// impl's constant, a free one, a generic const fn, one that branches (were refused: `unsupported const unevaluated`)
// expect: ready
// expect: prints 72 116 72 38 104 170 14 48 10 171 71 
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
const fn cf(a: i64, b: i64) -> i64 { a * 3 + b }
const fn mx(a: i64, b: i64) -> i64 { if a < b { b } else { a } }
const fn sz<T, const N: usize>(k: i64) -> i64 { k * N as i64 }
const M: i64 = mx(cf(1, 2), 4) + mx(1, 9);
trait T1 { const A: i64 = 5; const B: i64 = Self::A * 3 + 8; const G: i64 = cf(Self::A, Self::B); const H: i64 = Self::A + Self::B; }
impl T1 for u8 { const A: i64 = 16; }
impl T1 for i64 {}
impl<T: T1, U: T1> T1 for (T, U) { const A: i64 = T::A * 2 - U::A; }
struct W<T, const N: usize>(T);
impl<T: T1, const N: usize> W<T, N> { const L: [i64; 2] = [sz::<T, N>(T::A), cf(T::B, N as i64)]; }
fn g<T: T1>() -> i64 { T::G }
fn h<T: T1>() -> i64 { T::H }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(h::<u8>()); p(h::<(u8, i64)>()); p(<(u8, u8)>::H);
    p(g::<i64>());
    p(g::<u8>());
    p(g::<(u8, i64)>());
    p(M);
    let mut i = 0; while i < 2 { p(W::<u8, 3>::L[i]); p(W::<i64, 2>::L[i]); i += 1; }
    0
}
