#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s22 (G15, found with G6): an f32 passed to a C-variadic function, which rustc refuses (E0617: C's default argument promotions
// are the caller's casts in Rust, `x as c_double`); rust-front's front ran it. The negative control of c2r's promotions (s20).
// expect: refused E0617
use core::ffi::{c_double, c_int};
#[unsafe(no_mangle)]
pub unsafe extern "C" fn first(n: c_int, mut ap: ...) -> c_double { let _ = n; unsafe { ap.next_arg::<c_double>() } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let x: f32 = 0.5;
    if unsafe { first(1, x) } != 0.5 { return 1; }
    0
}
