// b88 (rust-traits-2-1223; rustc's output): a type alias or a projection before an enum's variant or a struct's fields, in expressions and patterns
// expect: ready
// expect: prints 1 7 9 1 6 3 14 100 8 3|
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
#[derive(Clone, Copy)]
enum En { V, W(i32), Z { a: i32 } }
type Al = En;
enum Ge<T, U> { A(T), B { u: U }, N }
type G1<T> = Ge<T, i32>;
type G2 = G1<i32>;
struct Tu(i32, i32);
type Ta = Tu;
struct St { x: i32 }
type Sa = St;
trait Has { type E; fn v(&self) -> i32; }
impl Has for u8 { type E = En; fn v(&self) -> i32 { 0 } }
fn a(x: En) -> i32 { match x { <u8 as Has>::E::V => 1, Al::W(y) => y, Al::Z { a } => a } }
fn b(x: G2) -> i32 { match x { G2::A(t) => t, Ge::B { u } => u + 10, G1::N => 100 } }
fn c() -> i32 { let Ta { 0: p, 1: q } = Tu(1, 2); let Sa { x } = Sa { x: 5 }; p + q + x }
impl En { fn s(self) -> i32 { match self { Self::V => 1, Self::W(x) => x + 1, Self::Z { a } => a + 2 } } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(Al::V), a(Al::W(7)), a(Al::Z { a: 9 }), a(<En>::V), a(<<u8 as Has>::E>::W(6)), b(G2::A(3)), b(G1::B { u: 4 }), b(G1::N), c(), Al::W(2).s());
    0
}
