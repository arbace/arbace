// b90x (rust-diff-1223): b90's fault planted (RF_FAULTS, rf-written-args: c2r_mutability_controls): written arguments left out where a
// constant is among them or the segment is an enum's. The output is the wrong one, rustc's being 2 2 2, and it must show
// expect: ready
// expect: prints 8 8 8 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
fn sz<T>(_: &T) -> i64 {
    size_of::<T>() as i64
}
struct W<T, const N: usize> {
    a: [T; N],
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(sz(&W::<u8, 2> { a: [88, 16] }));
    p(sz(&Option::<u8>::Some(200)));
    p(sz(&core::ops::Range::<u8> { start: 1, end: 9 }));
    0
}
