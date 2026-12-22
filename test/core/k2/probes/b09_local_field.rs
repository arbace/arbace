#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b09 (item 312, E0596): `&raw mut` of a field of a local not declared `mut` (the root's name in the reason).
// expect: refused E0596: cannot borrow `s.a` as mutable, as `s` is not declared as mutable
#[repr(C)]
struct Pair { a: i32, b: i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let s = Pair { a: 1, b: 2 };
    let p = &raw mut s.a;
    unsafe { *p = 4; }
    if s.a + s.b == 6 { 1 } else { 0 }
}
