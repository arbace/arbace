#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// p04: unsafe blocks and raw pointers: *mut T, .add, .offset, .wrapping_add, read/write, ptr::null, is_null, offset_from, casts
use core::ptr;
#[inline(never)]
unsafe fn sum(p: *const i32, n: usize) -> i32 {
    let mut s = 0i32; let mut i = 0usize;
    while i < n { s = s.wrapping_add(unsafe { *p.add(i) }); i += 1; }
    s
}
#[unsafe(no_mangle)]
pub extern "C" fn main(_argc: i32, _argv: *const *const u8) -> i32 {
    let mut a: [i32; 4] = [1, 2, 3, 4];
    let p: *mut i32 = a.as_mut_ptr();
    unsafe {
        ptr::write(p.add(1), 20);
        *p.offset(2) = 30;
        let q = p.wrapping_add(3);
        q.write(q.read() * 10);
        if sum(p, 4) != 91 { return 1; }
        if q.offset_from(p) != 3 { return 2; }
        let n: *const u8 = ptr::null();
        if !n.is_null() { return 3; }
        let b = p as *mut u8;
        if *b.add(4) != 20 { return 4; }
        let addr = p as usize;
        if (addr as *const i32) != p as *const i32 { return 5; }
    }
    0
}
