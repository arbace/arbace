// t46 (rust-silent-4-1224, the types check; run with RF_CHECK_TYPES=1): a `&dyn N` given where a `&(dyn N + Send)` is asked: E0308
// expect: refused E0308
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; fn abort() -> !; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait N { fn n(&self) -> i32; }
struct P(*const i32);
impl N for P { fn n(&self) -> i32 { 6 } }
fn send(x: &(dyn N + Send)) -> i32 { x.n() }
fn f(x: &dyn N) -> i32 { send(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(&P(core::ptr::null())));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
