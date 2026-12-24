// expect: ready
// expect: prints 7 8 |
// b161 (rust-front-diff-4-1224): the derives of a type inside a function's body
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    { #[derive(Clone, Copy, PartialEq)] struct P(i32); let p = P(7); let q = p; if p == q { let r = p.clone(); unsafe { printf(c"%d ".as_ptr() as *const u8, r.0); } } }
    { #[derive(Clone, Copy)] struct P { v: i64 } let p = P { v: 0 }; let q = p; unsafe { printf(c"%d \n".as_ptr() as *const u8, (p.v + q.v) as i32 + 8); } }
    0
}
