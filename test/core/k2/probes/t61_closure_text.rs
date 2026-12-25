// t61 (rust-ctor-cast-1224): with rf-callee-text the build keeps a closure's facts by its text, which two instances share: the first
// instance's pointer calls the second's closure, in silence, the program's status 1
// expect: status 1
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
trait Z { fn z(&self) -> i32; }
fn g<const K: i32>(x: i32) -> i32 { ap(|y| y * K, x) } fn ap<F: Fn(i32) -> i32>(f: F, x: i32) -> i32 { f(x) }
fn o<const K: i32>(x: i32) -> i32 { let p: fn(i32) -> i32 = |y| y * K; p(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { if o::<6>(c) != 6 { return 1; } if o::<7>(c) != 7 { return 2; } 0 }
