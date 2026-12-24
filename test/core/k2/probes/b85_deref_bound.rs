// b85 (rust-traits-2-1223; rustc's output): a type parameter's, a projection's or an opaque type's Deref bound is a step of autoderef: a method, a field, an index, a call
// expect: ready
// expect: prints 11 7 7 1 5 8 9|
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
use core::ops::{Deref, DerefMut};
struct S { f: i32, v: [i32; 2] }
impl S { fn m(&self) -> i32 { self.f } fn mm(&mut self) { self.f += 1; } }
struct B<T>(T);
impl<T> Deref for B<T> { type Target = T; fn deref(&self) -> &T { &self.0 } }
impl<T> DerefMut for B<T> { fn deref_mut(&mut self) -> &mut T { &mut self.0 } }
fn s() -> S { S { f: 1, v: [7, 8] } }
fn a<X: Deref<Target = S>>(x: X) -> i32 { x.m() + x.f + x.v[1] + (*x).f }
fn b<X: DerefMut<Target = S>>(mut x: X) -> i32 { x.mm(); x.f += 3; x.v[0] = 2; x.f + x.v[0] }
fn c<X: Deref<Target = [i32]>>(x: X) -> i32 { x.len() as i32 + x[0] }
fn d<X: Deref>(x: X) -> i32 where X::Target: Deref<Target = S> { x.m() }
fn e<X: Deref<Target = F>, F: Fn(i32) -> i32>(x: X) -> i32 { x(1) + (*x)(2) }
trait D2: Deref<Target = S> {}
impl<T: Deref<Target = S>> D2 for T {}
fn f<X: D2>(x: X) -> i32 { x.m() + x.v[0] }
fn mk() -> impl Deref<Target = S> { B(s()) }
fn g() -> i32 { let x = mk(); x.m() + x.f + mk().v[0] }
fn inc(x: i32) -> i32 { x + 1 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(&s()), b(B(s())), c(&[5, 6][..]), d(B(B(s()))), e(&inc), f(B(s())), g());
    0
}
