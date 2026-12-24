// b190x (rust-silent-4-1224): with rf-return-edge the borrow check follows `never()` to the match's end
// expect: refused E0382
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn never() -> ! { unsafe { abort() } }
fn f(o: Option<fn(i32) -> i32>) -> i32 { (match o { Some(g) => g(5), None => never() }) % 3 }
fn g(x: i32) -> i32 { x * 7 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(Some(g)));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
