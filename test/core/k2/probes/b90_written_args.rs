// b90 (rust-diff-1223; rustc's output): the generic arguments a path writes, a constant among them: on a struct's literal and pattern, on a
// library struct's, on an enum's segment and its variant's, on a trait's; left out, each literal was an i32 and nothing was said
// expect: ready
// expect: prints 2 1 16 2 2 16 4 2 2 2 2 2 2 2 1 2 2 8 32 32 2 107 80 81 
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
struct W<T, const N: usize> {
    a: [T; N],
}
struct V<T>(T);
enum E<T, const K: u8> {
    A(T),
    B { x: T },
    C,
}
struct F<T = u8> {
    x: T,
}
trait Tr<const N: usize, T> {
    fn t(x: T) -> i64;
}
impl<T, const N: usize> Tr<N, T> for u8 {
    fn t(x: T) -> i64 {
        (N * 10 + size_of::<T>()) as i64
    }
}
trait Tq<T> {
    fn u(x: T) -> i64;
}
impl<T> Tq<T> for u8 {
    fn u(x: T) -> i64 {
        size_of::<T>() as i64
    }
}
trait Tp<const N: usize, T> {
    fn v(x: T) -> i64;
}
impl<const N: usize> Tp<N, u8> for u8 {
    fn v(x: u8) -> i64 {
        N as i64
    }
}
impl<const N: usize> Tp<N, u32> for u8 {
    fn v(x: u32) -> i64 {
        100 + N as i64
    }
}
fn c<A: Tp<3, u8> + Tp<4, u32>>() -> i64 {
    <A as Tp<3, u8>>::v(1) + <A as Tp<4, u32>>::v(1)
}
trait Tl<'a, T> {
    fn l(self, x: T) -> i64;
}
impl<'a> Tl<'a, u8> for &'a u8 {
    fn l(self, x: u8) -> i64 {
        8
    }
}
impl<'a> Tl<'a, i32> for &'a u8 {
    fn l(self, x: i32) -> i64 {
        32
    }
}
trait G {
    fn g() -> i64;
}
impl G for u8 {
    fn g() -> i64 {
        8
    }
}
impl G for i32 {
    fn g() -> i64 {
        32
    }
}
impl<T: G, const N: usize> W<T, N> {
    fn g(&self) -> i64 {
        T::g() * 10 + N as i64
    }
}
const Q: usize = 2;
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(sz(&W::<u8, 2> { a: [88, 16] }));
    p((W::<u8, 1> { a: [200] }.a[0] >> 7) as i64);
    p(sz(&W::<u64, Q> { a: [1, 2] }));
    p(sz(&V::<u16>(3)));
    p(sz(&E::<u8, 3>::A(1)));
    p(sz(&E::B::<u64, 4> { x: 1 }));
    p(sz(&E::<u16, 4>::B { x: 1 }));
    p(sz(&E::C::<u8, 1>));
    p(sz(&E::<u8, 1>::C));
    p(sz(&core::ops::Range::<u8> { start: 1, end: 9 }));
    p(sz(&F::<u16> { x: 1 }));
    let W::<u8, 2> { a: z } = W { a: [1, 2] };
    p(sz(&z));
    p(sz(&W::<_, 2> { a: [1u8, 2] }));
    p(sz(&Option::<u8>::Some(200)));
    if let E::<u8, 3>::A(x) = E::A(1) {
        p(sz(&x));
    }
    p(sz(&Result::<u8, u8>::Ok(1)));
    p(<u8 as Tq<u16>>::u(1));
    let v = 3u8;
    p(<&u8 as Tl<'_, u8>>::l(&v, 1));
    p(<&u8 as Tl<i32>>::l(&v, 1));
    p(<u8 as Tr<3, u16>>::t(1));
    p(sz(&Option::<u8>::None));
    p(c::<u8>());
    p(W::<u8, 0> { a: [] }.g());
    p(W::<u8, 1> { a: [1] }.g());
    0
}
