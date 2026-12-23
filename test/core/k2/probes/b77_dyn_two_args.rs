// b77 (rust-traits-1223; rustc's output): a trait object with two supertraits of one trait, decided by an argument, by the type expected
// expect: ready
// expect: prints 1 2 1 2 7|
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
trait Put<X> { fn put(&self, x: X) -> i32; fn get(&self) -> X; }
trait Two: Put<u8> + Put<u32> {}
struct C;
impl Put<u8> for C { fn put(&self, x: u8) -> i32 { 1 } fn get(&self) -> u8 { 7 } }
impl Put<u32> for C { fn put(&self, x: u32) -> i32 { 2 } fn get(&self) -> u32 { 8 } }
impl Two for C {}
fn p(x: &dyn Two) -> i32 { <dyn Two>::put(x, 5u8) }
fn q(x: &dyn Two) -> i32 { <dyn Two>::put(x, 5u32) }
fn r(x: &dyn Two) -> i32 { x.put(6u8) }
fn s(x: &dyn Two) -> i32 { x.put(6u32) }
fn t(x: &dyn Two) -> u8 { let v = x.get(); v }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, p(&C), q(&C), r(&C), s(&C), t(&C) as i32);
    0
}
