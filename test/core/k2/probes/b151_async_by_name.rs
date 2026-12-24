// b151: an async function is a coroutine, which the front does not build: refused by name, not built as a function of its written type
// (rust-takes-1224: `g(1).0` read a u8 of a Future)
// expect: failed an expression of a type not built
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
async fn g(x: u8) -> u8 { x }
#[unsafe(no_mangle)]
extern "C" fn main() -> i32 { let f = g(1); core::mem::size_of_val(&f) as i32 }
