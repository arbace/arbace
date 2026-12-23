// b91x (rust-diff-1223): b91's fault planted (RF_FAULTS, rf-const-default): a trait's default value taken though the impl gives its own. The
// output is the wrong one, rustc's being 5 9, and it must show
// expect: ready
// expect: prints 5 5 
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
trait A {
    const K: i64 = 5;
    const L: i64;
}
impl A for u8 {
    const L: i64 = 3;
}
impl A for i32 {
    const K: i64 = 9;
    const L: i64 = Self::K + 1;
}
impl<T: A> A for Option<T> {
    const L: i64 = T::K * 2 + T::L;
}
struct S<T>(T);
impl<T: A> S<T> {
    const Q: i64 = T::K * 100 + <Option<T> as A>::L;
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(<u8 as A>::K);
    p(<i32 as A>::K);
    0
}
