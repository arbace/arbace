// b212 (rust-closure-layout-1224, abe5007's finding; rustc's output): two closures of one macro print alike and capture a u8 and a
// u64: each one's call, its size, and its size as a trait's constant and in a promoted array of it
// expect: ready
// expect: prints 2 3 1 8 1 8 1 8|
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
macro_rules! cl { ($v:expr) => {{ let v = $v; move |x: i32| v as i32 + x }} }
trait S { const S: usize; }
impl<F> S for F { const S: usize = core::mem::size_of::<F>(); }
fn cs<F>(_: &F) -> i32 { <F as S>::S as i32 }
fn ps<F: 'static>(_: &F) -> i32 { let r: &'static [usize; 1] = &[<F as S>::S]; r[0] as i32 }
fn sz<F>(_: &F) -> i32 { core::mem::size_of::<F>() as i32 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let (a, b) = (cl!(1u8), cl!(2u64));
    printf(c"%d %d %d %d %d %d %d %d\n".as_ptr() as *mut i8, a(1), b(1), sz(&a), sz(&b), cs(&a), cs(&b), ps(&a), ps(&b));
    0
}
