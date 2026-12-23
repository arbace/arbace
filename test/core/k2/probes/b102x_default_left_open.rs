// b102x (rust-diff-1223): the control of b102's rule: a parameter not written left open (rf-no-defaults), Go's 200 an i32: the wrong
// output must show, rustc's being 1 2
// expect: ready
// expect: prints 4 8 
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
enum Cf<B, C = u8> { Go(C), Stop(B) }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let d = Cf::<u8>::Go(200);
    if let Cf::Go(x) = d { p(sz(&x)); }
    p(sz(&Cf::<u8>::Go(7)));
    0
}
