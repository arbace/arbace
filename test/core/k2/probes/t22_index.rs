#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t22 (queue 875, the types check; run with RF_CHECK_TYPES=1): an array's index no usize: rustc names the slice, whose SliceIndex is missing (small-c-1230).
// expect: refused E0277: the type `[i32]` cannot be indexed by `i32` (in `f`)
fn f(x: i32) -> i32 { let a = [1i32, 2]; a[x] }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
