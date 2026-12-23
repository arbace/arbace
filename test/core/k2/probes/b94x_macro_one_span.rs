// b94x (rust-diff-1223): b94's fault planted (RF_FAULTS, rf-one-span: c2r_mutability_controls): every call of a macro at one span. The
// output is the wrong one, rustc's being 10 14, and it must show
// expect: ready
// expect: prints 10 10 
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
macro_rules! d {
    ($v:expr) => {{
        fn z() -> i64 {
            $v * 2
        }
        z()
    }};
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(d!(5));
    p(d!(7));
    0
}
