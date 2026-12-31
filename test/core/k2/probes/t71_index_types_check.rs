#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t71 (small-c-1230): an array's index no usize, the type checker's own refusal off (RF_FAULTS, rf-index-any): the types check's words.
// expect: refused E0277: the type `[u8]` cannot be indexed by `u16`
fn shade(palette: [u8; 3], row: u16) -> u8 { palette[row] }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { shade([4, 8, 15], argc as u16) as i32 }
