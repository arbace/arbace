// b121 (rust-front-diff-3-1223; rustc's output): a type of a reserved name and its impls, the clone of a tuple, an array and a function item
// through their references (is_trivially_pure_clone_copy: a copy), a function made a pointer out of a local
// expect: ready
// expect: prints 5 6 7|1 2 3|3 4|5 8 10|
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
trait Get { fn get(&self) -> i32; const K: i32; }
struct r#struct { r#type: i32 }
impl Get for r#struct { fn get(&self) -> i32 { self.r#type } const K: i32 = 6; }
impl r#struct { fn r#fn(&self) -> i32 { self.r#type + 2 } }
enum r#enum { r#in(r#struct) }
fn show<T: Get>(t: &T) -> i32 { t.get() + T::K - 6 }
fn id3(x: i32) -> i32 { x + 3 }
fn id5(x: i32) -> i32 { x + 5 }
fn either(b: bool) -> fn(i32) -> i32 { let f = if b { id3 } else { id5 }; f }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(argc: i32, _argv: *mut *mut i8) -> i32 {
    let s = r#enum::r#in(r#struct { r#type: argc + 4 });
    let r#enum::r#in(q) = &s;
    printf(c"%d %d %d\n".as_ptr() as *mut i8, show(q), r#struct::K, q.r#fn());
    let t = (argc as u8, 2u8);
    let c = (&t).clone();
    let a = [argc as u16 + 2; 3];
    printf(c"%d %d %d\n".as_ptr() as *mut i8, c.0 as i32, c.1 as i32, (&a).clone()[1] as i32);
    let g = (&id3).clone();
    printf(c"%d %d\n".as_ptr() as *mut i8, g(0), (&(argc, 'x', &t)).clone().0 + 3);
    let l = id5;
    let m: fn(i32) -> i32 = l;
    printf(c"%d %d %d\n".as_ptr() as *mut i8, m(0), either(argc == 1)(5), either(argc == 2)(5));
    0
}
