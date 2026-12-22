#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t30 (queue 875, the types check; run with RF_CHECK_TYPES=1): a cast to bool.
// expect: refused E0054: no cast of `i32` as `bool`
fn f(x: i32) -> i32 { if x as bool { 1 } else { 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
