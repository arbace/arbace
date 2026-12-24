// expect: line of the async function `count` is not built
// rust-silent-2-1224: an async function's call, not awaited, runs nothing (rustc's program prints 0); it is not built, so refused by name
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
async fn count(n: &mut i32) { *n += 1; }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let mut n = 0;
    { let _f = count(&mut n); }
    unsafe { printf(b"%d\n\0".as_ptr(), n) };
    0
}
