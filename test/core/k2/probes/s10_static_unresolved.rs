// K2 round 6 (doc/core/SPEC.md §15.5, G10): a static's initializer naming a static that is defined nowhere. rustc refuses it
// (E0425, cannot find value `missing` in this scope); a front that accepts it runs what rustc rejects. Found by c2r's round 6
// on pr97421-2 (c2r printed `&raw mut e` with e not printed: c2r's bug, fixed; the front accepted the text and the run faulted
// at address 0).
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
static mut f: *mut *mut i32 = &raw mut missing;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe { **f = 6 }
    if unsafe { (&raw const cell).read() } != 6 {
        unsafe { abort() }
    }
    0
}
