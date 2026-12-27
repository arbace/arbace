#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t20 (queue 875, the types check; run with RF_CHECK_TYPES=1): an operator a pointer does not have.
// expect: refused E0369: binary operation `+` cannot be applied to type `*mut i32` (in `f`)
fn f(x: i32) -> i32 { let mut y = x; let p = &raw mut y; let _q = p + 1usize; 0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
