#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b40 (item 424, the review's n5; main's rustc 1.99.1 2026-12-22, data/rf426's n5: 11:13, the closure's header `||`): a
// closure capturing a binding never assigned (the capture is the use, at the closure's fn_decl_span).
// expect: refused E0381: used binding `x` isn't initialized --> test/core/k2/probes/b40_closure_capture.rs:12:13
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let f = || x + 1;
    f()
}
