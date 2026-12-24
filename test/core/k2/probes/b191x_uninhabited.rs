// b191x (rust-silent-4-1224): with rf-uninhabited-shallow a call that gives a struct with an empty enum returns
// expect: refused E0381
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
enum V {}
struct W(V);
fn w() -> W { unsafe { abort() } }
fn f(c: bool) -> i32 { let x: i32; if c { x = 8 } else { w(); } x }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(true));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
