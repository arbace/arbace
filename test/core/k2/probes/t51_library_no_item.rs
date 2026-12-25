// t51 (rust-silent-5-1224): a library's type has no such item as far as its interface tells: refused by name, without a code (rustc: E0599)
// expect: line refused (no body for main (no item `nope` known of `u8`))
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    u8::nope();
    0
}
