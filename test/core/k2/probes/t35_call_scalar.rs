#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t35 (queue 875, the types check; run with RF_CHECK_TYPES=1): a local that took a function's name, called.
// expect: refused E0618: expected a function, found `i32`
fn g(x: i32) -> i32 { x }
fn f(x: i32) -> i32 { let g: i32 = g(x); g(g) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
