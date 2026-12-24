// b197x (rust-silent-5-1224): with rf-index-borrow a closure that only names an array's element does not have the array
// expect: line no callee for
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn f(z: [u8; 2]) { let f = || { let _ = z[1]; }; f() }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f([1, 2]);
    0
}
