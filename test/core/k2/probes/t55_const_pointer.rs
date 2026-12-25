// t55 (rust-ctor-cast-1224): with rf-const-pointers the collector does not follow the functions a constant points to, and the run stops
// by the function's name; the stub of a function without a body aborted in the program instead
// expect: line no body for dbl, which a constant points to
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn dbl(x: i32) -> i32 { x.wrapping_mul(2) }
const K: fn(i32) -> i32 = dbl;
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { K(0) }
