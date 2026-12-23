// b83 (rust-traits-1223; rustc's output): an own trait's associated type in an impl's bound and in two bounds, still pending at the body's
// end; an integer's or a float's variable meets the bounds its types' impls give, no other
// expect: ready
// expect: prints 1 2 9 1 9 9 1 1|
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
trait Tr { type B; }
impl Tr for u8 { type B = u8; }
struct G<X>(X);
impl<X: Tr<B = u8>> G<X> { fn u(&self) -> i32 { 1 } }
fn a<X: Tr<B = u8>>(x: G<X>) -> i32 { x.u() }
trait Two<R> { type O; fn two(&self, r: R) -> Self::O; }
impl Two<u8> for u8 { type O = i32; fn two(&self, r: u8) -> i32 { 1 } }
impl Two<u16> for u8 { type O = i32; fn two(&self, r: u16) -> i32 { 2 } }
fn b<T: Two<u8, O = i32> + Two<u16, O = i32>>(x: T) -> i32 { x.two(1u16) }
trait Q { fn m(&self) -> i32 { 9 } }
struct I<T>(T);
impl<T> Q for I<T> {}
impl<T: Iterator> I<T> { fn m(&self) -> i32 { 1 } }
struct C<T>(T);
impl<T> Q for C<T> {}
impl<T: Copy + Send + PartialOrd + 'static> C<T> { fn m(&self) -> i32 { 1 } }
trait Lu {}
impl Lu for u8 {}
struct L<T>(T);
impl<T> Q for L<T> {}
impl<T: Lu> L<T> { fn m(&self) -> i32 { 1 } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(G(1u8)), b(1u8), I(3).m(), C(3).m(), I(3.0).m(), L(3.0).m(), C(3.0).m(), L(3u8).m());
    0
}
