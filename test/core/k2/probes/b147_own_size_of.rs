// expect: ready
// expect: prints 3 5|8 14|
// rust-silent-1224: the crate's own `size_of` and `align_of` in a length are not core's
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
mod mine { pub const fn size_of<T>() -> usize { 3 } pub const fn align_of<T>() -> usize { 5 } }
fn sum(s: &[u8]) -> i32 { let mut n = 0; let mut i = 0; while i < s.len() { n += s[i] as i32; i += 1; } n }
fn inc(x: i32) -> i32 { x + 1 } fn dbl(x: i32) -> i32 { x * 2 }
static FS: [fn(i32) -> i32; 2] = [inc, dbl];   // (two allocations named by a hash)
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let a: [u8; mine::size_of::<u64>()] = [1; 3];
    let b: [u8; mine::align_of::<u64>()] = [1; 5];
    unsafe { printf(b"%d %d\n\0".as_ptr(), sum(&a), sum(&b)); printf(b"%d %d\n\0".as_ptr(), FS[a.len() - 3](7), FS[b.len() - 4](7)); }
    0
}
