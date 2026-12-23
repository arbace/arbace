#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t37 (rust-front-left-1223, the types check; run with RF_CHECK_TYPES=1): the same through references, `&*const` made of the wanted `*const`.
// expect: refused E0308: mismatched types: an argument: expected `&*const i32`, found `&*mut i32`
fn rd<T: Copy>(p: &T) -> T { *p }
fn g(p: *const i32) -> i32 { unsafe { *p } }
fn f(x: i32) -> i32 { let mut v = x; let p: *mut i32 = &raw mut v; g(rd(&p)) }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
