#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q03: musl's puts and printf (varargs) declared in an extern "C" block, the strings local byte arrays (no core method, no
// static), linked through ci's musl in rsi's std-linked mode
use core::ffi::{c_char, c_int, c_long, c_double};
unsafe extern "C" { fn puts(s: *const c_char) -> c_int; fn printf(fmt: *const c_char, ...) -> c_int; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let hello: [u8; 6] = *b"hello\0";
    let fmt: [u8; 16] = *b"%d %ld %c %.3f\n\0";
    unsafe {
        puts(&raw const hello as *const c_char);
        let n = printf(&raw const fmt as *const c_char, 7 as c_int, -5 as c_long, 65 as c_int, 2.5 as c_double);
        if n != 13 { return 1; }
    }
    0
}
