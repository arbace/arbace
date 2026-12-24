// expect: ready
// expect: prints 0 5|
// rust-silent-1224: a packed struct's field moved out before its destructor runs, which sees it aligned
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct D(u32);
impl Drop for D { fn drop(&mut self) { unsafe { printf(b"%d %d\n\0".as_ptr(), ((self as *mut D as usize) % 4) as i32, self.0) }; } }
#[repr(C, packed)] struct P(u8, D);
#[repr(align(8))] struct Al(P);
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    { let p = Al(P(1, D(5))); let _r = &p; }
    0
}
