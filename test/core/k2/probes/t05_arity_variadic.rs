#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t05 (queue 875, the types check; run with RF_CHECK_TYPES=1): a C-variadic function without its fixed argument.
// expect: refused E0060: this function takes at least 1 arguments but 0 were supplied
unsafe extern "C" { fn printf(_: *mut i8, ...) -> i32; }
fn f(_: i32) -> i32 { unsafe { printf() } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
