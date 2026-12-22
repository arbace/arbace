#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// w4 (review of item 424, the words): ConditionVisitor's ReferencedStatementsVisitor finds only `x = ..;` statements
// (StmtKind::Semi), not a match arm's `1 => x = 2`: no condition error after the use, so the reaching `x = 1;` gives
// rustc's `is possibly-uninitialized`.
// expect: refused E0381: used binding `x` is possibly-uninitialized --> test/core/k2/probes/b37_arm_expr_init.rs:14:13
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let mut x: i32;
    if argc > 1 { x = 1; }
    let a = x;
    match argc { 1 => x = 2, _ => {} }
    a + x
}
