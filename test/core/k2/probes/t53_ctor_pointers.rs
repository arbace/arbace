// t53 (rust-ctor-cast-1224): a tuple constructor made a function pointer, the program's and core's: its body is a shim of rustc's
// (build_ctor), no item of the program's; and functions of each kind that a constant points to. Each check its own exit status; rustc 1.99.1: 0
// expect: status 0
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct Tp(i32);
struct Two(u8, i64);
struct G<T>(T, u8);
enum E { A(i32), B, C(u8, u8) }
static TABLE: [fn(i32) -> Tp; 2] = [Tp, neg];
const K: fn(i32) -> E = E::A;
const D: fn(i32) -> i32 = dbl;
const L: fn(i32) -> i32 = |x| x.wrapping_add(3);
const S: fn(u8) -> u8 = same::<u8>;
const M: fn(&Tp) -> i32 = <Tp as Val>::val;
trait Val { fn val(&self) -> i32; }
impl Val for Tp { fn val(&self) -> i32 { self.0 } }
impl<T> G<T> { const F: fn(T, u8) -> G<T> = G::<T>; }
fn dbl(x: i32) -> i32 { x.wrapping_mul(2) }
fn same<T: Copy>(x: T) -> T { x }
fn neg(x: i32) -> Tp { Tp(0 - x) }
fn made<T: Copy>(x: T) -> T { let f: fn(T, u8) -> G<T> = G::<T>; f(x, 1).0 }
fn pick(n: i32) -> fn(i32) -> Tp { if n > 5 { Tp } else { neg } }
fn check(n: i32) -> i32 {
    let f: fn(i32) -> Tp = Tp;
    if f(n).0 != n { return 1; }
    let a = Tp as usize;
    if a == 0 || a != f as usize { return 2; }
    let g: fn(i32) -> Tp = unsafe { core::mem::transmute(a) };
    if g(32).0 != 32 { return 3; }
    if (E::A as *const ()).is_null() { return 4; }
    let v: fn(i32) -> E = E::A;
    if !matches!(v(n), E::A(m) if m == n) { return 5; }
    let c: fn(u8, u8) -> E = E::C;
    if !matches!(c(1, 2), E::C(1, 2)) { return 6; }
    let t: fn(u8, i64) -> Two = Two;
    let w = t(3, -4);
    if w.0 != 3 || w.1 != -4 { return 7; }
    if made(7i64) != 7 || made(8u8) != 8 { return 8; }
    let s: fn(i32) -> Option<i32> = Some;
    if !matches!(s(n), Some(m) if m == n) { return 9; }
    if TABLE[0](n).0 != n || TABLE[1](n).0 != -n { return 10; }
    if !matches!(K(n), E::A(m) if m == n) { return 11; }
    if pick(6)(2).0 != 2 || pick(1)(2).0 != -2 { return 12; }
    let r: &'static [fn(i32) -> Tp; 1] = &[Tp];
    if r[0](n).0 != n { return 13; }
    if D(16) != 32 || L(1) != 4 || S(9) != 9 || M(&Tp(5)) != 5 { return 14; }
    let h = G::<i64>::F;
    if h(4, 1).0 != 4 || G::<i32>::F(6, 1).0 != 6 { return 15; }
    0
}
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { check(argc + 8) }
