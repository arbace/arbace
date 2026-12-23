// b69 (rust-traits-1223; rustc: E0599): an inherent impl nested in a trait's takes the trait out of scope
// expect: refused E0599: no `u` found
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
mod a { pub trait T { fn u(&self) -> i32 { 3 } } impl T for u8 {} }
struct Q;
impl a::T for Q { fn u(&self) -> i32 { struct L; impl L { fn q() -> i32 { 3u8.u() } } L::q() } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    0
}
