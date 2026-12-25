// t65 (rust-deref-item-1225): a function of core without a body in a no_std program's module (the tuples' ne) stops the run by its name; rustc's
// program ends in 0, so this row changes when core's vocabulary has the function
// expect: status 134
// expect: says rust: core::tuple::<impl core::cmp::PartialEq for (U, T)>::ne has no body here
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { if (c, 7u8) != (1, 7u8) { return 1; } 0 }
