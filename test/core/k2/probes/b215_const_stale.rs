// b215 (rust-const-stale-1225; rustc prints 2): a borrow's allocation is a copy of the local, so a local written again while a pointer to it lives is
// refused by the name of its static
// expect: refused unsupported no value for static A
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
