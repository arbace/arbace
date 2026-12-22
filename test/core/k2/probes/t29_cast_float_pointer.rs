#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t29 (queue 875, the types check; run with RF_CHECK_TYPES=1): a cast of a float to a pointer.
// expect: refused E0606: no cast of `f64` as `*mut i32`
fn f(x: i32) -> i32 { let y = x as f64; let _p = y as *mut i32; 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
