#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p01: #![no_std], #![no_main], an extern "C" main returning the status (run-built's form; c2r's program shape)
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { 0 }
