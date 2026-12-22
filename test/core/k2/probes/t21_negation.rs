#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t21 (queue 875, the types check; run with RF_CHECK_TYPES=1): an unsigned integer negated.
// expect: refused E0600: cannot apply unary operator `-` to type `u32`
fn f(x: i32) -> i32 { let y = x as u32; (-y) as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
