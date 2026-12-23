// b47 (rust-refuse-1223; rustc 1.99.1: error[E0277] at 14:15): a static of a raw pointer, which is not Sync: refused in a run with no record
// expect: refused E0277: `*mut i32` cannot be shared between threads safely (the static `table`) --> test/core/k2/probes/b47_static_not_sync.rs:14:15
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
static mut cell: i32 = 5;
static table: *mut i32 = &raw mut cell;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe { printf(b"%d\n\0".as_ptr() as *mut i8, *table); }
    0
}
