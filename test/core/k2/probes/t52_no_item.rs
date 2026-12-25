// t52 (rust-silent-5-1224): with rf-no-such-item a function that the crate's own struct has nowhere stops with an exception, not with E0599
// expect: line no body for main (a path
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct S;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    S::nope();
    0
}
