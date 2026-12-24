// expect: ready
// expect: prints drop 7|15 3 3 8 13|
// rust-silent-2-1224: a value of `&dyn Cb`, `&mut dyn Cm<T>` or `impl Cb` called, `trait Cb: Fn(..)`: by the supertraits of its bounds
#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
trait Cb: Fn(i32) -> i32 {}
impl<F: Fn(i32) -> i32> Cb for F {}
trait Cm<T>: FnMut(T) -> T {}
impl<T, F: FnMut(T) -> T> Cm<T> for F {}
struct D(i32);
impl Drop for D { fn drop(&mut self) { unsafe { printf(b"drop %d\n\0".as_ptr(), self.0) }; } }
fn by_ref(f: &dyn Cb) -> i32 { f(1) + f(2) }
fn by_mut(f: &mut dyn Cm<i32>) -> i32 { f(1); f(2) }
fn made(d: D) -> impl Cb { move |x| x + d.0 }
fn count() -> impl Cm<i32> { let mut n = 10; move |x| { n += x; n } }
#[unsafe(no_mangle)]
pub extern "C" fn main(_c: i32, _v: *const *const u8) -> i32 {
    let k = 5;
    let a = by_ref(&|x| x * k);
    let mut n = 0;
    let b = by_mut(&mut |x| { n += x; n });
    let f = made(D(7));
    let c = f(1);
    let mut g = count();
    g(1);
    unsafe { printf(b"%d %d %d %d %d\n\0".as_ptr(), a, b, n, c, g(2)) };
    0
}
