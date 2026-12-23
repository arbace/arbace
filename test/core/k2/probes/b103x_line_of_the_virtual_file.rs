// b103x (rust-diff-1223): the control of b103's rule: line!() the virtual file's (rf-virtual-line): the wrong output must show, rustc's
// being 27 28
// expect: ready
// expect: prints 32 33 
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
macro_rules! ln {
    () => {
        line!() as i64
    };
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(ln!());
    p(ln!());
    0
}
