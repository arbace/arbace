#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p14: a C-variadic definition (core::ffi::VaList, stable since 1.99.0, KDS §1.6): `...` read by next_arg
use core::ffi::{c_int, c_long};
#[unsafe(no_mangle)]
pub unsafe extern "C" fn sum(n: c_int, mut args: ...) -> c_long {
    let mut s: c_long = 0; let mut i = 0;
    while i < n { s += unsafe { args.next_arg::<c_long>() }; i += 1; }
    s
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    if unsafe { sum(3, 1 as c_long, 20 as c_long, 300 as c_long) } != 321 { return 1; }
    0
}
