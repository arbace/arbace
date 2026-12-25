// b223 (rust-small-consts-1225; rustc: E0391): two statics, each the other's value
// expect: refused unsupported no value for static
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static A1: i32 = B1; static B1: i32 = A1;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(A1 as i64); 0 }
