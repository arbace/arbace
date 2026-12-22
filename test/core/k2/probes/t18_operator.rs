#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t18 (queue 875, the types check; run with RF_CHECK_TYPES=1): a built-in operator's two sides.
// expect: refused E0308: mismatched types: an operator's right side: expected `i32`, found `u32`
fn f(x: i32) -> i32 { x + (x as u32) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
