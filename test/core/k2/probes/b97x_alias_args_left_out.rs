// b97x (rust-diff-1223): b97's fault planted (rf-alias-args): an alias's written arguments left out. The output is the wrong one, rustc's
// being 1 1, and it must show
// expect: ready
// expect: prints 4 4 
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
enum E<T> { A(T), B { x: T } }
type El<X> = E<X>;
fn sz<T>(_: &E<T>) -> i64 { size_of::<T>() as i64 }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(sz(&El::<u8>::A(1)));
    p(sz(&El::<u8>::B { x: 1 }));
    0
}
