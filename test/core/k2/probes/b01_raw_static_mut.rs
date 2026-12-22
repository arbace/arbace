// b01 (item 312; q/data/865/rustc/raw_static_mut.rs, main's rustc 1.99.1 2026-12-21: error[E0596]: cannot borrow immutable static item `K` as mutable): a `&raw mut` of an immutable static, which rust-front ran (`4`)
// expect: refused E0596: cannot borrow immutable static item `K` as mutable
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
static K: i32 = 3;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let p = &raw mut K;
    unsafe { *p = 4; }
    unsafe { printf(b"%d\n\0".as_ptr() as *mut i8, *p); }
    0
}
