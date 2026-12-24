// b181 (rust-silent-3-1224): a closure copied that owns a value with a Drop: E0277
// expect: refused E0277: the bound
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
