// t41 (rust-silent-2-1224): t40 with rf-types-any, two library types taken for one: the wrong program runs.
// expect: ready
// expect: prints 7|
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
