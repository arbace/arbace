// b46 (rust-dup-1222): one name in two namespaces, `_` constants, a block's own item, a local over a function's name, a macro's
// hygienic local, a nested module's local over a static of the root, its Option the
// prelude's and not the root's: rustc accepts each and the front must
// expect: ready
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
#[repr(C)]
struct tick { a: i32 }
fn tick() -> i32 { 7 }
const _: () = ();
static total: i32 = 5;
struct Option(i32);
mod nested {
    pub fn f(a: i32) -> i32 { let total = a; total }
    pub fn g(a: Option<i32>) -> i32 { match a { Some(x) => x, None => 0 } }
}
const _: () = assert!(core::mem::size_of::<tick>() == 4);
fn over() -> i32 { let tick = 3; tick }
macro_rules! two { ($i:ident) => { let (tmp, $i) = (1, 2); let _ = tmp; } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let s = tick { a: tick() };
    let n = { fn tick() -> i32 { 9 } tick() };
    two!(tmp);
    unsafe { printf(b"%d %d %d %d %d %d %d %d\n\0".as_ptr() as *mut i8, s.a, n, over(), tmp, total, nested::f(8), nested::g(Some(4)), Option(6).0); }
    0
}
