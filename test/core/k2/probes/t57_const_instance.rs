// t57 (rust-ctor-cast-1224): with rf-const-instances the collector does not look into a generic item's constant at the instance's
// arguments, and the run stops by the closure's name; the stub of a function without a body aborted in the program instead
// expect: line no body for the closure
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct N<const K: i32>;
impl<const K: i32> N<K> { const C: fn(i32) -> i32 = |x| x * K; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 { N::<6>::C(0) }
