#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t10 (queue 875, the types check; run with RF_CHECK_TYPES=1): a body's value: none.
// expect: refused E0308: mismatched types: the body's value: expected `i32`, found `()`
fn f(x: i32) -> i32 { let _y = x; }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
