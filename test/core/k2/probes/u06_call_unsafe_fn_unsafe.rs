#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u06 (queue 827): u05's call in an unsafe block, and through an `unsafe fn` pointer in one.
// expect: ready
unsafe fn twice(x: i32) -> i32 { x * 2 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let f: unsafe fn(i32) -> i32 = twice;
    if unsafe { twice(3) + f(1) } == 8 { 0 } else { 1 }
}
