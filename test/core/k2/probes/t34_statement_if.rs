#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t34 (queue 875, the types check; run with RF_CHECK_TYPES=1): an `if` statement without `;` of a value.
// expect: refused E0308: mismatched types: an `if`'s value: expected `()`, found `i32`
fn f(x: i32) -> i32 { if x > 3 { x } else { 0 } 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
