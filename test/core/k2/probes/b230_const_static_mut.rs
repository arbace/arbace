// b230 (rust-small-consts-2-1225; rustc: E0080): an inline const that reads a `static mut`
// expect: refused unsupported const unevaluated
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static mut MU: usize = 3; fn g<T>() -> usize { const { unsafe { MU } } }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(g::<u8>() as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0 }
