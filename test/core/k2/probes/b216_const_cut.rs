// b216 (rust-const-stale-1225; rustc prints 2): b215 with no raw pointer: a transmute cuts the reference's lifetime from its local's, so the borrow
// checker takes the write; refused by the name of its static
// expect: refused unsupported no value for static A
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
static A: i32 = { let mut x = 1; let r: &'static i32 = unsafe { core::mem::transmute(&x) }; x = 2; *r };
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
