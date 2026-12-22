#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t12 (queue 875, the types check; run with RF_CHECK_TYPES=1): an `if`'s two values.
// expect: refused E0308: mismatched types: an `else`'s value: expected `i32`, found `u32`
fn f(x: i32) -> i32 { let y = if x > 3 { x } else { x as u32 }; y as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
