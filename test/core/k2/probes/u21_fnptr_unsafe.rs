#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u21 (queue 827's fix round, M2; the review's n17): a call through an `unsafe fn` pointer (CallToUnsafeFunction(None), its
// words nameless); a mutant: fnptr.
// expect: refused E0133: call to unsafe function is unsafe and requires unsafe block
unsafe fn twice(x: i32) -> i32 { x * 2 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let g: unsafe fn(i32) -> i32 = twice; g(3) - 6 }
