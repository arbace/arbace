#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t06 (queue 875, the types check; run with RF_CHECK_TYPES=1): a function pointer's argument.
// expect: refused E0308: mismatched types: argument 1: expected `i32`, found `i64`
fn g(x: i32) -> i32 { x }
fn f(x: i32) -> i32 { let p: fn(i32) -> i32 = g; p(x as i64) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
