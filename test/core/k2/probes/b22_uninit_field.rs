#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b22 (item 424, E0381; asked of main, .tmp/for-main/rf426's b22): a field of a struct binding never assigned, read: the
// binding named (the move path found uninitialized), at the field's place.
// expect: refused E0381: used binding `s` isn't initialized --> test/core/k2/probes/b22_uninit_field.rs:14:13
#[repr(C)]
struct Pair { a: i32, b: i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let s: Pair;
    let a = s.a;
    if a == argc { 1 } else { 0 }
}
