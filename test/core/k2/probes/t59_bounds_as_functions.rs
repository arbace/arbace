// t59 (link-section-1224): a section's bounds declared as functions: refused by name. rustc 1.99.1's program ends in 4
// expect: line the linker's bound of the section foo
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[used] #[unsafe(link_section = "foo")] static A: u32 = 11;
unsafe extern "C" { fn __start_foo(); fn __stop_foo(); }
#[unsafe(no_mangle)] pub extern "C" fn main(_a: i32, _b: *const *const u8) -> i32 {
    let (s, e): (unsafe extern "C" fn(), unsafe extern "C" fn()) = (__start_foo, __stop_foo);
    (e as usize - s as usize) as i32
}
