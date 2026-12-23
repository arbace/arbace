// b96 (rust-diff-1223; rustc's output): the constants patterns name: negative, char, bool and float ones, one evaluated, a trait's at a type (the
// trait's default was taken for the impl's own in silence), an `as` that wraps (300u32 as u8 was 300), and `Self::N` in a length the
// type's own (any type's inherent N was taken in silence)
// expect: ready
// expect: prints 1 2 3 4 5 6 1 2 3 1 1 1 2 1 1 1 1 1 3 1 1 1 2 3 2 84 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
const NEG: i64 = -7;
const CH: char = '\n';
const T: bool = true;
const S: &str = "ab";
const F: f64 = 1.5;
const SUM: i32 = 3 * 4 - 20;
const HI: u8 = b'z';
const M: i32 = i32::MIN;
const SH: u32 = 1 << 5;
const TR: u8 = 300u32 as u8;
const TI: i8 = 200u8 as i8;
impl Tr for u16 { const K: i64 = 17; }
trait Tv { const D: i64 = 5; }
impl Tv for u16 { const D: i64 = 18; }
struct P;
impl P { const A: i16 = -2;
const Q: i16 = Self::A * 3; }
trait Tr { const K: i64;
const D: i64 = Self::K + 1; }
impl Tr for u8 { const K: i64 = 5; }
impl Tr for i8 { const K: i64 = -6;
const D: i64 = 9; }
fn f(x: i64) -> i64 { match x { NEG => 1, <u8 as Tr>::K => 2, <u8 as Tr>::D => 3, <i8 as Tr>::K => 4, <i8 as Tr>::D => 5, _ => 6 } }
fn g(x: i16) -> i64 { match x { P::A => 1, P::Q => 2, _ => 3 } } mod s { use super::p;
trait T { const N: usize;
fn f(&self) -> i64; }
struct A;
impl A { const N: usize = 7; }
struct B(u8);
impl T for B { const N: usize = 3;
fn f(&self) -> i64 { let a = [1u8; Self::N]; a.len() as i64 } }
struct C<const M: usize>;
impl<const M: usize> C<M> { const N: usize = 2;
fn g() -> i64 { let a = [0u16; Self::N]; a.len() as i64 } }
struct D;
impl T for D { const N: usize = 4;
fn f(&self) -> i64 { let a: [u8; Self::N] = [1; Self::N]; a.len() as i64 + size_of::<[u16; Self::N]>() as i64 * 10 } } pub fn run() { p(B(1).f());
p(C::<4>::g());
p(D.f()); } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(f(-7));
    p(f(5));
    p(f(6));
    p(f(-6));
    p(f(9));
    p(f(1));
    p(g(-2));
    p(g(-6));
    p(g(0));
    p(match '\n' { CH => 1, _ => 2 });
    p(match true { T => 1, _ => 2 });
    p(match 18i64 { <u16 as Tr>::D => 1, 5 => 7, _ => 2 });
    p(match 5i64 { <u16 as Tv>::D => 1, 18 => 7, _ => 2 });
    p(match 18i64 { <u16 as Tv>::D => 1, _ => 2 });
    p(match 44u8 { TR => 1, _ => 2 });
    p(match -56i8 { TI => 1, _ => 2 });
    p(match 1.5f64 { F => 1, _ => 2 });
    p(match -8i32 { SUM => 1, M => 3, _ => 2 });
    p(match i32::MIN { SUM => 1, M => 3, _ => 2 });
    p(match b'q' { b'a'..=HI => 1, _ => 2 });
    p(match 32u32 { SH => 1, _ => 2 });
    p(match -7i64 { NEG..=-1 => 1, _ => 2 });
    p(match (Some(-7i64), 'x') { (Some(NEG), CH) => 1, (Some(NEG), _) => 2, _ => 3 }); s::run();
    0
}
