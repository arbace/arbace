// h3 (queue 827): the shape c2r printed for test/core/kernel/c2r-tu-initcall.c's `int tu_late(void) { return late(); }`
// before queue 827's fix (`static initcall_t const late = setup_b;`, never written, printed `static mut` for holding a
// pointer and read bare): a use of a mutable static in an unsafe fn outside an unsafe block, rustc's unsafe_op_in_unsafe_fn
// (warn-by-default in 2024), which c2r's judge denies (§15.2's V rung: each unsafe operation in a block of its own). The
// front's unsafety check found it on c2r-sample's first run with it (c2r-tu-initcall.c run=unsafety).
// Run as c2r's judge runs it: K2_STD=1 RF_DENY_LINTS=unsafe_op_in_unsafe_fn.
// expect: refused E0133: use of mutable static is unsafe and requires unsafe block
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" fn setup_b() -> i32 { 7 }
static mut late: Option<unsafe extern "C" fn() -> i32> = Some(setup_b);
#[unsafe(no_mangle)]
pub unsafe extern "C" fn tu_late() -> i32 {
    match late {
        Some(c2r_g1) => unsafe {
            c2r_g1()
        },
        None => 0,
    }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    if unsafe { tu_late() } == 7 { 0 } else { 1 }
}
