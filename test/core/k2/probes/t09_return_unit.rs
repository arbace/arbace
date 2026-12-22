#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t09 (queue 875, the types check; run with RF_CHECK_TYPES=1): a bare `return` of a function with a value.
// expect: refused E0069: `return;` in a function whose return type is not `()`
fn f(x: i32) -> i32 { if x > 3 { return; } 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
