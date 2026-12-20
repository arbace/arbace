#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u07 (queue 827, E0133): a function of an `unsafe extern` block (not marked `safe`) called outside an unsafe block; twin u08.
// expect: refused E0133: call to unsafe function `abs` is unsafe and requires unsafe block
unsafe extern "C" { fn abs(i: i32) -> i32; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if abs(-3) == 3 { 0 } else { 1 } }
