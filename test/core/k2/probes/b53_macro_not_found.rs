// b53 (rust-front-left-1223; rustc: E0433): a macro of a module that is not there, one of that name in the program: refused, that one not taken
// expect: refused expand: cannot find macro `m` in this scope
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
mod b {
    macro_rules! m { () => { 2i32 } }
    pub(crate) use m;
}
macro_rules! w { ($($t:tt)*) => { $($t)* } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main() -> i32 {
    let x = zz::m!();
    printf(c"%d\n".as_ptr() as *mut i8, x);
    0
}
