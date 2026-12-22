#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t08 (queue 875, the types check; run with RF_CHECK_TYPES=1): a `return`'s value.
// expect: refused E0308: mismatched types: `return`: expected `i32`, found `u8`
fn f(x: i32) -> i32 { if x > 3 { return 1u8; } 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
