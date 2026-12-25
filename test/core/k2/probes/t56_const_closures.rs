// t56 (rust-ctor-cast-1224): the closures of the constants of generic items, which rustc's collector finds in the constant evaluated at
// the instance's arguments, and pointers to functions within what a static points to. Each check its own exit status; rustc 1.99.1: 0
// expect: status 0
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
struct Tp(i32);
fn dbl(x: i32) -> i32 { x.wrapping_mul(2) }
fn neg(x: i32) -> i32 { x.wrapping_neg() }
struct N<const K: i32>;
impl<const K: i32> N<K> { const C: fn(i32) -> i32 = |x| x * K; }
trait Z { fn z(&self) -> i32; const D: fn(i32) -> i32 = |x| x + 5; }
struct A(i32);
struct B(i32);
impl Z for A { fn z(&self) -> i32 { self.0 } }
impl Z for B { fn z(&self) -> i32 { self.0 * 100 } const D: fn(i32) -> i32 = |x| x + 7; }
struct W<T>(T);
impl<T: Z> W<T> { const F: fn(T) -> i32 = |t| t.z() + 1; const G: fn(T) -> i32 = Self::F; }
fn d<T: Z>(x: i32) -> i32 { (T::D)(x) }
static U: &fn(i32) -> i32 = &(dbl as fn(i32) -> i32);
static S: &[fn(i32) -> i32; 2] = &[dbl, neg];
static T: &(fn(i32) -> Tp, i32) = &(Tp, 5);
struct Op { n: &'static str, f: fn(i32) -> i32 }
static O: &[Op] = &[Op { n: "d", f: dbl }, Op { n: "neg", f: neg }];
static V: &&i32 = &&5;
static A0: i32 = 5;
static X: &&i32 = &&A0;
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    if N::<6>::C(c + 1) != 12 { return 1; }
    if N::<-3>::C(c + 1) != -6 { return 2; }
    if W::<A>::F(A(c + 6)) != 8 { return 3; }
    if W::<B>::G(B(c)) != 101 { return 4; }
    if d::<A>(c) != 6 { return 5; }
    if d::<B>(c) != 8 { return 6; }
    if U(c + 4) != 10 { return 7; }
    if S[0](c + 3) * 10 - S[1](c) != 81 { return 8; }
    if (T.0)(T.1).0 != 5 { return 9; }
    if (O[1].f)(4) + O[1].n.len() as i32 + (O[0].f)(c) != 1 { return 10; }
    if **V + **X != 10 { return 11; }
    0
}
