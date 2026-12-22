#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b05 (item 312, E0596): `&raw mut` of an element of an immutable static array (the index a temporary in MIR: `[_]`).
// expect: refused E0596: cannot borrow `T[_]` as mutable, as `T` is an immutable static item
static T: [i32; 3] = [1, 2, 3];
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p = &raw mut T[1];
    unsafe { *p = 4; }
    if T[1] == 4 { 1 } else { 0 }
}
