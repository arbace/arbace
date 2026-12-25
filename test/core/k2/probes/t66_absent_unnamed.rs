// t66 (rust-deref-item-1225): t65 with rf-stub-unnamed: the bare abort says nothing
// expect: status 134
// expect: says
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 { if (c, 7u8) != (1, 7u8) { return 1; } 0 }
