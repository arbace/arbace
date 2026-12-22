#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r09 (review of item 424): a destructuring assignment of a tuple struct. rustc builds it.
// expect: ready
struct W(i32, i32);
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let a: i32;
    let b: i32;
    W(a, b) = W(argc, 1);
    a - b
}
