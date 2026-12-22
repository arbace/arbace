#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b08 (item 312, E0596): `&raw mut` of a local not declared `mut` (its local Mutability::Not, initialized where bound).
// expect: refused E0596: cannot borrow `x` as mutable, as it is not declared as mutable
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let x = 3;
    let p = &raw mut x;
    unsafe { *p = 4; }
    if x == 4 { 1 } else { 0 }
}
