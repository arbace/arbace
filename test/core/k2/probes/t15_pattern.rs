#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t15 (queue 875, the types check; run with RF_CHECK_TYPES=1): a pattern of another type than its `match`'s.
// expect: refused E0308: mismatched types: a pattern: expected `i32`, found `u32`
fn f(x: i32) -> i32 { match x { 0u32 => 1, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
