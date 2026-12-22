#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r01 (review of item 424): an assignment in the right operand of `&&` in an `if` condition: the then block is
// reached only through it (rustc_mir_build builder/matches/mod.rs, then_else_break_inner, LogicalOp::And). rustc builds it.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if argc > 0 && { x = argc; true } { return x - 1; }
    1
}
