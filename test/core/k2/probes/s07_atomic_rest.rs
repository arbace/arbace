#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s07 (K2, the atomic keys): the rest of c2r's atomic vocabulary, SeqCst: swap and the fetch_* family on the integer types
// (i8, u16, i64, usize), AtomicBool's, AtomicPtr's swap and fetch_byte_add/sub, as_ptr, fence; the code the first failing check
use core::sync::atomic::{fence, AtomicBool, AtomicI64, AtomicI8, AtomicPtr, AtomicU16, AtomicUsize, Ordering::SeqCst};
#[inline(never)] fn id_i8(x: i8) -> i8 { x }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let mut c: i8 = id_i8(0x5a);
    let a = unsafe { AtomicI8::from_ptr(&raw mut c) };
    if a.swap(0x0f, SeqCst) != 0x5a { return 1; }
    if a.fetch_and(0x3c, SeqCst) != 0x0f || a.load(SeqCst) != 0x0c { return 2; }
    if a.fetch_or(0x41, SeqCst) != 0x0c || a.load(SeqCst) != 0x4d { return 3; }
    if a.fetch_xor(0x7f, SeqCst) != 0x4d || a.load(SeqCst) != 0x32 { return 4; }
    if a.fetch_nand(0x33, SeqCst) != 0x32 || a.load(SeqCst) != !0x32i8 { return 5; }
    if a.fetch_sub(1, SeqCst) != !0x32i8 || a.load(SeqCst) != !0x32i8 - 1 { return 6; }
    if a.as_ptr() != &raw mut c { return 7; }

    let mut h: u16 = 1;
    let u = unsafe { AtomicU16::from_ptr(&raw mut h) };
    if u.fetch_sub(2, SeqCst) != 1 || u.load(SeqCst) != 0xffff { return 8; }
    let mut l: i64 = i64::MIN;
    let w = unsafe { AtomicI64::from_ptr(&raw mut l) };
    if w.fetch_sub(1, SeqCst) != i64::MIN || w.load(SeqCst) != i64::MAX { return 9; }
    let mut z: usize = 7;
    let s = unsafe { AtomicUsize::from_ptr(&raw mut z) };
    if s.fetch_xor(5, SeqCst) != 7 || s.swap(9, SeqCst) != 2 { return 10; }
    match s.compare_exchange(9, 10, SeqCst, SeqCst) { Ok(9) => {} _ => return 11 }

    let mut f: bool = false;
    let t = unsafe { AtomicBool::from_ptr(&raw mut f) };
    if t.swap(true, SeqCst) || !t.load(SeqCst) { return 12; }
    if !t.fetch_xor(true, SeqCst) || t.load(SeqCst) { return 13; }
    if t.fetch_or(true, SeqCst) || !t.fetch_and(false, SeqCst) { return 14; }
    if t.fetch_nand(true, SeqCst) || !t.load(SeqCst) { return 15; }
    t.store(false, SeqCst);
    match t.compare_exchange(false, true, SeqCst, SeqCst) { Ok(false) => {} _ => return 16 }
    if unsafe { (&raw const f).read() } != true { return 17; }

    let mut arr: [u32; 4] = [10, 20, 30, 40];
    let base = &raw mut arr as *mut u32;
    let mut pv: *mut u32 = base;
    let ap = unsafe { AtomicPtr::from_ptr(&raw mut pv) };
    if ap.fetch_byte_add(8, SeqCst) != base { return 18; }
    if unsafe { ap.load(SeqCst).read() } != 30 { return 19; }
    if ap.fetch_byte_sub(4, SeqCst) != base.wrapping_add(2) || unsafe { ap.load(SeqCst).read() } != 20 { return 20; }
    ap.store(base, SeqCst);
    if ap.swap(base.wrapping_add(3), SeqCst) != base { return 21; }
    match ap.compare_exchange(base.wrapping_add(3), base, SeqCst, SeqCst) { Ok(v) if v == base.wrapping_add(3) => {} _ => return 22 }
    if unsafe { ap.as_ptr().read() } != base { return 23; }
    fence(SeqCst);
    0
}
