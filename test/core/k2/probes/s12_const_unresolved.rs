// K2 round 6 (doc/core/SPEC.md §15.5, G10): a constant's initializer naming a value defined nowhere. rustc refuses it (E0425);
// the front left the constant unevaluated and codegen refused its use, without rustc's words.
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
const K: i32 = missing + 1;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    if K != 7 {
        unsafe { abort() }
    }
    0
}
