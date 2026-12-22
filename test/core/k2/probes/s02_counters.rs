#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// rf: overflow-checks
// s02 (G2): static mut counters as c2r prints C's file-scope and block-scope statics: read and written through &raw mut and
// &raw const only (edition 2024's static_mut_refs), widths i8 to u64, an array of counters, a static holding a counter's address
static mut CALLS: i32 = 0;
static mut BYTES: [u8; 4] = [250, 0, 0, 0];
static mut WIDE: u64 = 0xffff_ffff_ffff_fff0;
static mut SMALL: i8 = -128;
static mut CUR: *mut i32 = &raw mut CALLS;
#[inline(never)]
fn bump() -> i32 {
    // a block-scope static (C's `static int n;` inside a function)
    static mut N: i32 = 100;
    unsafe {
        let p = &raw mut N;
        *p = (*p).wrapping_add(1);
        let c = &raw mut CALLS;
        *c = (*c).wrapping_add(1);
        *p
    }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    unsafe {
        bump(); bump();
        if bump() != 103 { return 1; }
        if *(&raw const CALLS) != 3 { return 2; }
        let b = &raw mut BYTES as *mut u8;
        let mut i = 0;
        while i < 10 { *b = (*b).wrapping_add(1); *b.wrapping_add(1) = (*b.wrapping_add(1)).wrapping_add(2); i = i + 1; }
        if *b != 4 || *b.wrapping_add(1) != 20 { return 3; }
        let w = &raw mut WIDE;
        *w = (*w).wrapping_add(0x20);
        if *w != 0x10 { return 4; }
        let s = &raw mut SMALL;
        *s = (*s).wrapping_sub(1);
        if *s != 127 { return 5; }
        let cp = *(&raw const CUR);
        *cp = (*cp).wrapping_mul(10);
        if *(&raw const CALLS) != 30 { return 6; }
    }
    0
}
