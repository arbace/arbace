// b51 (rust-front-left-1223; rustc's output): a macro's name by its scopes, each call the macro rustc takes: two modules' of one name by
// path, renamed (`use m as k`), imported, globbed, a std name's own in a child module and std's outside it, by the text, again
// defined, a fn's own, #[macro_export]'s through $crate, a chain of imports, a module's alias, #[macro_use]
// expect: ready
// expect: prints 1 2|3 4 3|5 1|6 7 8|9 6|10 11|12 2|13 1 2|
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
    macro_rules! r { () => { 3i32 } }
    macro_rules! matches { () => { 5i32 } }
    pub(crate) use m;
    pub(crate) use r as k;
    pub(crate) use matches;
}
mod b {
    macro_rules! m { () => { 2i32 } }
    macro_rules! r { () => { 4i32 } }
    pub(crate) use m;
    pub(crate) use r as k;
}
mod z {
    use super::a::matches;
    pub fn f() -> i32 { matches!() }
}
mod g {
    use super::a::*;
    pub fn f() -> i32 { k!() }
}
macro_rules! t { () => { 6i32 } }
mod n {
    pub fn f() -> i32 { t!() }
    macro_rules! t { () => { 7i32 } }
    pub fn g() -> i32 { t!() }
}
fn own() -> i32 {
    macro_rules! t { () => { 8i32 } }
    t!()
}
mod e {
    #[macro_export]
    macro_rules! inner { () => { 9i32 } }
    #[macro_export]
    macro_rules! outer { () => { $crate::inner!() } }
}
mod h {
    macro_rules! inner { () => { 10i32 } }
    pub fn f() -> i32 { inner!() }
}
mod c {
    pub(crate) use super::b::m as o;
}
use a as alias;
#[macro_use]
mod u {
    macro_rules! used { () => { 13i32 } }
}
macro_rules! again { () => { 11i32 } }
fn first() -> i32 { again!() }
macro_rules! again { () => { 12i32 } }
use c::o;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe {
        printf(b"%d %d\n\0".as_ptr() as *mut i8, a::m!(), b::m!());
        printf(b"%d %d %d\n\0".as_ptr() as *mut i8, a::k!(), b::k!(), g::f());
        printf(b"%d %d\n\0".as_ptr() as *mut i8, z::f(), matches!(Some(1), Some(_)) as i32);
        printf(b"%d %d %d\n\0".as_ptr() as *mut i8, n::f(), n::g(), own());
        printf(b"%d %d\n\0".as_ptr() as *mut i8, outer!(), t!());
        printf(b"%d %d\n\0".as_ptr() as *mut i8, h::f(), first());
        printf(b"%d %d\n\0".as_ptr() as *mut i8, again!(), o!());
        printf(b"%d %d %d\n\0".as_ptr() as *mut i8, used!(), alias::m!(), crate::b::m!());
    }
    0
}
