#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b03 (item 312, E0596): `core::ptr::addr_of_mut!` of an immutable static (the macro's `&raw mut $place`).
// expect: refused E0596: cannot borrow immutable static item `K` as mutable
static K: i32 = 3;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p = core::ptr::addr_of_mut!(K);
    unsafe { *p = 4; }
    if K == 4 { 1 } else { 0 }
}
