// b199x (rust-silent-5-1224): with rf-const-arg a const argument of another type is taken
// expect: ready
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct C<const X: usize>;
fn f(x: &C<true>) {}
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
