#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t72 (small-c-1230): t22's shape with a fault planted (RF_FAULTS, rf-index-self: the array itself named).
// expect: refused E0277: the type `[u8; 3]` cannot be indexed by `u16`
fn shade(palette: [u8; 3], row: u16) -> u8 { palette[row] }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { shade([4, 8, 15], argc as u16) as i32 }
