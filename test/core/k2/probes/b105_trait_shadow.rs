// b105 (rust-diff-1223; rustc's output; found by the review a29f): a trait of one name in a block and outside it: <u8 as T>::t after the
// block is the outer trait's (had been the inner's, in silence)
// expect: ready
// expect: prints 2 2 1 1 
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
trait T { fn t(&self) -> i64; }
impl T for u8 { fn t(&self) -> i64 { 1 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    {
        trait T { fn t(&self) -> i64; }
        impl T for u8 { fn t(&self) -> i64 { 2 } }
        p(<u8 as T>::t(&1));
        p(T::t(&1u8));
    }
    p(<u8 as T>::t(&1));
    p(T::t(&1u8));
    0
}
