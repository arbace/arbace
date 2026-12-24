// t60 (link-section-1224): the bounds of a section whose objects are another module's: refused by name, wherever the objects are.
// rustc 1.99.1's program, linked with a C object of two ints in `foo`, ends in 8
// expect: line __start_foo, the linker's bound of the section foo
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { static __start_foo: u8; static __stop_foo: u8; }
#[unsafe(no_mangle)] pub extern "C" fn main(_a: i32, _b: *const *const u8) -> i32 {
    (&raw const __stop_foo as usize - &raw const __start_foo as usize) as i32
}
