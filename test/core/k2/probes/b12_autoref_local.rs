#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// b12 (item 312, E0596): a method's mutable autoref (a two-phase borrow) of a local not declared `mut`.
// expect: refused E0596: cannot borrow `a` as mutable, as it is not declared as mutable
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let a: [i32; 3] = [1, 2, 3];
    let p = a.as_mut_ptr();
    unsafe { *p = 4; }
    if a[0] == 4 { 1 } else { 0 }
}
