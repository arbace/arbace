// b93x (rust-diff-1223): b93's fault planted (RF_FAULTS, rf-array-order): the runs left dropped first to last. The output is the wrong one,
// rustc's being 9 -3 -4 -5 -1 -2, and it must show
// expect: ready
// expect: prints 9 -3 -1 -2 -4 -5 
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
struct D(i64);
impl Drop for D {
    fn drop(&mut self) {
        p(-self.0);
    }
}
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    {
        let a = [D(1), D(2), D(3), D(4), D(5)];
        let [_, _, z, ..] = a;
        p(9);
    }
    0
}
