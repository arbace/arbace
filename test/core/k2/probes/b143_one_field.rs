// expect: ready
// expect: prints 8 9 9|
// rust-silent-1224: a struct of one field at its own size in a static and a promoted array: the code read past the global
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[repr(align(16))] struct A(u8);
static AL: [A; 17] = [A(8), A(9), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(7)];
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let i = (_c as usize) & 1; let r: &[A; 17] = &[A(8), A(9), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(0), A(7)];
    unsafe { printf(b"%d %d %d\n\0".as_ptr(), AL[1 - i].0 as i32, AL[i].0 as i32, r[i].0 as i32) };
    0
}
