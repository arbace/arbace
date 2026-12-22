#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s05 (G8): s04's program with true assertions, as c2r prints a struct's layout lines (size, alignment, each field's offset):
// evaluated at front time and the program run, status 0
#[repr(C)]
#[derive(Clone, Copy)]
struct P { c: i8, x: i32 }
const _: () = assert!(core::mem::size_of::<P>() == 8 && core::mem::offset_of!(P, x) == 4);
const _: () = assert!(core::mem::align_of::<P>() == 4 && core::mem::offset_of!(P, c) == 0);
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { let p = P { c: 1, x: 2 }; p.x - 2 + p.c as i32 - 1 }
