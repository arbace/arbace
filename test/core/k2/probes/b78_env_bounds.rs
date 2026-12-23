// b78 (rust-traits-1223; rustc's output): an impl's bound met by a where clause on a concrete type; a bound on an associated type not
// known yet, which may hold; an impl's own bound that tells its function's literal
// expect: ready
// expect: prints 1 1 1 2 1 9|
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
struct H<X>(X);
impl<X: Into<u64>> H<X> { fn m(&self) -> i32 { 1 } }
trait Q { fn m(&self) -> i32 { 9 } }
impl<T> Q for H<T> {}
trait Tr { type B; fn b(&self) -> Self::B; }
impl Tr for u8 { type B = u8; fn b(&self) -> u8 { *self } }
fn e1<X>(x: X) -> i32 where u64: From<X> { H(x).m() }
fn e2<X>(x: X) -> i32 where X: Tr, u64: From<X::B> { H(x.b()).m() }
struct U<P>(P);
impl<P: Tr> U<P> where P::B: Copy { fn new(p: P) -> Self { U(p) } fn m(&self) -> i32 { 1 } }
trait Sz { fn sz(&self) -> i32; }
impl Sz for u16 { fn sz(&self) -> i32 { 2 } }
impl Sz for i32 { fn sz(&self) -> i32 { 4 } }
trait Is { type I; }
struct R<A>(A);
impl<A> Is for R<A> { type I = A; }
struct T0<P>(P);
impl<P: Is<I = u16>> T0<P> { fn new(p: P) -> Self { T0(p) } }
trait Add2<X> { fn add2(self, x: X) -> i32; }
impl<X> Add2<X> for i32 { fn add2(self, x: X) -> i32 { 1 } }
fn e3<X>(x: X) -> i32 where i32: Add2<X> { 5i32.add2(x) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d\n".as_ptr() as *mut i8, e1(1u8), e2(1u8), U::new(1u8).m(), T0::new(R(7)).0.0.sz(), e3(1u8), H(c"").m());
    0
}
