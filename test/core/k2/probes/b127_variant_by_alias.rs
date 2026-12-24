// b127 (rust-refuse-2-1223; rustc's output): `Self::C` and an alias's variant in a pattern, an expression and a length (refused by name before)
// expect: ready
// expect: prints 1 2 2 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
#[derive(PartialEq, Eq, Clone, Copy)] enum E { A, B(u8), C } impl E { const D: Self = Self::C; const F: E = Self::B(4); }
enum K { P, Q } struct S; impl S { const N: usize = K::Q as usize + 1; }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
p(match E::C { E::D => 1, _ => 0 }); p(match E::B(4) { E::D => 1, E::F => 2, _ => 0 }); p(sz(&[0u8; S::N]));
0 }
