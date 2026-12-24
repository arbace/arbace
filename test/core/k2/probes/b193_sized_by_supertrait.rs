// b193_sized_by_supertrait (rust-numbering-1224): a struct's last field of a `?Sized` type that another bound makes Sized (Clone: Sized; a trait of the program's under Copy; an associated type's) may move, one with none (Loose) stays last
// expect: ready
// expect: prints 0 0 4 0 4 0 3 11 |
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: usize) { unsafe { printf(c"%d ".as_ptr() as *const u8, x as i32); } }
trait Deep: Mid {} trait Mid: Copy {} impl Mid for u32 {} impl Deep for u32 {}
trait Loose {} impl Loose for u32 {}
trait Has { type O: ?Sized + Clone; type P: ?Sized + Loose; } impl Has for u8 { type O = u32; type P = u32; }
struct A<T: ?Sized + Clone> { a: u8, t: T }
struct B<T: ?Sized> where T: Deep { a: u8, t: T }
struct C<T: ?Sized + Loose> { a: u8, t: T }
struct D<T: Has> { a: u8, t: T::O }
struct E<T: Has> { a: u8, t: T::P }
struct F<T: Has + ?Sized> where T::P: Default { a: u8, t: T::P }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(core::mem::offset_of!(A<u32>, t)); p(core::mem::offset_of!(B<u32>, t)); p(core::mem::offset_of!(C<u32>, t)); p(core::mem::offset_of!(D<u8>, t)); p(core::mem::offset_of!(E<u8>, t)); p(core::mem::offset_of!(F<u8>, t));
    let (a, c) = (A { a: 1, t: 2u32 }, C { a: 5, t: 6u32 }); p(a.a as usize + a.t as usize); p(c.a as usize + c.t as usize);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
