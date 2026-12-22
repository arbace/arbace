#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// u10 (queue 827): u09's read and a write in unsafe blocks, `&raw mut` of the static outside one (safe: a raw borrow of
// the static's place), and an immutable static read outside one.
// expect: ready
static mut N: i32 = 5;
static K: i32 = 2;
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let p = &raw mut N;
    unsafe { N += K; }
    if unsafe { *p } == 7 { 0 } else { 1 }
}
