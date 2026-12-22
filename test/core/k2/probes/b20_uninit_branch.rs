#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b20 (item 424, E0381; asked of main, .tmp/for-main/rf426's b20): a binding assigned on one branch only, read after the
// join (an init reaches the use on some path: `is possibly-uninitialized`).
// expect: refused E0381: used binding `x` is possibly-uninitialized --> test/core/k2/probes/b20_uninit_branch.rs:13:13
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    if argc > 1 { x = 1; }
    let y = x + argc;
    if y == 2 { 1 } else { 0 }
}
