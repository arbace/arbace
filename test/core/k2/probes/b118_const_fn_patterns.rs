// b118 (rust-refuse-2-1223; rustc's output): a const fn's call and a constant of a value in a pattern, by evaluation (refused by name before)
// expect: ready
// expect: prints 1 2 0 1 0 2 1 0 2 3 1 0 1 0 1 2 0 1 2 0 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
const fn dbl(x: u8) -> u8 { x * 2 } const fn rec(n: u8) -> u8 { if n == 0 { 1 } else { rec(n - 1) * 2 } }
#[derive(PartialEq, Eq, Clone, Copy)] struct Q { a: u8, b: (u16, bool) } #[derive(PartialEq, Eq, Clone, Copy)] enum E { A, B(u8), C { x: i32 } } #[derive(PartialEq, Eq, Clone, Copy)] enum K { P = 5, R = -3 }
const fn mq(a: u8) -> Q { Q { a, b: (a as u16 * 3, a > 1) } } const fn me(k: u8) -> E { match k { 0 => E::A, 1 => E::B(9), _ => E::C { x: -4 } } } const fn mk() -> K { K::R } const fn ar() -> [u8; 3] { [1, dbl(1), 3] } const fn op(k: u8) -> Option<u8> { if k == 0 { None } else { Some(k) } }
const A: u8 = dbl(21); const B: u8 = rec(5); const C: Q = mq(2); const D: E = me(1); const F: E = me(2); const G: K = mk(); const H: [u8; 3] = ar(); const I: Option<u8> = op(0); const J: Option<u8> = op(3); const L: Option<Option<u8>> = Some(op(0));
fn a(x: u8) -> i64 { match x { A => 1, B => 2, _ => 0 } } fn q(x: Q) -> i64 { match x { C => 1, Q { a: 7, .. } => 2, _ => 0 } } fn e(x: E) -> i64 { match x { D => 1, F => 2, E::A => 3, _ => 0 } } fn k(x: K) -> i64 { match x { G => 1, _ => 0 } } fn h(x: [u8; 3]) -> i64 { match x { H => 1, _ => 0 } } fn i(x: Option<u8>) -> i64 { match x { I => 1, J => 2, _ => 0 } } fn l(x: Option<Option<u8>>) -> i64 { match x { L => 1, None => 2, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
p(a(42)); p(a(32)); p(a(1)); p(q(Q { a: 2, b: (6, true) })); p(q(Q { a: 2, b: (6, false) })); p(q(Q { a: 7, b: (6, false) })); p(e(E::B(9))); p(e(E::B(8))); p(e(E::C { x: -4 })); p(e(E::A)); p(k(K::R)); p(k(K::P)); p(h([1, 2, 3])); p(h([1, 2, 4])); p(i(None)); p(i(Some(3))); p(i(Some(4))); p(l(Some(None))); p(l(None)); p(l(Some(Some(1))));
0 }
