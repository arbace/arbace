// b110 (rust-diff-1223; rustc's output; its review's programs): lengths by an inherent constant before a trait's, a trait's by the type alone,
// a primitive's, a generic impl's with a const parameter, a type and a trait shadowed in a block (`S::N` took the outer S's, in silence)
// expect: ready
// expect: prints 3 30 3 5 6 14 21 9 10 2 255 255 8 4 6 1 12 21 6 122 201 8 112 4 9 5 45 54 8 2 3 1 5 4 2 7 2 7 8 3 4 255 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
mod l1 {
use super::*;
trait T { const N: usize; const M: usize = Self::N + 1; } struct S; impl S { const N: usize = 3; const M: usize = 30; } impl T for S { const N: usize = 5; } struct R; impl R { const N: usize = 7; } impl T for R { const N: usize = Self::N * 2; const M: usize = Self::N + <Self as T>::N; } struct Q; impl T for Q { const N: usize = 9; }
pub fn run() {
p(sz(&[0u8; S::N])); p(sz(&[0u8; S::M])); p(sz(&[0u8; <S>::N])); p(sz(&[0u8; <S as T>::N])); p(sz(&[0u8; <S as T>::M])); p(sz(&[0u8; <R as T>::N])); p(sz(&[0u8; <R as T>::M])); p(sz(&[0u8; Q::N])); p(sz(&[0u8; Q::M]));
}
}
mod l3 {
use super::*;
trait T { const MAX: usize; const BITS: usize; } impl T for u8 { const MAX: usize = 2; const BITS: usize = 4; } impl T for bool { const MAX: usize = 6; const BITS: usize = 1; }
pub fn run() {
p(sz(&[0u8; <u8 as T>::MAX])); p(sz(&[0u8; u8::MAX as usize])); p(sz(&[0u8; <u8>::MAX as usize])); p(sz(&[0u8; <u8>::BITS as usize])); p(sz(&[0u8; <u8 as T>::BITS])); p(sz(&[0u8; bool::MAX])); p(sz(&[0u8; <bool>::BITS]));
}
}
mod l4 {
use super::*;
trait L { const N: usize; } impl L for u8 { const N: usize = 1; } impl L for u16 { const N: usize = 2; } impl<A: L, B: L> L for (A, B) { const N: usize = A::N * 10 + B::N; } impl<A: L, const K: usize> L for [A; K] { const N: usize = A::N * K; } struct W<T>(T); impl<T: L> L for W<T> { const N: usize = <T as L>::N + 100; } impl<T> L for &T { const N: usize = size_of::<T>(); }
pub fn run() {
p(sz(&[0u8; <(u8, u16) as L>::N])); p(sz(&[0u8; <(u16, u8) as L>::N])); p(sz(&[0u8; <[u16; 3] as L>::N])); p(sz(&[0u8; <W<(u16, u16)> as L>::N])); p(sz(&[0u8; <W<W<u8>>>::N])); p(sz(&[0u8; <&u64 as L>::N])); p(sz(&[0u8; <((u8, u8), u16) as L>::N]));
}
}
mod l5 {
use super::*;
trait L { const N: usize; } struct A; struct B; impl L for A { const N: usize = 4; } impl L for B { const N: usize = 5; } struct Z<const N: usize>; impl<const N: usize> Z<N> { fn g(&self) -> i64 { N as i64 } } fn f<const N: usize>() -> i64 { N as i64 } fn h<const N: usize, T: L>() -> i64 { (N * 10 + T::N) as i64 }
pub fn run() {
p(f::<{ <A as L>::N }>()); p(f::<{ B::N + A::N }>()); p(Z::<{ <B>::N }>.g()); p(h::<{ A::N }, B>()); p(h::<{ B::N }, A>()); let z: Z<{ A::N * 2 }> = Z; p(z.g());
}
}
mod l7 {
use super::*;
trait L { const N: usize; } impl L for u8 { const N: usize = 1; } fn a() -> i64 { trait L { const N: usize; } impl L for u8 { const N: usize = 2; } sz(&[0u8; <u8 as L>::N]) }
pub fn run() {
p(a()); { trait L { const N: usize; } impl L for u8 { const N: usize = 3; } p(sz(&[0u8; <u8 as L>::N])); } p(sz(&[0u8; <u8 as L>::N])); struct S; { impl S { const N: usize = 4; } } { struct S; impl S { const N: usize = 5; } p(sz(&[0u8; S::N])); } p(sz(&[0u8; S::N]));
}
}
mod own {
use super::*;
trait L { const N: usize; }
struct W<T>(T);
impl<T> L for W<T> { const N: usize = 7; }
impl W<u16> { const N: usize = 2; }
impl<T> L for &T { const N: usize = size_of::<T>(); }
trait C<T> { const M: usize; }
impl C<u8> for i8 { const M: usize = 3; }
impl C<u16> for i8 { const M: usize = 4; }
const X: u8 = !0;
pub fn run() {
p(sz(&[0u8; <W<u16>>::N])); p(sz(&[0u8; <W<u8>>::N])); p(sz(&[0u8; W::<u16>::N])); p(sz(&[0u8; W::<u8>::N])); p(sz(&[0u8; <&u64 as L>::N]));
p(sz(&[0u8; <i8 as C<u8>>::M])); p(sz(&[0u8; <i8 as C<u16>>::M])); p(sz(&[0u8; X as usize]));
}
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    l1::run();
    l3::run();
    l4::run();
    l5::run();
    l7::run();
    own::run();
    0
}
