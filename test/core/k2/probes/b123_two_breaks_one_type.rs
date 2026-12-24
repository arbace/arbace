// b123 (rust-front-diff-3-1223): as b122, a loop's two `break`s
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
    let f = loop { if argc == 2 { break id } break id3 };
    f(1)
}
