// expect: ready
// expect: prints 3 6 4 9 32 1 5 |
// b162 (rust-front-diff-4-1224, rust-silent-1224's W15 and T3): a struct literal whose tail is unsized where it stands, in a body and in a constant
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
struct W<T: ?Sized> { a: u64, t: T }
const C: &W<[i32]> = &W { a: 9, t: [2, 4, 6, 8, 10] };
static S: &W<[u8]> = &W { a: 1, t: [5] };
fn p(x: i32) { unsafe { printf(c"%d ".as_ptr() as *const u8, x); } }
fn len(w: &W<[i32]>) -> i32 { w.t.len() as i32 }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    let w: &W<[i32]> = &W { a: 7, t: [4, 5, 6] };
    p(len(w)); p(w.t[2]); p(C.t[1]); p(C.a as i32); p(core::mem::size_of_val(C) as i32); p(S.t.len() as i32); p(S.t[0]as i32);
    unsafe { printf(c"\n".as_ptr() as *const u8); }
    0
}
