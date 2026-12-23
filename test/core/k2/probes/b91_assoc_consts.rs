// b91 (rust-diff-1223; rustc's output): associated constants at their arguments: an inherent impl's (with a const parameter, the size of a type,
// another's), a trait's default value and an impl's in its place, through one another; and two constants of one name in two blocks
// expect: ready
// expect: prints 513 928 538 5 9 5 23 13 5 9 44 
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
trait A {
    const K: i64 = 5;
    const L: i64;
}
impl A for u8 {
    const L: i64 = 3;
}
impl A for i32 {
    const K: i64 = 9;
    const L: i64 = Self::K + 1;
}
impl<T: A> A for Option<T> {
    const L: i64 = T::K * 2 + T::L;
}
struct S<T>(T);
impl<T: A> S<T> {
    const Q: i64 = T::K * 100 + <Option<T> as A>::L;
}
struct W<T, const N: usize> {
    a: [T; N],
}
impl<T, const N: usize> W<T, N> {
    const M: usize = N * 3 + 1;
    const Z: usize = size_of::<T>() + 1;
}
fn two() -> i64 {
    let mut r = 0;
    {
        const X: i64 = 4;
        r += X;
    }
    {
        const X: i64 = 40;
        r += X;
    }
    r
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(S::<u8>::Q);
    p(S::<i32>::Q);
    p(S::<Option<i32>>::Q);
    p(<u8 as A>::K);
    p(<i32 as A>::K);
    p(<Option<i32> as A>::K);
    p(<Option<Option<u8>> as A>::L);
    p(W::<i32, 4>::M as i64);
    p(W::<i32, 4>::Z as i64);
    p(W::<u64, 2>::Z as i64);
    p(two());
    0
}
