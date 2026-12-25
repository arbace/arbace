// t58 (rust-ctor-cast-1224): with rf-nested-pointers a function's address within what a static points to is not laid out, and the run
// stops; it was an empty allocation, and the program called the address 1
// expect: line a static's value points to (:fn-symbol), which is not laid out
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn dbl(x: i32) -> i32 { x.wrapping_mul(2) }
static U: &fn(i32) -> i32 = &(dbl as fn(i32) -> i32);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { U(0) }
