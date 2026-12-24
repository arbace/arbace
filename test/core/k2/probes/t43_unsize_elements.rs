// t43 (rust-silent-3-1224, the types check; run with RF_CHECK_TYPES=1): t42 with rf-unsize-elements: its second byte read, 1 not 2.
// expect: ready
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
fn f(x: &[i32; 2]) -> u8 { let y: &[u8] = x; y[1] }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    f(&[256, 2]) as i32
}
