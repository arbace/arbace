#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b02 (item 312, E0596): `&mut` of an immutable static (is_mutable: the deref of its StaticRef, a `&i32`, is never mutable).
// expect: refused E0596: cannot borrow immutable static item `K` as mutable
static K: i32 = 3;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let r = &mut K;
    *r = 4;
    if K == 4 { 1 } else { 0 }
}
