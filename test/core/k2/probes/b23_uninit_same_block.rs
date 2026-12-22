#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b23 (item 424, E0381; asked of main, .tmp/for-main/rf426's b23): a read before the binding's one assignment in the same
// basic block (is_init_reachable: the init's block dominates the use's, so it counts as reaching: `is possibly-uninitialized`,
// where b18's later block gives `on any path`).
// expect: refused E0381: used binding `x` is possibly-uninitialized --> test/core/k2/probes/b23_uninit_same_block.rs:13:13
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let y = x;
    x = 5;
    if y + x == argc { 1 } else { 0 }
}
