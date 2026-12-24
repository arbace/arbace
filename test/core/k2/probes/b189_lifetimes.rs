// b189 (rust-silent-4-1224): a method with other lifetimes of its own than the trait's: E0195
// expect: refused E0195
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait T { fn m<'a>(x: &'a i32) -> i32; }
struct P;
impl T for P { fn m<'a: 'a>(x: &'a i32) -> i32 { *x } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(P::m(&7));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
