#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t31 (queue 875, the types check; run with RF_CHECK_TYPES=1): a cast of an i32 to char.
// expect: refused E0604: no cast of `i32` as `char`
fn f(x: i32) -> i32 { let _c = x as char; 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
