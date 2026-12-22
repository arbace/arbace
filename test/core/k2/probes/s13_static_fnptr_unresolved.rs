// K2 round 6 (doc/core/SPEC.md §15.5, G10): a static's function pointer naming a function defined nowhere (`Some(missing)`, c2r's
// shape of a C function pointer). rustc refuses it (E0425); the front ran it, the static zero, and the call faulted at address 0.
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
static mut g: Option<unsafe extern "C" fn() -> i32> = Some(missing);
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    match unsafe { g } {
        Some(h) => unsafe { h() },
        None => 1,
    }
}
