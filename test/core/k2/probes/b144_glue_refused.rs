// expect: refused the drop glue of a G
// rust-silent-1224: a drop whose glue has no symbol (its type's argument a const fn's loop, not evaluated): `drop 6` was not printed
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct G<const N: usize>(i32);
impl<const N: usize> Drop for G<N> { fn drop(&mut self) { unsafe { printf(b"drop %d\n\0".as_ptr(), self.0) }; } }
const fn three(n: usize) -> usize { let mut i = 0; let mut s = 0; while i < n { s += i; i += 1; } s }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    { let g: G<{ three(4) }> = G(6); let _r = &g; }
    unsafe { printf(b"end\n\0".as_ptr()) };
    0
}
