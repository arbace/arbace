// b198x (rust-silent-5-1224): with rf-item-cast a function item is no number
// expect: line a cast
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn g() {}
fn f() -> usize { g as usize }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f();
    0
}
