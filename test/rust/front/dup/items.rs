// rust-dup-1222: two items of one name in one namespace of a module, a block, an enum, a trait (E0428)
#![allow(dead_code)]
struct A;
struct A; //~ E0428
fn f() {}
pub(crate) fn f() {} //~ E0428
fn g() {}
static g: i32 = 3; //~ E0428
const C: u8 = 1;
#[inline]
fn C() {} //~ E0428
struct U;
fn U() {} //~ E0428
fn T() {}
#[derive(Clone)]
struct T(u8); //~ E0428
enum E { X, Y(u8), X } //~ E0428
enum E {} //~ E0428
type E = u8; //~ E0428
trait Tr {
    fn m();
    const m: u8; //~ E0428
    type Q;
    type Q; //~ E0428
}
mod Tr {} //~ E0428
union E { a: u8 } //~ E0428
mod inner {
    pub fn h() {}
    pub fn h() {} //~ E0428
}
unsafe extern "C" {
    fn puts(p: *const u8) -> i32;
    static environ: *const u8;
    fn f(); //~ E0428
}
unsafe extern "C" { fn puts(p: *const u8) -> i32; } //~ E0428
macro_rules! make { ($n:ident) => { fn $n() {} fn helper() {} } } //~ E0428
make!(one);
make!(two);
#[macro_export]
macro_rules! exported { () => {} }
mod m2 {
    #[macro_export]
    macro_rules! exported { () => {} } //~ E0428
}
fn main() {
    fn k() {}
    static k: u8 = 1; //~ E0428
    {
        struct S { a: u8 }
        let _ = S { a: 1 }.a;
        enum S {} //~ E0428
    }
    let _c = || { fn z() {} fn z() {} }; //~ E0428
    impl A2 { fn q() { const D: u8 = 1; const D: u8 = 2; } } //~ E0428
    struct A2;
    let _: [u8; { fn w() {} fn w() {} 2 }] = [0; 2]; //~ E0428
}
