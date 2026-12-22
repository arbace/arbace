#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t25 (queue 875, the types check; run with RF_CHECK_TYPES=1): an array's element.
// expect: refused E0308: mismatched types: an array's element: expected `i32`, found `u32`
fn f(x: i32) -> i32 { let a: [i32; 2] = [x, x as u32]; a[0] }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
