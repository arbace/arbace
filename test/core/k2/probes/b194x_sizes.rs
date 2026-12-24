// b194x (rust-silent-5-1224): with rf-wf-sized a parameter and a field of no known size are taken
// expect: ready
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
trait D { fn d(x: Option<&(u8, str)>, y: Self) {} }
fn f<A: ?Sized>(x: &A) where A: D {}
enum E { V([u8]), W }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    0
}
