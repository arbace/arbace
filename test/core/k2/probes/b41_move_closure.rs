#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b41 (item 424, the review's n8 in a no_std frame; main's rustc 1.99.1 2026-12-22, data/rf426's n8: at `move ||`, 4:13 in
// its own file, the span from `move`): a `move` closure capturing a binding never assigned.
// expect: refused E0381: used binding `x` isn't initialized --> test/core/k2/probes/b41_move_closure.rs:12:13
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let f = move || x + 1;
    f()
}
