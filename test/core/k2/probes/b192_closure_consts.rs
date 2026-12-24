// b192_closure_consts (rust-numbering-1224): an inline const in a closure, numbered in the closure (a length and a macro's output there too), and offset_of!'s
// expect: ready
// expect: prints 18 3 17 4 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: usize) { unsafe { printf(c"%d ".as_ptr() as *const u8, x as i32); } }
macro_rules! arr { ($n:expr) => { [1u8; $n] } }
struct P { a: u8, b: u32 }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let a = [0u8; 1 + 2];
    let c = |x: usize| x + arr!(1 + 3).len() + const { 6 } + const { 7 }; p(c(1)); p(a.len());
    p((|| (|| const { 8usize })() + const { 9 })());
    p((|| core::mem::offset_of!(P, a))());
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
