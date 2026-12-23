// b45 (rust-dup-1222; rustc 1.99.1: error[E0428] at 15:1): a static and a function of one name, 768b's shape (`tick`): the front kept the first silently and ran the program
// expect: refused E0428: the name `tick` is defined multiple times --> test/core/k2/probes/b45_dup_item.rs:15:1 (the value namespace of this module; first at 14:1)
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
struct tick { a: i32 }
static tick: i32 = 5;
fn tick() -> i32 { 7 }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe { printf(b"%d\n\0".as_ptr() as *mut i8, tick); }
    0
}
