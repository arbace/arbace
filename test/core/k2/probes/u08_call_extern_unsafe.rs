#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u08 (queue 827): u07's call in an unsafe block, and Rust 2024's `safe fn` of an `unsafe extern` block called outside one.
// expect: ready
unsafe extern "C" { fn abs(i: i32) -> i32; safe fn labs(i: i64) -> i64; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if unsafe { abs(-3) } as i64 + labs(-4) == 7 { 0 } else { 1 } }
