// b227 (rust-small-consts-1225; rustc: E0080): an inline const that panics at one instance
// expect: refused unsupported const unevaluated
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn n<const N: usize>() -> usize { const { assert!(N > 0); N } }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(n::<2>() as i64); p(n::<0>() as i64); 0 }
