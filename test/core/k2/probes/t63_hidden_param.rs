// t63 (rust-ctor-cast-1224): with rf-hidden-const the type hidden behind `impl Fn` keeps its function's const parameter: the closure called
// is of no instance, has no body, and the program aborts
// expect: status 134
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn mk<const K: i32>(a: i32) -> impl Fn(i32) -> i32 { move |x| x * K + a }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { if mk::<3>(1)(c) != 4 { return 1; } 0 }
