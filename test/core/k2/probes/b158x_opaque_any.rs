// expect: ready
// expect: prints end|
// rust-silent-2-1224: not asked (rf-opaque-any): the wrong program runs
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct P(i32);
fn f() -> impl core::fmt::Display { P(1) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let _x = f();
    unsafe { printf(b"end\n\0".as_ptr()) };
    0
}
