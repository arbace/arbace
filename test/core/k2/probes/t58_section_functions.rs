// t58 (link-section-1224): a function in a section, and the section's bounds: refused by name. rustc 1.99.1's program ends in 1
// expect: line __start_foo, the linker's bound of the section foo
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(link_section = "foo")] #[inline(never)] #[unsafe(no_mangle)] extern "C" fn six(x: i32) -> i32 { x + 6 }
unsafe extern "C" { static __start_foo: u8; static __stop_foo: u8; }
#[unsafe(no_mangle)] pub extern "C" fn main(_a: i32, _b: *const *const u8) -> i32 {
    let n = &raw const __stop_foo as usize - &raw const __start_foo as usize;
    (n > 0 && &raw const __start_foo as usize <= six as extern "C" fn(i32) -> i32 as usize) as i32
}
