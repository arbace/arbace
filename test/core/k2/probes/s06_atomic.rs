#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s06 (K2, the atomic keys): C's atomic operations as c2r spells them, core::sync::atomic through `from_ptr` on a raw pointer,
// SeqCst everywhere: an AtomicI32 and an AtomicU64's fetch_add, load, store and compare_exchange (success and failure), each
// read back through the plain pointer too; the code the first failing check
use core::sync::atomic::{AtomicI32, AtomicU64, Ordering::SeqCst};
#[inline(never)] fn id_i32(x: i32) -> i32 { x }
#[inline(never)] fn id_u64(x: u64) -> u64 { x }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let mut x: i32 = id_i32(5);
    let p = &raw mut x;
    let a = unsafe { AtomicI32::from_ptr(p) };
    if a.fetch_add(3, SeqCst) != 5 { return 1; }
    if unsafe { p.read() } != 8 || a.load(SeqCst) != 8 { return 2; }
    a.store(id_i32(i32::MAX), SeqCst);
    if a.fetch_add(1, SeqCst) != i32::MAX || a.load(SeqCst) != i32::MIN { return 3; }
    match a.compare_exchange(i32::MIN, -7, SeqCst, SeqCst) { Ok(v) if v == i32::MIN => {} _ => return 4 }
    match a.compare_exchange(0, 9, SeqCst, SeqCst) { Err(v) if v == -7 => {} _ => return 5 }
    if unsafe { p.read() } != -7 { return 6; }

    let mut y: u64 = id_u64(u64::MAX - 1);
    let q = &raw mut y;
    let b = unsafe { AtomicU64::from_ptr(q) };
    if b.fetch_add(3, SeqCst) != u64::MAX - 1 || b.load(SeqCst) != 1 { return 7; }
    b.store(id_u64(0x1_0000_0000), SeqCst);
    if unsafe { q.read() } != 0x1_0000_0000 { return 8; }
    match b.compare_exchange(0x1_0000_0000, 42, SeqCst, SeqCst) { Ok(v) if v == 0x1_0000_0000 => {} _ => return 9 }
    match b.compare_exchange(0x1_0000_0000, 43, SeqCst, SeqCst) { Err(42) => {} _ => return 10 }
    if b.load(SeqCst) != 42 || unsafe { q.read() } != 42 { return 11; }
    0
}
