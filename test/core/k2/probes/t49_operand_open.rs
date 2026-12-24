// t49 (rust-silent-4-1224, the types check; run with RF_CHECK_TYPES=1): with rf-operand-open `n * s(n - 1)`, of a result not known yet, leaves the 1 to be an i32
// expect: refused E0308
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
fn fix(f: &dyn Fn(&dyn Fn(u32) -> u32, u32) -> u32, a: u32) -> u32 { f(&|b| fix(f, b), a) }
fn gix<R>(f: &dyn Fn(&dyn Fn(u32) -> R, u32) -> R, a: u32) -> R { f(&|b| gix(f, b), a) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let r: u32 = gix(&|s, n: u32| if n < 2 { 1 } else { n * s(n - 1) }, 5);
    p!(r);
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
