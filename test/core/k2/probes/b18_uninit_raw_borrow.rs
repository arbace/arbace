#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b18 (item 424, E0381; main's rustc 1.99.1 2026-12-22, data/rf312's m3: 12:13 alone): `&raw mut` of a binding declared
// without an initializer, before its one assignment (in a later block: the init does not reach the use).
// expect: refused E0381: used binding `x` isn't initialized on any path leading to this point --> test/core/k2/probes/b18_uninit_raw_borrow.rs:12:13
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x: i32;
    let p = &raw mut x;
    unsafe { p.write(4); }
    x = 5;
    if x == 5 { 0 } else { 1 }
}
