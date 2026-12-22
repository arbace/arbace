#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// w3 (review of item 424, the words): a labeled block no break targets ends no block (scope.rs in_breakable_scope: no
// break, no exit block), so the later assignment is in the use's block: rustc's `is possibly-uninitialized`.
// expect: refused E0381: used binding `x` is possibly-uninitialized --> test/core/k2/probes/b36_label_no_break.rs:12:21
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let a = 'blk: { x };
    x = argc;
    a + x
}
