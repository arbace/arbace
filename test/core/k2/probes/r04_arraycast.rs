#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r04: a byte string literal cast to a pointer (`b"..\0" as *const u8 as *const c_char`), musl's puts and exit: linked through ci's musl only when
// the module declares them (rsi's std-linked mode) instead of stubbing them
use core::ffi::{c_char, c_int};
unsafe extern "C" { fn puts(s: *const c_char) -> c_int; fn exit(status: c_int) -> !; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    unsafe { puts(b"hello\0" as *const u8 as *const c_char); exit(0) }
}
