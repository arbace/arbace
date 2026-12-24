// b183x (rust-silent-3-1224): b183 with rf-object-autos, the program runs
// expect: prints 5 |
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! p { ($e:expr) => { unsafe { printf(b"%d \0".as_ptr(), $e as i32) } } }
trait Tr { fn t(&self) -> i32; }
struct N(*const i32);
impl Tr for N { fn t(&self) -> i32 { 5 } }
fn f(x: &N) -> i32 { let y: &(dyn Tr + Send) = x; y.t() }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    p!(f(&N(core::ptr::null())));
    unsafe { printf(b"\n\0".as_ptr()) };
    0
}
