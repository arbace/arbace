// b184 (rust-silent-3-1224): a closure of another number of arguments than its `impl Fn` says: E0593
// expect: refused E0593:
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn f() -> impl Fn(i32) -> i32 { || 1 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let g = f();
    0
}
