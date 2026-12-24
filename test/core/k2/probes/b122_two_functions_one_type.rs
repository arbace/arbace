// b122 (rust-front-diff-3-1223): a closure's two `return`s are two functions and its type is inferred: rustc refuses it (E0308; the first was
// taken for both, in silence)
// expect: refused E0308
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
fn id(x: i32) -> i32 { x }
fn id3(x: i32) -> i32 { x + 3 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let c = |b: bool| { if b { return id; } id3 };
    c(argc == 2)(1)
}
