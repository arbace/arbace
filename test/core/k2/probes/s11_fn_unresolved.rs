// K2 round 6 (doc/core/SPEC.md §15.5, G10): a function body naming a value defined nowhere, as a place and as a function
// pointer's value. rustc refuses it (E0425); the front refused the body (`unsupported a path`) and the program failed without
// rustc's words. G10's other places: s10 (a static's address), s12 (a constant), s13 (a static's function pointer).
// expect: refused E0425: cannot find value `missing`
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
static mut cell: i32 = 0;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let h: unsafe extern "C" fn() -> i32 = missing;
    unsafe { cell = h() }
    0
}
