// b65 (rust-traits-1223; rustc's output): an impl's trait in the items nested in it; a trait named in a path by the innermost block's
// import, a type through a module's; an inherent impl whose bounds are not met; two bounds of one trait, decided by an argument, by the type
// expected
// expect: ready
// expect: prints 13 3 2 2 21 200 5 6 6 5 4 2 3 7|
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
    pub trait T { fn k(&self) -> i32 { 1 } fn u(&self) -> i32 { 3 } }
    impl T for u8 {}
    pub struct S; impl S { pub fn v() -> i32 { 100 } }
}
mod b { pub trait T { fn k(&self) -> i32 { 2 } } impl<X> T for X {} pub struct S; impl S { pub fn v() -> i32 { 200 } } }
struct Q(u8);
impl a::T for Q {
    fn k(&self) -> i32 { fn h(x: &u8) -> i32 { const fn z() -> i32 { 10 } struct L; impl L { fn q() -> i32 { use a::T as _; 3u8.u() } } z() + L::q() } h(&self.0) }
    fn u(&self) -> i32 { fn h(x: &u8) -> i32 { x.u() } h(&self.0) }
}
fn p1() -> i32 { use a::T; { use b::T; <u8 as T>::k(&1) } }
fn p2() -> i32 { use a::T; { use b::T; T::k(&1u8) } }
fn p3() -> i32 { use a::T; let x = { use b::T; <u8 as T>::k(&1) }; x * 10 + <u8 as T>::k(&1) }
fn p4() -> i32 { use a as m; { use b as m; m::S::v() } }
#[derive(Clone, Copy)]
struct C; struct N; struct D<P>(P);
impl<P: Copy> D<P> { fn i(&self) -> i32 { 5 } fn n() -> i32 { 5 } }
trait I { fn i(&self) -> i32 { 6 } fn n() -> i32 { 6 } }
impl<P> I for D<P> {}
fn d1<P>(x: D<P>) -> i32 { x.i() }
trait Put<X> { fn put(&self, x: X) -> i32; }
impl Put<u32> for C { fn put(&self, x: u32) -> i32 { 3 } }
impl Put<i32> for C { fn put(&self, x: i32) -> i32 { 4 } }
trait Get<X> { fn get(&self) -> X; }
impl Get<u8> for C { fn get(&self) -> u8 { 255 } }
impl Get<i8> for C { fn get(&self) -> i8 { 2 } }
fn t1<X: Put<u32> + Put<i32>>(x: X, y: i32) -> i32 { x.put(y) }
fn t2<X: Get<u8> + Get<i8>>(x: X) -> i8 { let v: i8 = x.get(); v }
fn t3<X: Put<i32> + Put<u32>>(x: X) -> i32 { X::put(&x, 1u32) }
trait K: Put<u32> + Put<i32> { fn go(&self) -> i32 { self.put(1u32) + self.put(1i32) } }
impl K for C {}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    use a::T;
    printf(c"%d %d %d %d %d %d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, Q(1).k(), Q(1).u(), p1(), p2(), p3(), p4(), D(1u8).i(), D(N).i(), d1(D(C)),
           D::<C>::n(), t1(C, 5), t2(C) as i32, t3(C), C.go());
    0
}
