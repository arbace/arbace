// rust-dup-1222: what the check must leave alone (rustc accepts the file): the namespaces apart, `_` constants, blocks' own
// items, an item over a glob import, hygiene, shadowing, a private constructor's import, cfg'd-out twins
#![feature(decl_macro)]
#![allow(warnings)]
struct A { a: u8 }
fn A() {}
struct B(u8);
mod C {}
fn C() {}
macro_rules! C { () => { 1 } }
macro_rules! C { () => { 2 } }
const _: () = ();
const _: () = ();
use ::core::fmt::Debug as _;
use ::core::fmt::Display as _;
mod a { pub fn f() -> u8 { 1 } pub fn only() {} #[derive(Default)] pub struct Id(u8); pub struct Sup(pub(super) u8); pub struct N; }
mod b { pub fn f() -> u8 { 2 } pub mod N {} }
use a::*;
use b::*;
fn f() -> u8 { 3 }
use a::Id;
fn Id(x: u8) -> u8 { x }
mod g { pub use crate::a::*; pub fn f() {} }
#[cfg(any())]
struct A;
#[cfg(any())]
fn f() {}
#[cfg(not(any()))]
fn twin() {}
#[cfg(any())]
fn twin() {}
macro dm() { fn hidden() {} struct Hidden { x: u8 } }
dm!();
dm!();
fn hidden() {}
macro_rules! field { ($n:ident) => { struct Fl { $n: u8, other: u8 } } }
field!(one);
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash, Debug, Default)]
struct D1 { a: u8 }
#[derive(Clone, Copy, PartialEq, Eq, PartialOrd, Ord, Hash, Debug)]
enum D2 { V(u8), W { a: u8 } }
trait Tr { type m; fn m(a: u8, b: u8); fn n(a: u8, a: u8); }
unsafe extern "C" { fn puts(p: *const u8, p: *const u8) -> i32; }
type Fp = fn(a: u8, a: u8) -> u8;
struct Gn<T>(T);
impl<T> Gn<T> { fn new() { fn inner<T>(t: T) {} struct T; } }
impl Gn<u8> { fn bar() {} }
impl Gn<u16> { fn bar() {} }
enum V { L(u8, u8), R(u8, u8) }
static stat: u8 = 1;
struct stat2 { stat: u8 }
fn takes(f: u8, puts: u8) -> u8 { f + puts }
const K: u8 = 1;
mod core {}
fn main() {
    let x = 1;
    let x = x + 1;
    struct A { b: u8 }
    fn f() -> u8 { 4 }
    { fn f() -> u8 { 5 } struct A; }
    { fn f() -> u8 { 6 } }
    macro_rules! hyg { ($i:ident) => { let (tmp, $i) = (1, 2); } }
    hyg!(tmp);
    macro_rules! pat { ($a:ident, $b:pat) => { match (1, 2) { ($a, $b) => {} } } }
    pat!(k, j);
    match V::L(1, 2) { V::L(a, b) | V::R(b, a) => {} }
    match (Some(1), Some(1)) { (Some(a) | Some(a), Some(b) | Some(b)) => {} _ => {} }
    match 1 { K => {} f => {} }
    let main = 3;
    let c = |x: u8| move |x: u8| x;
    if let Some(x) = Some(1) && let Some(x) = Some(x) {}
    for f in 0..1 { let f = f; }
    let s = stat2 { stat: 1 };
    let stat2 { stat: q } = s;
    assert_eq!(1, 1);
    assert_eq!(1, 1);
    println!("{} {}", 1, 2);
    use a::f as ff;
    use b::f as gg;
    use a::Sup;
}
