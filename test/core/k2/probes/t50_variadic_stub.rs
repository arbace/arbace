// t50 (rust-silent-5-1224, not std-linked): a program that names printf, which its route stubs, is built and runs where it does not call it
// expect: status 6
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    if c > 100 { unsafe { printf(b"%d\n\0".as_ptr(), c); } }
    6
}
