// b221 (rust-small-consts-1225; rustc's output): an inline const of a generic function, of a method, a closure and another inline const, at each instance's arguments
// expect: ready
// expect: prints 4 1 9 2 21 80 1 108 8 101 9 15 5 2 8 21 17 49 42 1005 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
use core::mem::{size_of, align_of};
struct S<T>(T); impl<T> S<T> { const Z: usize = size_of::<T>(); fn f() -> usize { const { Self::Z } } fn g(&self, k: usize) -> usize { let c = |x: usize| x + const { size_of::<T>() * 10 }; c(k) } }
fn h<T>() -> usize { const { align_of::<T>() + 1 } }
fn two<A, B>() -> (usize, usize) { (const { size_of::<A>() }, const { size_of::<B>() + 100 }) }
fn n<const N: usize>() -> usize { let a = const { N * 2 }; a + const { assert!(N > 0); N } }
fn nest<T>() -> usize { const { 1 + const { size_of::<T>() } } }
trait Tr { const K: i32; fn k() -> i32 where Self: Sized { const { Self::K + 1 } } } impl Tr for u8 { const K: i32 = 7; } impl Tr for S<u16> { const K: i32 = 20; }
fn bits<T: Tr>() -> i32 { let v = const { T::K * 2 }; v + const { if size_of::<T>() == 1 { v1::<T>() } else { 9 } } } const fn v1<T>() -> i32 { 3 }
fn plain() -> usize { const { 40 + 2 } }
fn same<'a, T>(x: &'a T) -> usize { fn inner<T>() -> usize { const { size_of::<T>() + 1000 } } inner::<u8>() + const { size_of::<T>() } }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    p(S::<u32>::f() as i64); p(S::<u8>::f() as i64); p(h::<u64>() as i64); p(h::<u8>() as i64); p(S(1u16).g(c as usize) as i64); p(S(1u64).g(0) as i64);
    let (a, b) = two::<u8, u64>(); let (d, e) = two::<u64, u8>(); p(a as i64); p(b as i64); p(d as i64); p(e as i64); p(n::<3>() as i64); p(n::<5>() as i64);
    p(nest::<u32>() as i64); p(nest::<u8>() as i64); p(u8::k() as i64); p(S::<u16>::k() as i64); p(bits::<u8>() as i64); p(bits::<S<u16>>() as i64); p(plain() as i64); p(same(&1u32) as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0
}
