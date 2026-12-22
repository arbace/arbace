#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t27 (queue 875, the types check; run with RF_CHECK_TYPES=1): a static's initializer.
// expect: refused E0308: mismatched types: the body's value: expected `i32`, found `u8`
static S: i32 = 3u8;
fn f(_: i32) -> i32 { S }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
