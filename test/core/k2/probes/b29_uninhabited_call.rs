#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r05 (review of item 424): a call returning an empty enum ends the path: rustc_mir_transform lint_and_remove_uninhabited
// (run in mir_built, before borrowck) removes the call's return edge ("The presence or absence of a return edge affects
// control-flow sensitive MIR checks"). rustc builds it.
// expect: ready
enum Void {}
#[inline(never)]
fn die() -> Void { loop {} }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if argc > 0 { x = argc; } else { die(); }
    x - 1
}
