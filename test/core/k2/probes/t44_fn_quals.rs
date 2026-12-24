// t44 (rust-silent-3-1224, the types check; run with RF_CHECK_TYPES=1): an `extern "C"` function as a pointer to Rust's.
// expect: refused E0308: mismatched types: `let p`
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
extern "C" fn c(x: i32) -> i32 { x }
fn f(x: i32) -> i32 { let p: fn(i32) -> i32 = c; p(x) }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(5)
}
