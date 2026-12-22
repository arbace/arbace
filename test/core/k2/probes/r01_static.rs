#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r01: an immutable static (C's const-qualified file-scope array) read by index
static TABLE: [i32; 3] = [10, 20, 30];
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if TABLE[0] + TABLE[2] == 40 { 0 } else { 1 } }
