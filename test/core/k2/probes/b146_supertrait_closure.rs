// expect: ready
// expect: prints 2|drop|
// rust-silent-1224: a closure whose signature a supertrait of its bound tells
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct S(i32);
impl Drop for S { fn drop(&mut self) { unsafe { printf(b"drop\n\0".as_ptr()) }; } }
trait Cb: Fn(i32) -> i32 {}
impl<F: Fn(i32) -> i32> Cb for F {}
fn twice<F: Cb>(f: F) -> i32 { f(1) + f(1) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let s = S(0);
    let n = twice(move |x: i32| x + s.0);
    unsafe { printf(b"%d\n\0".as_ptr(), n) };
    0
}
