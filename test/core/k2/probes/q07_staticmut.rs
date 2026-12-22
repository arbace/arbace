#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// q07: static mut of scalars and arrays, no address in an initializer; &raw mut at run time
static mut COUNTER: i32 = 5;
static mut TABLE: [u16; 3] = [10, 20, 30];
#[inline(never)] fn bump() { unsafe { COUNTER = COUNTER + 1; } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    bump(); bump();
    unsafe {
        if COUNTER != 7 { return 1; }
        let p = &raw mut COUNTER;
        *p = *p + 1;
        if COUNTER != 8 { return 2; }
        TABLE[1] = TABLE[0] + TABLE[2];
        if TABLE[1] != 40 { return 3; }
    }
    0
}
