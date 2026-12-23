// b64 (rust-traits-1223; rustc's output): every step's bounds and trait objects are candidates before a trait in scope is asked
// expect: ready
// expect: prints 1 1 1 11 1 5 21 1 2 2|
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
mod a {
    pub trait T { fn m(&self) -> i32 { 1 } fn w(&mut self) -> i32 { 11 } }
    impl T for u8 {}
    pub trait S: T { fn s(&self) -> i32 { 21 } }
    impl S for u8 {}
}
mod b {
    pub trait T { fn m(&self) -> i32 { 2 } fn w(&mut self) -> i32 { 12 } fn s(&self) -> i32 { 22 } }
    impl<X: ?Sized> T for X {}
}
mod c { pub struct D<P>(pub P); impl<P> core::ops::Deref for D<P> { type Target = P; fn deref(&self) -> &P { &self.0 } } }
fn f1<P: a::T>(x: &P) -> i32 { use b::T; x.m() }
fn f2(x: &dyn a::T) -> i32 { use b::T; x.m() }
fn f3(x: &impl a::T) -> i32 { use b::T; x.m() }
fn f4<P: a::T>(x: &mut P) -> i32 { use b::T; x.w() }
fn f5(x: &&dyn a::S) -> i32 { use b::T; (**x).m() }
// (a trait that has only the by-value step: the parameter's own bound a step on loses to it)
trait V { fn m(self) -> i32; }
impl<'a, P> V for &'a &'a P { fn m(self) -> i32 { 5 } }
fn f6<P: a::T>(x: &&P) -> i32 { x.m() }
fn f7(x: &dyn a::S) -> i32 { use b::T; x.s() }
fn f8<P: a::T>(x: c::D<&P>) -> i32 { use b::T; x.0.m() }
fn f9(x: &mut (dyn a::S + Send)) -> i32 { use b::T; x.m() }
fn g<P>(x: &P) -> i32 { use b::T; x.m() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let mut u = 7u8;
    printf(c"%d %d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, f1(&u), f2(&u), f3(&u), f4(&mut u), f5(&(&7u8 as &dyn a::S)), f6(&&u), f7(&u), f8(c::D(&u)),
           f9(&mut 7u8), g(&u));
    0
}
