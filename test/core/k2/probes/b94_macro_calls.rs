// b94 (rust-diff-1223; rustc's output): a macro called twice: its closures, nested functions, types and constants each call's own, and a
// name in its body another item at each call (`helper` of two modules, of two blocks). Resolutions were by span, one for both calls: the
// first's (or the last's) stood for the other's in silence, or a program rustc takes was refused (E0592, E0425)
// expect: ready
// expect: prints 1510 2114 1 2 6103 10204 12 12 111221662 15060510 21080714 8 2 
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
macro_rules! d {
    ($v:expr) => {{
        fn z() -> i64 {
            $v * 2
        }
        let f = |x: i64| x + $v;
        z() + f(0) * 300
    }};
}
macro_rules! call { () => { helper() } } macro_rules! ty { ($v:expr) => {{ let x: V = V($v); x.0 as i64 + size_of::<V>() as i64 * 1000 + V::K + C }}; } macro_rules! pt { ($x:expr) => { match $x { E::A => 1, E::B => 2 } }; }
mod a { pub fn helper() -> i64 { 1 } pub struct V(pub u8); impl V { pub const K: i64 = 100; } pub const C: i64 = 5000; pub enum E { A = 1, B = 2 } pub fn f() -> i64 { call!() } pub fn g() -> i64 { ty!(3) } pub fn h() -> i64 { pt!(E::A) * 10 + pt!(E::B) } }
mod b { pub fn helper() -> i64 { 2 } pub struct V(pub u32); impl V { pub const K: i64 = 200; } pub const C: i64 = 6000; pub enum E { B, A } pub fn f() -> i64 { call!() } pub fn g() -> i64 { ty!(4) } pub fn h() -> i64 { pt!(E::A) * 10 + pt!(E::B) } }
macro_rules! w { () => { helper(1) + K } } fn helper(x: i64) -> i64 { x + 10 } const K: i64 = 100;
fn blk() -> i64 { let a = w!(); let b = { fn helper(x: i64) -> i64 { x + 20 } const K: i64 = 200; w!() }; let c = { const K: i64 = 300; { w!() + { fn helper(x: i64) -> i64 { x + 50 } w!() } } }; a * 1000000 + b * 1000 + c }
macro_rules! e { ($v:expr) => {{ const Q: i64 = $v; fn z() -> i64 { $v * 2 } struct S(i64); impl S { fn m(&self) -> i64 { self.0 + $v } } let f = |x: i64| x * $v; z() + Q * 100 + S(1).m() * 10000 + f(3) * 1000000 }}; }
macro_rules! s { ($t:ty) => { size_of::<$t>() as i64 } }
mod c { pub fn g() -> i64 { s!(u16) } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 {
    p(d!(5));
    p(d!(7));
    p(a::f());
    p(b::f());
    p(a::g());
    p(b::g());
    p(a::h());
    p(b::h());
    p(blk());
    p(e!(5));
    p(e!(7));
    p(s!(u64));
    p(c::g());
    0
}
