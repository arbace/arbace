// b52 (rust-front-left-1223; rustc: E0659, `m` is ambiguous): a macro's name its scopes do not tell yet, an import a later macro call of the
// block makes, with one of that name in the module: refused by name, never the module's taken for it
// expect: refused expand: which macro m is, its scopes do not tell
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe { abort() }
}
mod a {
    macro_rules! m { () => { 1i32 } }
    pub(crate) use m;
}
mod b {
    macro_rules! m { () => { 2i32 } }
    pub(crate) use m;
}
macro_rules! w { ($($t:tt)*) => { $($t)* } }
use b::m;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main() -> i32 {
    let x = m!();
    w! { use a::m; }
    printf(c"%d\n".as_ptr() as *mut i8, x);
    0
}
