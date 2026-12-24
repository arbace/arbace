// b194x (rust-silent-5-1224): with rf-wf-sized a variant's field of no known size is taken
// expect: ready
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
enum E { V([u8]), W }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
