// b125 (rust-front-diff-3-1223): as b123, one generic function at two arguments
// expect: refused E0308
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
fn sz<T>() -> usize { core::mem::size_of::<T>() }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let f = loop { if argc == 2 { break sz::<u8> } break sz::<u32> };
    f() as i32
}
