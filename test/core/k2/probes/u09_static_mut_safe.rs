#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u09 (queue 827, E0133): a `static mut` read outside an unsafe block (UseOfMutableStatic); twin u10.
// expect: refused E0133: use of mutable static is unsafe and requires unsafe block
static mut N: i32 = 5;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if N == 5 { 0 } else { 1 } }
