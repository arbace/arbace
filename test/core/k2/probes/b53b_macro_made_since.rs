// b53b (rust-front-left-1223; rustc: E0659, `matches` is ambiguous): a call that took std's macro, and a later macro call's output imports one of that
// name: found when each call is asked again at the end
// expect: refused expand: E0659: `matches` is ambiguous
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
mod a {
    macro_rules! matches { ($($t:tt)*) => { true } }
    pub(crate) use matches;
}
macro_rules! w { ($($t:tt)*) => { $($t)* } }
fn f() -> bool { matches!(1, 2) }
w! { use a::matches; }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main() -> i32 {
    printf(c"%d\n".as_ptr() as *mut i8, f() as i32);
    0
}
