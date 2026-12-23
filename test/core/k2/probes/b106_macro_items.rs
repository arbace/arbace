// b106 (rust-diff-1223; rustc's output): a struct, an enum and their inherent impls written by a macro at the crate's level, for two names
// each (was refused, "no callee for A::k": a derive was looked for in the root file at the line of the expansion's own text)
// expect: ready
// expect: prints 3 30 14 0 1 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! {
    loop {}
}
unsafe extern "C" {
    fn printf(f: *const u8, ...) -> i32;
}
fn p(x: i64) {
    unsafe {
        printf(c"%lld ".as_ptr() as *const u8, x);
    }
}
macro_rules! st {
    ($n:ident, $k:expr) => {
        struct $n(i64);
        impl $n {
            fn k(&self) -> i64 { self.0 * $k }
        }
    };
}
macro_rules! en {
    ($n:ident) => {
        #[derive(Clone, Copy)]
        enum $n { A, B(i64) }
        impl $n {
            fn k(self) -> i64 { match self { $n::A => 1, $n::B(x) => x } }
        }
    };
}
st!(A, 1);
st!(Be, 10);
en!(E);
en!(Fe);
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(A(3).k());
    p(Be(3).k());
    let e = E::B(7);
    p(e.k() + e.k());
    p(matches!(e, E::A) as i64);
    p(Fe::A.k());
    0
}
