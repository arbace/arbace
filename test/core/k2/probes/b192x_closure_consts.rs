// b192x_closure_consts (rust-numbering-1224): b192 with its fault planted (RF_FAULTS, rf-closure-consts): a closure's constants typed by the closure, not by the function around it, refused
// expect: refused unsupported const unevaluated const main::{closure#0}::{constant#0}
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
