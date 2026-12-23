// b97 (rust-diff-1223; rustc's output): constructors through a type's alias, its arguments written or not: a struct's literal and pattern, an
// enum's variants (were refused: `a struct expression`, `a method call without its callee`)
// expect: ready
// expect: prints 32 41 11 21 38 12 32 22 1 9 7 200 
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
struct S<T, const K: i8> { a: T }
type Al<X> = S<X, 3>;
type Bl = S<u8, 4>;
enum E<T> { A(T), B { x: T }, C }
type El<X> = E<X>;
type Dl = E<u16>;
struct U<T>(T);
type Ul<X> = U<X>;
impl<T, const K: i8> S<T, K> { fn k(&self) -> i64 { K as i64 * 10 + size_of::<T>() as i64 } }
impl<T> E<T> { fn k(&self) -> i64 { size_of::<T>() as i64 + match self { E::A(_) => 10, E::B { .. } => 20, E::C => 30 } } }
impl<T> U<T> { fn k(&self) -> i64 { size_of::<T>() as i64 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(Al::<u16> { a: 1 }.k());
    p(Bl { a: 2 }.k());
    p(El::<u8>::A(1).k());
    p(El::<u8>::B { x: 1 }.k());
    p(El::<u64>::C.k());
    p(Dl::A(1).k());
    p(Dl::C.k());
    p(Dl::B { x: 3 }.k()); let u: U<u8> = U(4);
    p(u.k()); if let Dl::A(z) = Dl::A(9) { p(z as i64); } if let Bl { a } = (Bl { a: 7 }) { p(a as i64); } if let El::<u8>::B { x } = (El::B { x: 200 }) { p(x as i64); }
    0
}
