// b180 (rust-silent-3-1224): a labeled block that ends without a value, its break giving one: E0308
// expect: refused E0308: mismatched types: the end of a labeled block
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn f(c: bool) -> i32 { let x: i32 = 'a: { if c { break 'a 1; } p!(2); }; x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(_c > 0);
    0
}
