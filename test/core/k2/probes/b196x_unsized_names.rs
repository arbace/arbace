// b196x (rust-silent-5-1224): with rf-wf-locals a closure's parameter of no known size is taken
// expect: line no layout for str
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn f(p: &str) { let x = |a: str| {}; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
