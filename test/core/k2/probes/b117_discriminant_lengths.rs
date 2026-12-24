// b117 (rust-traits-2-1223; rustc's output; its review's program): a unit variant's discriminant as a length and a const argument, a constant
// and a struct's field's type, written or counted (`[u8; Kind::Count as usize]`: refused by name)
// expect: ready
// expect: prints 2 2 4 5 9 3 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
enum Kind { A, B, Count } mod a { pub enum E { X = 3, Y } }
const N: usize = Kind::Count as usize;
fn n<const M: usize>() -> i32 { M as i32 }
enum W { A = 1 << 3, B, #[allow(unused)] C = -1 }
struct T { v: [u8; Kind::Count as usize] }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let t = T { v: [7; Kind::Count as usize] };
    p(t.v.len() as i32); p([0u8; N].len() as i32); p([0u8; a::E::Y as usize].len() as i32); p(n::<{ Kind::B as usize + 4 }>());
    p([0u8; W::B as usize].len() as i32); p([0u8; (W::C as i8 as u8 as usize) - 252].len() as i32);
    0
}
