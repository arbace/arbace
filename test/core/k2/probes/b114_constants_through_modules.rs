// b114 (rust-traits-2-1223; rustc's output): a type's constant named through its modules in a length, a constant and a pattern
// (`[0u8; a::S::D as usize]`, `crate::a::b::H::SIZE`: refused by name, the type's path of one segment alone read)
// expect: ready
// expect: prints 5 12 2 9 7 6 3 1 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
trait Len { const LEN: usize; }
mod a {
    pub struct S;
    impl S { pub const D: i32 = 5; }
    impl super::Len for S { const LEN: usize = 6; }
    pub mod b {
        pub struct H;
        impl H { pub const SIZE: usize = 12; pub const S2: usize = super::S::D as usize + 4; }
        pub enum E { X, Y }
        impl E { pub const D: i32 = 2; }
    }
}
struct S;
impl S { const D: i32 = 99; }
const K: usize = crate::a::b::H::S2 - a::b::E::D as usize;
fn m(x: i32) -> i32 { match x { a::b::E::D => 1, a::S::D..=8 => 3, _ => 0 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let (z, h, e) = ([0u8; a::S::D as usize], [0u8; crate::a::b::H::SIZE], [0u8; a::b::E::D as usize]);
    p(z.len() as i32); p(h.len() as i32); p(e.len() as i32);
    p([0u8; self::a::b::H::S2].len() as i32); p([1u8; K].len() as i32); p([0u8; a::S::LEN].len() as i32);
    p(m(6)); p(m(2));
    0
}
