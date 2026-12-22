#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b07 (item 312, E0594): a compound assignment to a field of an immutable static.
// expect: refused E0594: cannot assign to `S.a`, as `S` is an immutable static item
#[repr(C)]
struct Pair { a: i32, b: i32 }
static S: Pair = Pair { a: 1, b: 2 };
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    S.a += 1;
    if S.a + S.b == 4 { 1 } else { 0 }
}
