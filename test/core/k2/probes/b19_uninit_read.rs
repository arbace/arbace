#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b19 (item 424, E0381; asked of main, .tmp/for-main/rf426's b19): a read of a binding never assigned (no init anywhere:
// report_use_of_uninitialized's `isn't initialized`), at the operand's place (as_operand's temporary).
// expect: refused E0381: used binding `x` isn't initialized --> test/core/k2/probes/b19_uninit_read.rs:12:13
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let y = x;
    if y == argc { 1 } else { 0 }
}
