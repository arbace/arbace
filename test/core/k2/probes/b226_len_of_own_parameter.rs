// b226 (rust-small-consts-1225; rustc: the same): by the impl's own constant
// expect: failed mono: an array's length
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
struct S<const N: usize>; impl<const N: usize> S<N> { const K: [u8; N] = [0; N]; fn f() -> usize { let a = [0u8; Self::K.len()]; a.len() } }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(S::<3>::f() as i64); 0 }
