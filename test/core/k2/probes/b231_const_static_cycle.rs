// b231 (rust-small-consts-2-1225; rustc: E0391): a constant and a static, each the other's value
// expect: refused unsupported
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static S1: usize = C1; const C1: usize = S1;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(S1 as i64); p(C1 as i64); unsafe { printf(c"\n".as_ptr() as *const u8); } 0 }
