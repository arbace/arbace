#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b42 (item 424, the review's n9 in a no_std frame; main's rustc 1.99.1 2026-12-22, data/rf426's n9: two errors, `x` then
// `y`, both at the closure's `||`): the first refuses.
// expect: refused E0381: used binding `x` isn't initialized --> test/core/k2/probes/b42_two_captures.rs:13:13
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let y: i32;
    let f = || x + y + x;
    f()
}
