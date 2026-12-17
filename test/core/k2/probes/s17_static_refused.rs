#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s17 (found with G14 by c2r's round 9): a static whose initializer rust-front's CTFE refuses is declared, not defined, and the
// program runs on to a fault reading it (address 0), where rustc defines the static (pointer::wrapping_add is a const fn,
// stable since 1.61) or refuses the program. The code the first failing check.
static mut A: [i32; 3] = [10, 20, 30];
static mut P: *mut i32 = (&raw mut A as *mut i32).wrapping_add(2);
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let p = unsafe { (&raw const P).read() };
    if p as usize == 0 { return 1; }
    if unsafe { *p } != 30 { return 2; }
    0
}
