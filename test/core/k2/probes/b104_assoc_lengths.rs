// b104 (rust-diff-1223; rustc's output): a length that is an associated constant, <T as Tr>::N, <T>::N, Self::N, a trait's default that names
// another (were refused, and `<i16 as T1>::M`'s size was its text's first digits, 16 for 4, in silence)
// expect: ready
// expect: prints 2 4 3 6 4 8 1 2 11 255 18 29 8 3 5 15 32 234 14 28 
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
trait O { fn oo(&self) -> i64; }
impl O for i16 { fn oo(&self) -> i64 { *self as i64 } }
trait T1 { const A: i64 = 5; const N: usize = 3; const M: usize = Self::N * 2; const S: Self::Q; type Q: O; }
impl T1 for i16 { const N: usize = 2; type Q = i16; const S: i16 = 15; }
impl T1 for i64 { const N: usize = 4; type Q = i16; const S: i16 = 1; }
impl T1 for u8 { type Q = i16; const S: i16 = 7; }
struct Hc<T, const N: usize>(T);
impl<T: T1, const N: usize> Hc<T, N> { const L: [i64; 3] = [T::A, N as i64, T::N as i64]; fn s() -> i64 { Self::L[1] + Self::L[2] } }
struct W; impl W { const K: usize = 11; fn z() -> i64 { [0u8; Self::M].len() as i64 + [0u8; Self::K].len() as i64 } } impl T1 for W { const N: usize = 9; type Q = i16; const S: i16 = 2; }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
impl<T: T1, U: T1> T1 for (T, U) { const N: usize = T::N + U::N * 10; type Q = i16; const S: i16 = 3; }
impl<T: T1> T1 for Option<T> { const N: usize = <(T, T) as T1>::N + 1; type Q = i16; const S: i16 = 4; }
impl<T, const K: usize> T1 for Hc<T, K> { const N: usize = K * 2; type Q = i16; const S: i16 = 5; }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p([7u8; <i16 as T1>::N].len() as i64);
    p([7u8; <i64 as T1>::N].len() as i64);
    p([7u8; <u8 as T1>::N].len() as i64);
    p([7u8; <u8 as T1>::M].len() as i64);
    p([7u16; <i16 as T1>::M].len() as i64);
    p(sz(&[7u16; <i16 as T1>::M]));
    let a = [1u8; <i16 as T1>::N]; p(a[1] as i64); p(sz(&a));
    p([0u8; <W>::K].len() as i64); p([0u8; <u8>::MAX as usize].len() as i64); p([0u8; <W as T1>::M].len() as i64); p(W::z()); { trait T1 { const N: usize = 8; } impl T1 for i16 {} p([0u8; <i16 as T1>::N].len() as i64); }
    p(Hc::<i16, 1>::s()); p(Hc::<i16, 3>::L[0]); p(<i16 as T1>::S.oo());
    p([0u8; <(i16, u8) as T1>::N].len() as i64);
    p([0u8; <(i64, Option<i16>) as T1>::N].len() as i64);
    p([0u8; <Hc<u64, 7> as T1>::N].len() as i64);
    p([0u8; <Hc<u64, 7> as T1>::M].len() as i64);
    0
}
