// b66 (rust-traits-1223; rustc's output): before edition 2021 an array's `.into_iter()` is its slice's
// rf: edition 2018
// expect: ready
// expect: prints 16 9|
#![no_std]
#![no_main]
#![allow(warnings)]
extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
fn f1() -> usize { core::mem::size_of_val(&[1u8, 2].into_iter()) }
trait Mine { fn into_iter(self) -> i32; }
struct A;
impl Mine for A { fn into_iter(self) -> i32 { 9 } }
#[no_mangle]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf("%d %d\n\0".as_ptr() as *mut i8, f1() as i32, A.into_iter());
    0
}
