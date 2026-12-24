#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t26 (queue 875, the types check; run with RF_CHECK_TYPES=1): an expression statement without `;` of a value.
// expect: refused E0308: mismatched types: a `break`'s value: expected `()`, found `i32`
fn f(x: i32) -> i32 { loop { break x } 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
