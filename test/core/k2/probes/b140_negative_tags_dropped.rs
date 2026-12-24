// expect: ready
// expect: prints drop 5|1|drop 6|2|drop 7|7|
// rust-silent-1224: the drop of the variant left over, by a tag that is negative: `drop 5` was not printed (the ladder took -1 for an i8 tag of 255)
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
