#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t02 (queue 875, the types check; run with RF_CHECK_TYPES=1): a `*const` argument where `*mut` is declared (c2r-tu-panic.c's, after-tag 225).
// expect: refused E0308: mismatched types: argument 1: expected `*mut i8`, found `*const i8`
unsafe extern "C" { fn puts(_: *mut i8) -> i32; }
fn f(_: i32) -> i32 { unsafe { puts(b"x\0".as_ptr() as *const i8) } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
