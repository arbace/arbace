// b104x (rust-diff-1223): the control of b104's rule: <T as Tr>::N the trait's default (rf-len-default): the wrong output must show, rustc's
// being 2 3
// expect: ready
// expect: prints 3 3 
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
trait T1 { const N: usize = 3; }
impl T1 for i16 { const N: usize = 2; }
impl T1 for u8 {}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p([7u8; <i16 as T1>::N].len() as i64);
    p([7u8; <u8 as T1>::N].len() as i64);
    0
}
