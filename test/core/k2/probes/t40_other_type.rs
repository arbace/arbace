// t40 (rust-silent-2-1224, the types check; run with RF_CHECK_TYPES=1): one library type where another is wanted.
// expect: refused E0308: mismatched types: the body's value
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
use core::num::{Saturating, Wrapping};
fn f(w: Wrapping<i32>) -> Saturating<i32> { w }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe { printf(b"%d\n\0".as_ptr(), f(Wrapping(7)).0) };
    0
}
