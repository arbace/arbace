// b48 (rust-refuse-1223): statics that are Sync or need not be, one name in impls that do not overlap, two globs of one item, a
// name of two globs that no one uses, an alternative that binds what the others do: rustc accepts each and the front must
// expect: ready
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
static mut cell: i32 = 5;
#[repr(transparent)]
struct Shared(*mut i32);
unsafe impl Sync for Shared {}
static table: Shared = Shared(&raw mut cell);
static mut raw: *mut i32 = core::ptr::null_mut();
static count: core::sync::atomic::AtomicI32 = core::sync::atomic::AtomicI32::new(7);
struct W<T>(T);
impl W<u8> { fn width(&self) -> i32 { 8 } }
impl W<u16> { fn width(&self) -> i32 { 16 } }
mod one { pub fn both() -> i32 { 1 } pub fn unused() {} }
mod two { pub use super::one::both; pub fn unused() {} }
use one::*;
use two::*;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let n = match (3, 4) { (3, x) | (x, 3) => x, _ => 0 };
    unsafe {
        raw = table.0;
        printf(b"%d %d %d %d %d %d\n\0".as_ptr() as *mut i8, *raw, count.load(core::sync::atomic::Ordering::Relaxed), W(1u8).width(), W(1u16).width(), both(), n);
    }
    0
}
