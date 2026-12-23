// b89 (rust-traits-2-1223; rustc's output): a constant in a pattern is the one its path names, whatever its name: an associated one, a trait's, a range's end, of each kind of type
// expect: ready
// expect: prints 123546 7 1234567 8 123 123 1234 123 123 12|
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
struct S;
impl S { const MAX: i32 = 3; const MIN: i32 = -3; }
mod m { pub const MAX: u8 = 9; pub const K: u8 = 1 + 1; }
trait T { const MAX: u8; const Z: u8 = 8; }
impl T for S { const MAX: u8 = 4; }
const MAX: i32 = 5;
const C: char = 'x';
const U: &[u8] = b"ab";
const O: Option<u8> = Some(3);
const Z: Option<u8> = None;
const P: (u8, i32) = (1, -2);
const F: f64 = 1.5;
#[derive(PartialEq, Eq)]
struct Nt(u8);
impl Nt { const K: Nt = Nt(4); const L: Self = Self(5); }
const CC: u8 = C as u8;
const HI: u8 = 0xFF << 4;
const NB: i32 = !(3 << 2) / 2;
fn a(x: i32) -> i32 { match x { MAX => 1, S::MAX => 2, S::MIN..=0 => 3, i32::MAX => 4, NB => 7, i32::MIN..=-9 => 6, _ => 5 } }
fn b(x: u8) -> i32 { match x { m::MAX => 1, m::K => 2, <S as T>::MAX => 3, <S as T>::Z => 4, CC => 5, HI => 8, u8::MAX => 6, _ => 7 } }
fn c(x: char) -> i32 { match x { C => 1, 'a'..=C => 2, _ => 3 } }
fn d(x: &[u8]) -> i32 { match x { U => 1, b"c" => 2, _ => 3 } }
fn e(x: Option<u8>) -> i32 { match x { O => 1, Z => 2, Some(m::K) => 3, _ => 4 } }
fn f(x: (u8, i32)) -> i32 { match x { P => 1, (1, _) => 2, _ => 3 } }
fn g(x: Nt) -> i32 { match x { Nt::K => 1, Nt::L => 2, Nt(_) => 3 } }
fn h(x: f64) -> i32 { match x { F => 1, _ => 2 } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(5) * 100000 + a(3) * 10000 + a(-3) * 1000 + a(-4) * 100 + a(i32::MAX) * 10 + a(-10), a(-6), b(9) * 1000000 + b(2) * 100000 + b(4) * 10000 + b(8) * 1000 + b(120) * 100 + b(255) * 10 + b(0), b(0xF0), c('x') * 100 + c('b') * 10 + c('z'), d(b"ab") * 100 + d(b"c") * 10 + d(b"a"), e(Some(3)) * 1000 + e(None) * 100 + e(Some(2)) * 10 + e(Some(9)), f((1, -2)) * 100 + f((1, 2)) * 10 + f((0, 0)), g(Nt(4)) * 100 + g(Nt(5)) * 10 + g(Nt(6)), h(1.5) * 10 + h(1.0));
    0
}
