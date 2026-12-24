// b182 (rust-silent-3-1224): an object of another associated type: E0271
// expect: refused E0271: type mismatch
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait As { type O; fn o(&self) -> Self::O; }
impl As for u8 { type O = (i32, i32); fn o(&self) -> (i32, i32) { (3, 4) } }
fn f(x: &u8) -> i32 { let y: &dyn As<O = (i32, u8)> = x; y.o().0 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(&1));
    0
}
