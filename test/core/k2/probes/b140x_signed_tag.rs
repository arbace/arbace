// expect: ready
// expect: prints 1|drop 6|2|drop 7|7|
// rust-silent-1224: the tag signed again (rf-signed-switch)
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct S(i32);
impl Drop for S { fn drop(&mut self) { unsafe { printf(b"drop %d\n\0".as_ptr(), self.0) }; } }
#[repr(i8)] enum E { A(S) = -1, B(S) = -2 }
fn eat(s: S) -> i32 { s.0 }
fn f(e: E, b: bool) -> i32 { match e { E::A(s) if b => eat(s), E::A(_) => 1, E::B(_) => 2 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    unsafe {
        printf(b"%d\n\0".as_ptr(), f(E::A(S(5)), false));
        printf(b"%d\n\0".as_ptr(), f(E::B(S(6)), true));
        printf(b"%d\n\0".as_ptr(), f(E::A(S(7)), true));
    }
    0
}
