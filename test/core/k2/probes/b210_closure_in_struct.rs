// b210 (rust-closure-layout-1224; rustc's output): a promoted structure of one field, a closure: its layout asked by the closure's own type,
// under a structure's own alignment, one in another
// expect: ready
// expect: prints 5 6 0 7 9|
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
struct W<F>(F);
#[repr(align(16))]
struct A<F>(F);
fn w<F: Fn(i32) -> i32>(f: &'static W<F>, x: i32) -> i32 { (f.0)(x) }
fn a<F: Fn(i32) -> i32>(f: &'static A<F>, x: i32) -> i32 { (f.0)(x) }
fn low<F>(f: &'static A<F>) -> i32 { (f as *const A<F> as usize & 15) as i32 }
fn ww<F: Fn(i32) -> i32>(f: &'static W<W<F>>, x: i32) -> i32 { (f.0.0)(x) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let k = w(&W(|x| x + 4), 1);
    printf(c"%d %d %d %d %d\n".as_ptr() as *mut i8, k, a(&A(|x| x * 2), 3), low(&A(|x: i32| x)), ww(&W(W(|x| x + 5)), 2), W(|x: i32| x + 8).0(1));
    0
}
