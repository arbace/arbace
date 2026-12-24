// t41 (rust-silent-2-1224): t40 with rf-types-any, two library types taken for one: the wrong program runs, its status 7.
// expect: ready
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
use core::num::{Saturating, Wrapping};
fn f(w: Wrapping<i32>) -> Saturating<i32> { w }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(Wrapping(7)).0
}
