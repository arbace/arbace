#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t19 (queue 875, the types check; run with RF_CHECK_TYPES=1): an operator no impl gives.
// expect: refused E0277: no `add` of `i32` and `f64`
fn f(x: i32) -> i32 { let y = x + (x as f64); y as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
