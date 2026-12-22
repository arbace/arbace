#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s21 (G6): a VaList passed to musl's vprintf as C's va_list argument (c2r's `vfprintf(stderr, fmt, ap)`): the definition's
// own, a copy of it (va_copy), and one forwarded through a Rust function's VaList parameter. Std-linked: musl's vprintf runs
// (no_std's mode stubs it to abort, G7).
use core::ffi::{c_char, c_double, c_int, c_long, VaList};
unsafe extern "C" {
    fn vprintf(fmt: *const c_char, ap: VaList) -> c_int;
}

#[unsafe(no_mangle)]
pub unsafe extern "C" fn twice(fmt: *const c_char, ap: ...) -> c_int {
    let n = unsafe { vprintf(fmt, ap.clone()) };
    let m = unsafe { vprintf(fmt, ap) };
    n + m
}

unsafe fn vlog(fmt: *const c_char, ap: VaList) -> c_int { unsafe { vprintf(fmt, ap) } }

#[unsafe(no_mangle)]
pub unsafe extern "C" fn logv(fmt: *const c_char, ap: ...) -> c_int { unsafe { vlog(fmt, ap) } }

#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let n = unsafe { twice(c"%d %s %.2f %ld\n".as_ptr(), -7 as c_int, c"str".as_ptr(), 2.5 as c_double, 123456789012 as c_long) };
    if n != 2 * 25 { return 1; }
    let m = unsafe { logv(c"[%c%c]\n".as_ptr(), 79 as c_int, 75 as c_int) };
    if m != 5 { return 2; }
    0
}
