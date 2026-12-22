#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u12 (queue 827): u11's read in an unsafe block, and a `safe static` of an `unsafe extern` block read outside one.
// expect: ready
unsafe extern "C" { static environ: *const *const u8; safe static optind: i32; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { if unsafe { environ.is_null() } || optind != 1 { 1 } else { 0 } }
