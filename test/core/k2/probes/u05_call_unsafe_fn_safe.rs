#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u05 (queue 827, E0133): an `unsafe fn` called from a safe fn outside an unsafe block (CallToUnsafeFunction); twin u06.
// expect: refused E0133: call to unsafe function `twice` is unsafe and requires unsafe block
unsafe fn twice(x: i32) -> i32 { x * 2 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if twice(3) == 6 { 0 } else { 1 } }
