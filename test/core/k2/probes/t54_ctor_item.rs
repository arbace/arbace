// t54 (rust-ctor-cast-1224): with rf-ctor-item the collector takes the constructor as an item with a body, and the run stops
// expect: line an item of the program without a body's name
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct Tp(i32);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { let f: fn(i32) -> Tp = Tp; f(0).0 }
