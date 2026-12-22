#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// expect: refused E0080
// s04 (G8, negative control): a module-level `const _` whose assertion is false (P's size is 8, not 12): rustc refuses the
// program (E0080, rustc_hir_analysis evaluating every free constant), and so must the front: `refused (E0080: ..)`, never a run.
// c2r's layout lines are such assertions (k2-raiser's la_bad.rs).
#[repr(C)]
#[derive(Clone, Copy)]
struct P { c: i8, x: i32 }
const _: () = assert!(core::mem::size_of::<P>() == 12 && core::mem::offset_of!(P, x) == 4);
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { let p = P { c: 1, x: 2 }; p.x - 2 + p.c as i32 - 1 }
