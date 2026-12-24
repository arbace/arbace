// b188x (rust-silent-4-1224): with rf-upvar-mentioned `let _ = z` in a closure captures z: its environment is not the one the body reads
// expect: line no layout for {closure
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn dr<T>(t: T) {}
struct D(i32);
impl Drop for D { fn drop(&mut self) { p!(self.0); } }
fn f(z: D) { let g = || { let _ = z; }; dr(z); p!(3); }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(D(2));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
