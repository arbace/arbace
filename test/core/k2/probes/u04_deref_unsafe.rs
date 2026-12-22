#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u04 (queue 827): u03's dereference in an unsafe block; `&raw const *p` outside one (a raw borrow of a deref is safe).
// expect: ready
fn get(p: *const i32) -> i32 { let q = &raw const *p; unsafe { *q } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 { let a = 7; if get(&raw const a) == 7 { 0 } else { 1 } }
