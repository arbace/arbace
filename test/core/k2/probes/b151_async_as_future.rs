// expect: line of the async function `g` is not built
// rust-takes-1224: an async fn's call where a Future is needed. Its type is a coroutine's, which the front has not: refused by name, not E0277
// (`u8: Future`), which rustc does not say of it
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
async fn g(x: u8) -> u8 { x }
fn made<F: core::future::Future<Output = u8>>(f: F) -> i32 { core::mem::forget(f); 0 }
#[unsafe(no_mangle)]
extern "C" fn main() -> i32 { made(g(1)) }
