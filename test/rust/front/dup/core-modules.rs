// rust-core-modules-1224: what the run of the items' checks over core's own modules found (doc/rust/FRONTEND-SURVEY.md): each a right program
// of the same shape (cm-pattern-copy: E0204 thrice before).
//# cm-pattern-copy
// rf: bodies
// rf: lines
#![feature(pattern_types, pattern_type_macro)]
use std::pat::pattern_type; 
#[derive(Clone, Copy)] struct A(pattern_type!(u32 is 1..));
#[derive(Clone, Copy)] struct B(pattern_type!(char is 'a'..='z'));
struct C<T: ?Sized>(pattern_type!(*const T is !null)); impl<T: ?Sized> Clone for C<T> { fn clone(&self) -> Self { *self } } impl<T: ?Sized> Copy for C<T> {}
fn c<T: Copy>() {} fn main() { c::<A>(); c::<B>(); c::<C<str>>(); }
//# cm-untold-types
// rf: bodies
#![allow(warnings)]
#[derive(Clone, Copy)] struct Gg(__m128i, __m256i); #[derive(Clone, Copy, Debug)] struct H { a: __m128 }
use std::arch::x86_64::*;
#[derive(Clone, Copy, Debug)] struct S<T: Copy>(T); fn c<T: Copy + Clone + std::fmt::Debug + Send>(t: T) {}
fn f(x: S<__m128i>, y: __m256) -> S<Option<__m128i>> { let z = y; let w = y; c(y); c(x); c([x.0; 2]); S(Some(x.0)) } struct G(S<__m128i>); type A = S<[__m256; 2]>;
impl From<G> for __m128i { fn from(g: G) -> __m128i { g.0.0 } }
fn main() { let x: Option<Gg> = None; let y = x; let z = x; }
