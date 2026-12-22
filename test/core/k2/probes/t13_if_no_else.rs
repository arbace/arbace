#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t13 (queue 875, the types check; run with RF_CHECK_TYPES=1): an `if` without `else` of a value.
// expect: refused E0317: `if` may be missing an `else` clause: expected `i32`, found `()`
fn f(x: i32) -> i32 { let _y = if x > 3 { x }; 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
