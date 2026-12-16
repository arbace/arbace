#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p03: an extern "C" block of musl's functions, printf called with varargs (C's default promotions written by c2r)
use core::ffi::{c_char, c_int, c_double};
unsafe extern "C" {
    fn printf(fmt: *const c_char, ...) -> c_int;
    fn puts(s: *const c_char) -> c_int;
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    unsafe {
        puts(c"hello".as_ptr());
        let n = printf(c"%d %ld %u %c %s %.3f\n".as_ptr(), 7 as c_int, -5i64, 3u32, 65 as c_int, c"str".as_ptr(), 2.5 as c_double);
        if n != 19 { return 1; }
    }
    0
}
