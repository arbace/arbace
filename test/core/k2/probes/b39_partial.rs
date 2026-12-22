#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b39 (item 424, the review's n7; main's rustc 1.99.1 2026-12-22, data/rf426's n7: 13:5): a field assigned of a struct
// binding never assigned (check_if_assigned_path_is_moved, PartialAssignment: always `isn't fully initialized`).
// expect: refused E0381: partially assigned binding `s` isn't fully initialized --> test/core/k2/probes/b39_partial.rs:14:5
#[repr(C)]
struct Pair { a: i32, b: i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut s: Pair;
    s.a = 1;
    s.b = 2;
    s.a + s.b
}
