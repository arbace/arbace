#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b06 (item 312, E0594): an assignment to an immutable static (mutate_place: the same place, AccessKind::Mutate).
// expect: refused E0594: cannot assign to immutable static item `K`
static K: i32 = 3;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    K = 4;
    if K == 4 { 1 } else { 0 }
}
