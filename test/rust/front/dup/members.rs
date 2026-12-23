// rust-dup-1222: fields (E0124) and an inherent impl's items (E0592), rustc's collection of the types
#![allow(dead_code)]
struct S { a: u8, b: u8, a: u16 } //~ E0124
#[repr(C)]
struct Pad {
    _pad0: u8,
    pub _pad0: [u8; 3], //~ E0124
}
union U { a: u8, a: u8 } //~ E0124
enum E { V { x: u8, x: u8 }, W { x: u8 } } //~ E0124
struct P;
impl P {
    fn m() {}
    const m: u8 = 1; //~ E0592
    fn n(&self) {}
    fn n() {} //~ E0592
}
fn main() {
    struct L { q: u8, q: u8 } //~ E0124
}
