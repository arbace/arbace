// b98 (rust-diff-1223; rustc's output): a program's constants whose value is no scalar, read at run time: arrays, a tuple, a struct, a &str, a
// slice, an Option, a trait's and a generic impl's (were refused: `unsupported const unevaluated`)
// expect: ready
// expect: prints 5 6 900 3 9 400 1001 30300 3 2002 40400 2 7 1 6 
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
const A: [i64; 3] = [4, 5, 6];
const Z: (u8, i64) = (3, 900);
const S: &str = "hey";
const R: &[u16] = &[7, 8, 9];
struct P { a: u8, b: [u16; 2] }
const PP: P = P { a: 1, b: [300, 400] };
trait T { const L: [i64; 2] = [1, 2];
const N: P; }
impl T for u8 { const N: P = P { a: 9, b: [1, 2] }; }
impl T for i8 { const L: [i64; 2] = [30, 40];
const N: P = PP; }
struct G<T, const N: usize>(T);
impl<T, const N: usize> G<T, N> { const Q: [usize; 2] = [N, size_of::<T>()];
const E: Option<usize> = if N > 2 { Some(N) } else { None }; }
fn s<X: T>(i: usize) -> i64 { X::L[i] * 1000 + X::N.b[i] as i64 }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let mut i = 1;
    p(A[i]); i += 1;
    p(A[i]);
    p(Z.1);
    p(S.len() as i64);
    p(R[i] as i64);
    p(PP.b[i - 1] as i64); let mut x = 0; while x < 2 { p(s::<u8>(x));
    p(s::<i8>(x));
    p(G::<u16, 3>::Q[x] as i64); x += 1; } if let Some(n) = G::<u8, 7>::E { p(n as i64) }
    p(G::<u8, 1>::E.is_none() as i64); let r: &'static [i64; 3] = &A;
    p(r[i]);
    0
}
