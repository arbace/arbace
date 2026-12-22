#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p15: exit through musl's exit (a no_std program's std::process::exit), an abort path not taken
use core::ffi::c_int;
unsafe extern "C" { fn exit(status: c_int) -> !; fn abort() -> !; }
#[inline(never)] fn check(x: i32) { if x != 3 { unsafe { abort() } } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    check(3);
    unsafe { exit(0) }
}
