#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// r10 (review of item 424): nested labeled blocks, a break out of both, a break out of the inner, a loop broken with a
// value. rustc builds it.
// expect: ready
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    'outer: { 'inner: { if argc > 0 { x = 1; break 'outer; } break 'inner; } x = 2; }
    let y: i32;
    let v = loop { if argc > 0 { break argc; } };
    y = v;
    x + y - 2
}
