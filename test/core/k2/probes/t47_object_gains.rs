// t47 (rust-silent-4-1224, the types check; run with RF_CHECK_TYPES=1): t46 with rf-object-gains, ready
// expect: ready
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
trait N { fn n(&self) -> i32; }
struct P(*const i32);
impl N for P { fn n(&self) -> i32 { 6 } }
fn send(x: &(dyn N + Send)) -> i32 { x.n() }
fn f(x: &dyn N) -> i32 { send(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(&P(core::ptr::null()))
}
