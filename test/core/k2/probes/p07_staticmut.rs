#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p07: static mut (C's statics), &raw mut, a static holding another's address
static mut COUNTER: i32 = 5;
static mut TABLE: [u16; 3] = [10, 20, 30];
static mut P: *mut i32 = &raw mut COUNTER;
#[inline(never)] fn bump() { unsafe { COUNTER += 1; } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    bump(); bump();
    unsafe {
        if COUNTER != 7 { return 1; }
        *P += 1;
        if COUNTER != 8 { return 2; }
        TABLE[1] = TABLE[0] + TABLE[2];
        if TABLE[1] != 40 { return 3; }
        let t = &raw mut TABLE;
        (*t)[2] = 1;
        if TABLE[2] != 1 { return 4; }
    }
    0
}
