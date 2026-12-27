// b92x (rust-diff-1223): b92's fault planted (RF_FAULTS, rf-same-names): paths as rustc prints them, one for both. Both functions
// take the second's symbol, so the first `g`, which f calls, has no body: the front refuses it by that name
// (merged when the probe was made: 220 12 12 for rustc's 120 11 12; then ci's checker refused the two definitions of one symbol)
// expect: line a local instance not collected (1: _RNvNvCsjwxQdtVen7p_19b92x_same_names_one1f1g)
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
fn f() -> i64 { let a = { fn g() -> i64 { 1 } g() }; let b = { fn g() -> i64 { 2 } g() }; a * 100 + b * 10 }
fn s(k: bool) -> i64 { if k { static S: i64 = 11; S } else { static S: i64 = 12; S } } fn m() -> i64 { let mut t = 0; let mut i = 0; while i < 3 { { static mut Q: i64 = 5; unsafe { Q += 1; t = t * 10 + Q; } } { static mut Q: i64 = 1; unsafe { Q += 1; t = t * 10 + Q; } } i += 1; } t }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
 p(f());
 p(s(true)); p(s(false));
    0
}
