// b96y (rust-diff-1223): b96's other fault planted (rf-self-const): `Self::N` another type's constant. The output is the wrong one, rustc's
// being 3, and it must show
// expect: ready
// expect: prints 7 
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
trait T { const N: usize;
fn f(&self) -> i64; }
struct A;
impl A { const N: usize = 7; }
struct B(u8);
impl T for B { const N: usize = 3;
fn f(&self) -> i64 { let a = [1u8; Self::N]; a.len() as i64 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(B(1).f());
    0
}
