#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t73 (small-c-1230; run with RF_CHECK_TYPES=1): a Vec's index no usize: rustc names its slice.
// expect: refused E0277: the type `[i64]` cannot be indexed by `u8`
extern crate alloc;
fn pick(hands: alloc::vec::Vec<i64>, seat: u8) -> i64 { hands[seat] }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { pick(alloc::vec::Vec::new(), argc as u8) as i32 }
