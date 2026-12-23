// b89b (rust-traits-2-1223; rustc's output): a generic impl's own constant at the instance's arguments, a trait's default value, a projection's constant
// expect: ready
// expect: prints 4 5 6 20 69 101 9777 1888 796|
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
trait T { const C: i32 = 9; const D: i32; type I: T2; }
trait T2 { const NN: i32; }
impl T2 for u8 { const NN: i32 = 7; }
impl T2 for i32 { const NN: i32 = 8; }
impl T for u16 { const D: i32 = 3; type I = u8; }
impl T for u8 { const C: i32 = 1; const D: i32 = Un::L; type I = i32; }
struct Un;
impl Un { const K: i32 = 4; const L: i32 = Self::K + 1; }
struct Mx<const R: usize, const Q: usize>([[u8; Q]; R]);
impl<const R: usize, const Q: usize> Mx<R, Q> { const S: usize = R * Q; fn s(&self) -> i32 { Self::S as i32 } }
struct Bx<X>(X);
impl<X: T> Bx<X> { const E: i32 = X::D * 2; fn e(&self) -> i32 { Self::E * 10 + X::C } }
fn a<X: T>() -> i32 { X::I::NN * 100 + <X::I>::NN * 10 + <X::I as T2>::NN + X::C * 1000 }
const NAME: &[u8] = b"abc";
const PAIR: (i32, u8) = (40, 5);
impl Un { const N2: &'static [u8] = b"d"; const Q: (u8, i32) = (6, 700); }
fn len(x: &[u8]) -> i32 { x.len() as i32 * 10 + (x[0] - 96) as i32 }
fn b() -> i32 { let n = NAME; let p = PAIR; let q = &Un::Q; len(n) + p.0 + p.1 as i32 + len(Un::N2) + q.1 + q.0 as i32 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, Un::K, Un::L, Mx::<2, 3>([[0; 3]; 2]).s(), Mx::<4, 5>([[0; 5]; 4]).s(), Bx(1u16).e(), Bx(1u8).e(), a::<u16>(), a::<u8>(), b());
    0
}
