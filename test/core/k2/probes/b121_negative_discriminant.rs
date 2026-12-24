// b121 (rust-refuse-2-1223; rustc's output): an enum with a negative discriminant: its tag signed (`K::R => ` was the other arm)
// expect: ready
// expect: prints 1 1 1 1 -3 0 0 0 0 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
#[derive(PartialEq, Eq, Clone, Copy)] enum K { P = 5, R = -3 } const fn mk() -> K { K::R } const G: K = mk(); const H: K = K::R; #[derive(PartialEq, Eq, Clone, Copy)] enum M { P = 5, R = 9 } const fn mm() -> M { M::R } const N: M = mm();
fn a(x: K) -> i64 { match x { K::R => 1, _ => 0 } } fn b(x: K) -> i64 { match x { H => 1, _ => 0 } } fn c(x: K) -> i64 { match x { G => 1, _ => 0 } } fn d(x: M) -> i64 { match x { N => 1, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 { p(a(K::R)); p(b(K::R)); p(c(K::R)); p(d(M::R)); p(K::R as i64); p(a(K::P)); p(b(K::P)); p(c(K::P)); p(d(M::P)); 0 }
