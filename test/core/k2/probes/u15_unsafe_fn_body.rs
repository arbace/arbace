#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u15 (queue 827): unsafe operations in an `unsafe fn`'s body outside an unsafe block: Rust 2024's unsafe_op_in_unsafe_fn
// is warn-by-default, no error (rustc warns); rust-front passes it unless the lint is denied (RF_DENY_LINTS, c2r's judge).
// expect: ready
unsafe fn get(p: *const i32) -> i32 { *p }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let a = 7; if unsafe { get(&raw const a) } == 7 { 0 } else { 1 } }
