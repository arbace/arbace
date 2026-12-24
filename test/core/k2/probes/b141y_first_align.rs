// expect: ready
// expect: prints 16 16|8|4|
// rust-silent-1224: the first align taken, not the greatest (rf-repr-first)
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
#[repr(align(0x10))] struct A(u8);
#[repr(align(8))] #[repr(align(16))] struct B(u8);
#[repr(packed(0x2))] struct P(u8, u16);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe {
        printf(b"%d %d\n\0".as_ptr(), core::mem::size_of::<A>() as i32, core::mem::align_of::<A>() as i32);
        printf(b"%d\n\0".as_ptr(), core::mem::align_of::<B>() as i32);
        printf(b"%d\n\0".as_ptr(), core::mem::size_of::<P>() as i32);
    }
    0
}
