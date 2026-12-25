// b217 (rust-const-stale-1225; rustc prints 2): b216, the lifetime cut in another function, whose raw pointer the static's own body has not
// expect: refused unsupported no value for static A
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
const unsafe fn ext<'a>(q: &i32) -> &'a i32 { unsafe { &*(q as *const i32) } }
static A: i32 = { let mut x = 1; let r = unsafe { ext(&x) }; x = 2; *r };
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
