#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s16 (found by c2r's round 9 on torture-execute/20040302-1): the dispatch tier's computed goto (§15.2's D) keeps a label's
// address as its state number cast to a pointer, `N as *mut u8`, in a static's table as C's `static void *l[] = { &&a, &&b }`.
// The code the first failing check.
static mut TAB: [*mut u8; 3] = [1usize as *mut u8, 2usize as *mut u8, 7usize as *mut u8];
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let p = 3usize as *mut u8;
    if p as usize != 3 { return 1; }
    if p as usize as u32 != 3 { return 2; }
    let q = unsafe { (*&raw mut TAB)[1] };
    if q as usize != 2 { return 3; }
    let i: i32 = 2;
    let st = unsafe { (*&raw mut TAB)[i as usize] } as usize as u32;
    if st != 7 { return 4; }
    0
}
