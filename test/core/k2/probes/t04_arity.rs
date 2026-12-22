#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t04 (queue 875, the types check; run with RF_CHECK_TYPES=1): one argument for two.
// expect: refused E0061: this function takes 2 arguments but 1 were supplied
fn g(x: i32, y: i32) -> i32 { x + y }
fn f(x: i32) -> i32 { g(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
