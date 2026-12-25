// b215x (rust-const-stale-1225): b215 with its fault planted (RF_FAULTS, rf-const-stale): the value of before the write is read
// expect: ready
// expect: prints 1 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
static A: i32 = { let mut x = 1; let p = &raw const x; x = 2; unsafe { *p } };
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
