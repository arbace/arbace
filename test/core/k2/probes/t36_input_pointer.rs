#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t36 (rust-front-left-1223, the types check; run with RF_CHECK_TYPES=1): a call's input its expected type makes `*const`, given `*mut` (c2r-volatile.c's volatile-infer).
// expect: refused E0308: mismatched types: an argument: expected `*const *const _`, found `*const *mut *mut i32`
unsafe fn rd<T: Copy>(p: *const T) -> T { unsafe { *p } }
fn f(x: i32) -> i32 { let mut v = x; let mut p = &raw mut v; let pp: *mut *mut i32 = &raw mut p; unsafe { *rd(rd(&raw const pp)) } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
