// rust-dup-1222: generic parameters (E0403), parameters (E0415), pattern bindings (E0416) and bindings over a static or a
// constructor (E0530)
#![allow(dead_code, unused_variables, non_upper_case_globals)]
fn g1<T, T>(a: T) {} //~ E0403
struct G2<'a, 'a, T>(&'a T); //~ E0403
enum G3<T, const T: usize> { A([u8; 1], T) } //~ E0403
trait G4<A> { fn m<A>(a: A); type B<A>; } //~ E0403 E0403
struct P<X>(X);
impl<X, X> P<X> {} //~ E0403
impl<X> P<X> { fn n<X>() {} fn o<Y>() {} } //~ E0403
fn p1(a: u8, a: u8) {} //~ E0415
fn p2((a, b): (u8, u8), b: u8) {} //~ E0415
fn p3((c, c): (u8, u8)) {} //~ E0415
trait Q { fn m(a: u8, a: u8); fn n(a: u8, a: u8) {} } //~ E0415
static stat: u8 = 3;
struct Tup(u8);
struct Unit;
const con: u8 = 2;
enum V { L(u8, u8), R(u8, u8) }
use V::{L, R};
fn over(stat: u8) {} //~ E0530
fn main() {
    let (x, x) = (1, 2); //~ E0416
    let c = |y: u8, y: u8| 1; //~ E0415
    match V::L(1, 2) { L(a, a) => {} R(..) => {} } //~ E0416
    match V::L(1, 2) { L(a, b) | R(a, b) => {} }
    match (V::L(1, 2), 3) { (L(a, _) | R(a, _), a) => {} } //~ E0416
    match V::L(1, 2) { L(_, a) | R(a, a) => {} } //~ E0416
    if let z @ Some(z) = Some(1) {} //~ E0416
    for (i, i) in [(1, 2)] {} //~ E0416
    let stat = 4; //~ E0530
    let Tup = 5; //~ E0530
    let mut Unit = 6; //~ E0530
    match 3 { ref con => {} } //~ E0530
    macro_rules! two { ($i:ident) => { let ($i, h, h) = (1, 2, 3); } } //~ E0416
    two!(h);
}
