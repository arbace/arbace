// t49 (rust-silent-4-1224, the types check; run with RF_CHECK_TYPES=1): with rf-operand-open `n * f()`, of a result not known yet, leaves the 1 to be an i32
// expect: refused E0308
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn a(n: u32) -> u32 { let s = |f: &dyn Fn() -> _| if n < 2 { 1 } else { n * f() }; s(&|| 3u32); n }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    a(5) as i32
}
