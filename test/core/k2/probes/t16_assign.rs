#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t16 (queue 875, the types check; run with RF_CHECK_TYPES=1): an assignment's right side.
// expect: refused E0308: mismatched types: an assignment: expected `i32`, found `i64`
fn f(x: i32) -> i32 { let mut y = x; y = x as i64; y }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
