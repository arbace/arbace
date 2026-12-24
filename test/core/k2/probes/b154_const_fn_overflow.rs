// expect: line late(3)
// rust-silent-2-1224: an overflow (E0080) in the type a later use gives: no value, refused by name
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
const fn late(n: usize) -> usize { let mut s = 0; let mut i = 0; while i < n { i += 1; s += 100; } s -= 150; let t: u8 = s; t as usize }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let b = [2u8; late(3)];
    unsafe { printf(b"%d\n\0".as_ptr(), b.len() as i32) };
    0
}
