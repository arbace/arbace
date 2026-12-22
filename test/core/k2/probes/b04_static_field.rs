#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b04 (item 312, E0596): `&raw mut` of a field of an immutable static (report_mutability_error's StaticRef arm, a projection:
// the place's words and the static's name).
// expect: refused E0596: cannot borrow `S.b` as mutable, as `S` is an immutable static item
#[repr(C)]
struct Pair { a: i32, b: i32 }
static S: Pair = Pair { a: 1, b: 2 };
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p = &raw mut S.b;
    unsafe { *p = 4; }
    if S.a + S.b == 5 { 1 } else { 0 }
}
