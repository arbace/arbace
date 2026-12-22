#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r14 (review of item 424): an arm ending in an empty match on an uninhabited value (type `!`). rustc builds it.
// expect: ready
enum Void {}
#[inline(never)]
fn get(a: i32) -> Result<i32, Void> { Ok(a) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    match get(argc) { Ok(a) => x = a, Err(e) => match e {} }
    x - 1
}
