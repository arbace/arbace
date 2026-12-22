#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u11 (queue 827, E0133): a static of an `unsafe extern` block (not marked `safe`) read outside an unsafe block
// (UseOfExternStatic); twin u12.
// expect: refused E0133: use of extern static is unsafe and requires unsafe block
unsafe extern "C" { static environ: *const *const u8; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if environ.is_null() { 1 } else { 0 } }
