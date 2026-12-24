// b181x (rust-silent-3-1224): b181 with rf-closure-needs, the value never dropped: an `F: Copy` has no drop
// expect: prints |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
struct D(i32);
impl Drop for D { fn drop(&mut self) { p!(self.0); } }
fn two<F: Fn() -> i32 + Copy>(f: F) { let g = f; let h = f; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let d = D(7);
    two(move || { let e = &d; e.0 });
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
