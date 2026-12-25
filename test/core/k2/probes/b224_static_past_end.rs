// b224 (rust-small-consts-1225; rustc: E0080): a static that reads past another's end
// expect: refused unsupported no value for static R3
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
static X: [i32; 2] = [1, 2]; static R3: i32 = X[2];
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { p(R3 as i64); 0 }
