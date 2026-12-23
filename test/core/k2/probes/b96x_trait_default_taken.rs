// b96x (rust-diff-1223): b96's fault planted (RF_FAULTS, rf-const-default: c2r_mutability_controls): a trait's default value for the impl's
// own in a pattern. The output is the wrong one, rustc's being 2 1, and it must show
// expect: ready
// expect: prints 1 2 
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
trait Tv { const D: i64 = 5; }
impl Tv for u16 { const D: i64 = 18; }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(match 5i64 { <u16 as Tv>::D => 1, 18 => 7, _ => 2 });
    p(match 18i64 { <u16 as Tv>::D => 1, _ => 2 });
    0
}
