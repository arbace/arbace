// b120 (rust-refuse-2-1223; rustc's output): a trait's methods that return `impl N`, by the impl and by the default body
// expect: ready
// expect: prints 14000 1 21004 9000 6000 1 206 545 206 6 9 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
trait N { fn n(&self) -> i64; } impl N for u8 { fn n(&self) -> i64 { *self as i64 } } impl N for u16 { fn n(&self) -> i64 { *self as i64 * 1000 } } impl<A: N, B: N> N for (A, B) { fn n(&self) -> i64 { self.0.n() * 7 + self.1.n() } }
trait O { fn o(&self) -> impl N { 1u8 } fn q<T: N>(&self, t: T) -> (u8, impl N) { (2, t) } }
impl O for u8 { fn o(&self) -> impl N { *self as u16 * 2 } }
impl O for u16 { fn q<T: N>(&self, t: T) -> (u8, impl N) { (5, (t, 3u8)) } }
struct W<X>(X); impl<X: N + Copy> O for W<X> { fn o(&self) -> impl N { (self.0, 4u8) } }
impl O for i8 { fn o(&self) -> u16 { 9 } }
fn t<T: O>(t: T) -> i64 { t.o().n() } fn u<T: O>(t: T) -> i64 { let (a, b) = t.q(6u8); a as i64 * 100 + b.n() }
struct Cu(i64); impl Iterator for Cu { type Item = i64; fn next(&mut self) -> Option<i64> { if self.0 == 0 { None } else { self.0 -= 1; Some(self.0) } } } trait It { fn all(&self) -> impl Iterator<Item = i64>; } impl It for [i64; 3] { fn all(&self) -> impl Iterator<Item = i64> { Cu(self[2] + 1) } } fn s<T: It>(t: &T) -> i64 { let mut a = 0; for x in t.all() { a += x; } a }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
p(t(7u8)); p(t(7u16)); p(t(W(3u16))); p(t(1i8)); p(3u8.o().n()); p(2u16.o().n()); p(u(1u8)); p(u(1u16)); p(u(W(2u8))); p(s(&[1, 2, 3])); p(1i8.o() as i64);
0 }
