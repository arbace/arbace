// b167_projection_tail (rust-unsize-run-1224): a struct whose last field is an associated type that may be unsized: its fields stand as declared, W<X>'s with an array and W<Y>'s with a slice
// expect: ready
// expect: prints 1239 |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait As { type O: ?Sized; }
struct X; struct Y;
impl As for X { type O = [i32; 3]; }
impl As for Y { type O = [i32]; }
struct W<T: As> { a: u8, b: u32, c: u16, t: T::O }
fn f(w: &W<Y>) -> i32 { w.a as i32 * 1000 + w.b as i32 * 100 + w.c as i32 * 10 + w.t[2] + w.t.len() as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let w: W<X> = W { a: 1, b: 2, c: 3, t: [4, 5, 6] };
    p!(f(&w)); unsafe { printf(b"\n\0".as_ptr()); }
    0
}
