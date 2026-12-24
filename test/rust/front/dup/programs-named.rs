//# named-derives
// a derive's item, in a block, in a closure and in a function, beside hand-written impls
trait T { fn t(&self) {} }
#[derive(Debug, Clone)] pub struct Top(u8);
impl T for Top {}
fn main() {
    { #[derive(Debug)] struct A(u8); impl T for A {} println!("{:?}", A(1)); }
    { struct B(u8); impl T for B {} #[derive(Debug)]
      #[repr(C)] struct A(u16); impl T for A {} println!("{:?}", A(1)); B(1).t(); let c = |x: u8| { #[derive(Debug)] struct I(u8); impl T for I {} println!("{:?}", I(x)); }; c(1); }
    fn g() { struct G; impl T for G {} #[derive(Debug, PartialEq)] enum H { P } impl T for H {} println!("{:?}", H::P == H::P); }
    g(); println!("{:?}", Top(1).clone()); Top(1).t();
}
//@ 2:1 T
//@ 2:11 T::t
//@ 4:1 {impl#0}
//@ 5:1 main
//@ 6:38 main::{impl#0}
//@ 7:7 main::B
//@ 7:21 main::{impl#1}
//@ 8:33 main::{impl#2}
//@ 8:91 main::{closure#0}
//@ 8:132 main::{closure#0}::{impl#0}
//@ 9:5 main::g
//@ 9:14 main::g::G
//@ 9:24 main::g::{impl#0}
//@ 9:81 main::g::{impl#1}
//@ 3:25 Top
//@ 3:10 {impl#1}
//@ 3:10 {impl#1}::fmt
//@ 3:17 {impl#2}
//@ 3:17 {impl#2}::clone
//@ 6:24 main::A
//@ 6:16 main::{impl#3}
//@ 6:16 main::{impl#3}::fmt
//@ 8:18 main::A#1
//@ 7:46 main::{impl#4}
//@ 7:46 main::{impl#4}::fmt
//@ 8:118 main::{closure#0}::I
//@ 8:110 main::{closure#0}::{impl#1}
//@ 8:110 main::{closure#0}::{impl#1}::fmt
//@ 9:68 main::g::H
//@ 9:49 main::g::{impl#2}
//@ 9:49 main::g::{impl#2}::fmt
//@ 9:56 main::g::{impl#3}
//@ 9:56 main::g::{impl#4}
//@ 9:56 main::g::{impl#4}::eq
//# named-closures
// closures in the text, in macros' outputs, in a macro expanded twice and in one within another
macro_rules! tw { ($a:expr, $b:expr) => { { let f = |x: i32| x + $a; f(1) + (|y: i32| y * $b)(2) } } }
macro_rules! nest { ($a:expr) => { tw!($a, (|| 7)()) + (|| $a)() } }
fn main() {
    let a = || 1;
    let b = tw!(2, 3);
    let c = |z: i32| z + tw!(4, 5);
    let d = nest!((|| 6)());
    println!("{} {}", (|| 8)(), a());
    let v = vec![(|| 9)(), tw!(10, 11)];
    let e = || 12;
    assert!((|| true)(), "{}", (|| 13)());
    let _ = (b, c(1), d, v, e());
}
//@ 4:1 main
//@ 5:13 main::{closure#0}
//@ 7:13 main::{closure#1}
//@ 11:13 main::{closure#2}
//@ 2:53 main::{closure#3}
//@ 2:78 main::{closure#4}
//@ 2:53 main::{closure#1}::{closure#0}
//@ 2:78 main::{closure#1}::{closure#1}
//@ 3:57 main::{closure#5}
//@ 8:20 main::{closure#5}::{closure#0}
//@ 2:53 main::{closure#6}
//@ 8:20 main::{closure#6}::{closure#0}
//@ 2:78 main::{closure#7}
//@ 3:45 main::{closure#7}::{closure#0}
//@ 9:24 main::{closure#8}
//@ 10:19 main::{closure#9}
//@ 2:53 main::{closure#10}
//@ 2:78 main::{closure#11}
//@ 12:14 main::{closure#12}
//@ 12:33 main::{closure#13}
//# named-macro-items
// items a macro makes in a function
trait T { fn t(&self) -> i32; }
macro_rules! mk { ($n:ident, $v:expr) => { struct $n; impl T for $n { fn t(&self) -> i32 { $v } } } }
macro_rules! mkd { ($n:ident) => { #[derive(Debug, Clone)] struct $n(u8); impl T for $n { fn t(&self) -> i32 { 3 } } } }
macro_rules! fx { ($v:expr) => { { fn h() -> i32 { $v } h() } } }
fn main() {
    mk!(A, 1);
    struct B; impl T for B { fn t(&self) -> i32 { 2 } }
    mkd!(C);
    #[derive(Debug)] struct D(u8);
    impl T for D { fn t(&self) -> i32 { 4 } }
    mk!(E, 5);
    let x = fx!(6) + fx!(7);
    fn h() -> i32 { 8 }
    impl T for u8 { fn t(&self) -> i32 { 9 } }
    println!("{} {:?} {:?} {}", A.t() + B.t() + E.t() + h() + 1u8.t(), C(1).clone(), D(2), x);
}
//@ 2:1 T
//@ 2:11 T::t
//@ 6:1 main
//@ 8:5 main::B
//@ 8:15 main::{impl#0}
//@ 8:30 main::{impl#0}::t
//@ 11:5 main::{impl#1}
//@ 11:20 main::{impl#1}::t
//@ 14:5 main::h
//@ 15:5 main::{impl#2}
//@ 15:21 main::{impl#2}::t
//@ 3:44 main::A
//@ 3:55 main::{impl#3}
//@ 3:71 main::{impl#3}::t
//@ 4:75 main::{impl#4}
//@ 4:91 main::{impl#4}::t
//@ 4:60 main::C
//@ 4:45 main::{impl#5}
//@ 4:45 main::{impl#5}::fmt
//@ 4:52 main::{impl#6}
//@ 4:52 main::{impl#6}::clone
//@ 10:22 main::D
//@ 10:14 main::{impl#7}
//@ 10:14 main::{impl#7}::fmt
//@ 3:44 main::E
//@ 3:55 main::{impl#8}
//@ 3:71 main::{impl#8}::t
//@ 5:36 main::h#1
//@ 5:36 main::h#2
//# named-crate-macros
// items and impls macros make in the crate and in a module
#![allow(dead_code)]
trait T { fn t(&self) -> i32 { 0 } }
macro_rules! mk { ($n:ident) => { #[derive(Debug)] pub struct $n; impl T for $n {} } }
macro_rules! im { ($($n:ty)*) => { $(impl T for $n {})* } }
im!(u8 u16);
impl T for u32 {}
mk!(A);
#[derive(Clone, Copy, PartialEq, Eq, Hash, Default, Debug, PartialOrd, Ord)] struct B(u8);
impl T for B {}
im!(i8 i16);
mod m { use super::T; #[derive(Debug)] pub struct C; impl T for C {} macro_rules! mk3 { () => { impl T for u64 {} } } mk3!(); impl T for i64 {} }
#[macro_use] mod q { macro_rules! mk4 { () => { impl T for u128 {} fn four() -> i32 { 4 } } } }
mk4!();
impl T for i128 {}
fn main() { println!("{:?} {:?} {:?} {}", A, B(1), m::C, four()); }
//@ 3:1 T
//@ 3:11 T::t
//@ 7:1 {impl#0}
//@ 10:1 {impl#1}
//@ 12:1 m
//@ 12:54 m::{impl#0}
//@ 12:127 m::{impl#1}
//@ 13:14 q
//@ 15:1 {impl#2}
//@ 16:1 main
//@ 5:38 {impl#3}
//@ 5:38 {impl#4}
//@ 4:67 {impl#5}
//@ 4:52 A
//@ 4:44 {impl#6}
//@ 4:44 {impl#6}::fmt
//@ 9:78 B
//@ 9:10 {impl#7}
//@ 9:10 {impl#8}
//@ 9:10 {impl#8}::clone
//@ 9:17 {impl#9}
//@ 9:23 {impl#10}
//@ 9:23 {impl#11}
//@ 9:23 {impl#11}::eq
//@ 9:34 {impl#12}
//@ 9:34 {impl#12}::assert_fields_are_eq
//@ 9:38 {impl#13}
//@ 9:38 {impl#13}::hash
//@ 9:44 {impl#14}
//@ 9:44 {impl#14}::default
//@ 9:53 {impl#15}
//@ 9:53 {impl#15}::fmt
//@ 9:60 {impl#16}
//@ 9:60 {impl#16}::partial_cmp
//@ 9:72 {impl#17}
//@ 9:72 {impl#17}::cmp
//@ 5:38 {impl#18}
//@ 5:38 {impl#19}
//@ 12:40 m::C
//@ 12:32 m::{impl#2}
//@ 12:32 m::{impl#2}::fmt
//@ 12:97 m::{impl#3}
//@ 13:49 {impl#20}
//@ 13:68 four
//# named-constants
// inline consts among array lengths, repeat counts and const arguments, which count
#![allow(dead_code)]
struct N<const K: usize>;
macro_rules! arr { ($n:expr) => { [0u8; $n] } }
const fn one() -> usize { 1 }
#[repr(u8)] enum E { A = 1 + 1, B(u8) = 3, C { x: [u8; 2 + 1] } = 4 }
impl E { fn z() {} }
fn f(_: [u8; 1 + 1]) -> [u8; 2 + 2] { [0; 2 + 2] }
#[repr(u8)] enum F { A = 1 }
fn main() {
    let a = [0u8; 1 + 2];
    let b = const { 5 };
    let c = arr!(1 + 3);
    let d = const { let f = one; f() };
    let e: N<{ 1 + 4 }> = N;
    let g = || { let q = [1u8; 1 + 5]; q.len() + const { 8 } };
    let h = [const { 9 }; 2];
    let lit = [0u8; 3];
    let lk = N::<6>;
    let w = const { arr!(1 + 7).len() + const { 2 } };
    println!("{} {:?}", const { 10 }, [0u8; 1 + 8]);
    let _ = (a, b, c, d, e, g(), h, w, f([0; 2]), lit, lk);
}
#[repr(i32)] enum G { A(u8) = { 1 + 1 }, B = { 3 } }
//@ 3:1 N
//@ 5:1 one
//@ 6:13 E
//@ 7:1 {impl#0}
//@ 7:10 {impl#0}::z
//@ 8:1 f
//@ 9:13 F
//@ 10:1 main
//@ 12:13 main::{constant#1}
//@ 14:13 main::{constant#2}
//@ 16:13 main::{closure#0}
//@ 16:50 main::{closure#0}::{constant#1}
//@ 17:14 main::{constant#4}
//@ 20:13 main::{constant#8}
//@ 20:41 main::{constant#8}::{constant#0}
//@ 24:14 G
//@ 21:25 main::{constant#11}
//# named-attributes
// several derive attributes, a tool's attribute, cfg_attr, a derive in a string
#![allow(dead_code)]
trait T { fn t(&self) {} }
fn main() {
    #[derive(Debug)] #[derive(Clone)] struct A(u8);
    impl T for A {}
    #[derive(Debug)] #[allow(unused)] #[derive(Clone, Copy)] #[repr(C)] struct B(u8);
    impl T for B {}
    #[cfg_attr(all(), derive(Debug))] struct C(u8);
    impl T for C {}
    #[cfg_attr(any(), derive(Debug))] struct D(u8);
    impl T for D {}
    let s = "// #[derive(Debug)]"; struct E(u8);
    impl T for E {}
    #[rustfmt::skip] struct F(u8);
    impl T for F {}
    #[rustfmt::skip] #[derive(Debug)] struct G(u8);
    impl T for G {}
    #[derive(Debug)] #[rustfmt::skip] struct H(u8);
    impl T for H {}
    #[derive()] struct I(u8);
    impl T for I {}
    println!("{:?}{:?}{:?}{:?}{:?}{}", A(1).clone(), B(1), C(1), G(1), H(1), s);
}
#[rustfmt::skip] impl T for u8 {}
impl T for u16 {}
//@ 3:1 T
//@ 3:11 T::t
//@ 4:1 main
//@ 6:5 main::{impl#0}
//@ 8:5 main::{impl#1}
//@ 10:5 main::{impl#2}
//@ 11:39 main::D
//@ 12:5 main::{impl#3}
//@ 13:36 main::E
//@ 14:5 main::{impl#4}
//@ 16:5 main::{impl#5}
//@ 18:5 main::{impl#6}
//@ 20:5 main::{impl#7}
//@ 22:5 main::{impl#8}
//@ 26:1 {impl#0}
//@ 5:14 main::{impl#9}
//@ 5:14 main::{impl#9}::fmt
//@ 5:39 main::A
//@ 5:31 main::{impl#10}
//@ 5:31 main::{impl#10}::clone
//@ 7:14 main::{impl#11}
//@ 7:14 main::{impl#11}::fmt
//@ 7:73 main::B
//@ 7:48 main::{impl#12}
//@ 7:48 main::{impl#13}
//@ 7:48 main::{impl#13}::clone
//@ 7:55 main::{impl#14}
//@ 9:39 main::C
//@ 9:30 main::{impl#15}
//@ 9:30 main::{impl#15}::fmt
//@ 15:22 main::F
//@ 17:39 main::G
//@ 17:31 main::{impl#16}
//@ 17:31 main::{impl#16}::fmt
//@ 19:14 main::{impl#17}
//@ 19:14 main::{impl#17}::fmt
//@ 19:39 main::H
//@ 21:17 main::I
//@ 25:18 {impl#1}
//# named-again
// one name in several blocks, some of them macros'
#![allow(dead_code)]
macro_rules! k { ($v:expr) => { { #[derive(Debug)] struct S(i32); println!("{:?}", S($v)); fn u() -> i32 { $v } u() } } }
fn main() {
    let a = { #[derive(Debug)] struct S(i32); println!("{:?}", S(1)); 1 };
    let b = { struct S(i32); S(2).0 };
    let c = k!(3);
    let d = { fn u() -> i32 { 4 } enum S { X } let _ = S::X; u() };
    let e = k!(5);
    let f = || { #[derive(Debug, Clone)] struct S(i32); let g = |x: i32| k!(6) + x; println!("{:?}", S(7).clone()); g(1) };
    fn in1() -> i32 { #[derive(Debug, PartialEq)] enum S { P } fn in2() -> i32 { #[derive(Debug)] struct S; println!("{:?}", S); 8 } println!("{:?}", S::P); in2() }
    println!("{}", a + b + c + d + e + f() + in1());
}
//@ 4:1 main
//@ 6:15 main::S
//@ 8:15 main::u
//@ 8:35 main::S#1
//@ 10:13 main::{closure#0}
//@ 10:65 main::{closure#0}::{closure#0}
//@ 11:5 main::in1
//@ 11:64 main::in1::in2
//@ 5:32 main::S#2
//@ 5:24 main::{impl#0}
//@ 5:24 main::{impl#0}::fmt
//@ 3:92 main::u#1
//@ 3:52 main::S#3
//@ 3:44 main::{impl#1}
//@ 3:44 main::{impl#1}::fmt
//@ 3:92 main::u#2
//@ 3:52 main::S#4
//@ 3:44 main::{impl#2}
//@ 3:44 main::{impl#2}::fmt
//@ 10:42 main::{closure#0}::S
//@ 10:27 main::{closure#0}::{impl#0}
//@ 10:27 main::{closure#0}::{impl#0}::fmt
//@ 10:34 main::{closure#0}::{impl#1}
//@ 10:34 main::{closure#0}::{impl#1}::clone
//@ 3:92 main::{closure#0}::{closure#0}::u
//@ 3:52 main::{closure#0}::{closure#0}::S
//@ 3:44 main::{closure#0}::{closure#0}::{impl#0}
//@ 3:44 main::{closure#0}::{closure#0}::{impl#0}::fmt
//@ 11:51 main::in1::S
//@ 11:32 main::in1::{impl#0}
//@ 11:32 main::in1::{impl#0}::fmt
//@ 11:39 main::in1::{impl#1}
//@ 11:39 main::in1::{impl#2}
//@ 11:39 main::in1::{impl#2}::eq
//@ 11:99 main::in1::in2::S
//@ 11:91 main::in1::in2::{impl#0}
//@ 11:91 main::in1::in2::{impl#0}::fmt
//# named-methods
// methods and trait methods a macro makes, items and closures in methods, consts and statics
#![allow(dead_code)]
struct A;
macro_rules! meth { ($n:ident, $v:expr) => { fn $n(&self) -> i32 { let f = || $v; f() } } }
impl A { fn a(&self) -> i32 { (|| 1)() } meth!(b, 2); fn c(&self) -> i32 { #[derive(Debug)] struct Q(i32); println!("{:?}", Q(1)); (|| 3)() } meth!(d, 4); }
trait T { fn x(&self) -> i32 { impl T for u8 {} let f = || 5; f() } meth!(y, 6); }
impl T for A {}
const C: fn() -> i32 = || 7;
static S: fn() -> i32 = || { struct Q; impl Q { fn z() -> i32 { 8 } } Q::z() };
const _: () = { impl T for u16 {} };
const _: () = { #[derive(Debug)] struct Z; impl T for Z {} };
const _: () = { impl T for u32 {} };
fn main() { println!("{}", A.a() + A.b() + A.c() + A.d() + A.x() + A.y() + C() + S() + 1u8.x() + 1u16.x() + 1u32.y()); }
//@ 3:1 A
//@ 5:1 {impl#0}
//@ 5:10 {impl#0}::a
//@ 5:32 {impl#0}::a::{closure#0}
//@ 5:55 {impl#0}::c
//@ 5:133 {impl#0}::c::{closure#0}
//@ 6:1 T
//@ 6:11 T::x
//@ 6:32 T::x::{impl#0}
//@ 6:57 T::x::{closure#0}
//@ 7:1 {impl#1}
//@ 8:1 C
//@ 8:24 C::{closure#0}
//@ 9:1 S
//@ 9:25 S::{closure#0}
//@ 9:30 S::{closure#0}::Q
//@ 9:40 S::{closure#0}::{impl#0}
//@ 9:49 S::{closure#0}::{impl#0}::z
//@ 10:1 _
//@ 10:17 _::{impl#0}
//@ 11:1 _#1
//@ 11:44 _#1::{impl#0}
//@ 12:1 _#2
//@ 12:17 _#2::{impl#0}
//@ 13:1 main
//@ 4:46 {impl#0}::b
//@ 4:76 {impl#0}::b::{closure#0}
//@ 5:93 {impl#0}::c::Q
//@ 5:85 {impl#0}::c::{impl#0}
//@ 5:85 {impl#0}::c::{impl#0}::fmt
//@ 4:46 {impl#0}::d
//@ 4:76 {impl#0}::d::{closure#0}
//@ 4:46 T::y
//@ 4:76 T::y::{closure#0}
//@ 11:34 _#1::Z
//@ 11:26 _#1::{impl#1}
//@ 11:26 _#1::{impl#1}::fmt
//# named-places
// a macro in a type's, a pattern's and an expression's place; blocks and items handed to a macro
#![allow(dead_code)]
macro_rules! ty { () => { [u8; 1 + 1] } }
macro_rules! pat { () => { 0 | 1 } }
macro_rules! id { ($($t:tt)*) => { $($t)* } }
macro_rules! blk { ($b:block) => { $b } }
macro_rules! ex { ($e:expr) => { $e } }
fn it(n: i32) -> impl Iterator<Item = i32> { (0..n).map(|x| x + 1) }
fn main() {
    let a: ty!() = [0; 2];
    let m = match 1 { pat!() => (|| 1)(), _ => (|| 2)() };
    id! { fn p() -> i32 { 3 } #[derive(Debug)] struct P; }
    fn q() -> i32 { 4 }
    let b = blk!({ fn p() -> i32 { 5 } let f = || 6; p() + f() });
    let c = ex!({ #[derive(Debug)] struct P(i32); println!("{:?}", P(7)); (|| 7)() });
    let d = id!((|| 8)());
    let e = (|| 9)();
    println!("{:?} {} {}", P, it(3).map(|x| x * 2).sum::<i32>(), a.len() as i32 + m + p() + q() + b + c + d + e);
}
//@ 8:1 it
//@ 8:57 it::{closure#0}
//@ 9:1 main
//@ 11:34 main::{closure#0}
//@ 11:49 main::{closure#1}
//@ 13:5 main::q
//@ 17:14 main::{closure#2}
//@ 12:11 main::p
//@ 12:48 main::P
//@ 12:40 main::{impl#0}
//@ 12:40 main::{impl#0}::fmt
//@ 14:20 main::p#1
//@ 14:48 main::{closure#3}
//@ 15:76 main::{closure#4}
//@ 15:36 main::P#1
//@ 15:28 main::{impl#1}
//@ 15:28 main::{impl#1}::fmt
//@ 16:18 main::{closure#5}
//@ 18:41 main::{closure#6}
//# named-all-derives
// every derive of std's, and which impls each makes
#![allow(dead_code)]
trait T { fn t(&self) {} }
fn main() {
    #[derive(Clone, Copy, PartialEq, Eq, Hash, Default, Debug, PartialOrd, Ord)] struct A(u8);
    impl T for A {}
    #[derive(Default, Debug, Copy, Clone)] enum B { #[default] X, Y }
    impl T for B {}
    #[derive(PartialOrd, PartialEq)] struct C<X>(X);
    impl<X> T for C<X> {}
    #[derive(Eq, PartialEq, Clone)] struct D;
    impl T for D {}
    println!("{:?} {:?} {} {}", A::default(), B::default(), C(1) < C(2), D.clone() == D);
}
//@ 3:1 T
//@ 3:11 T::t
//@ 4:1 main
//@ 6:5 main::{impl#0}
//@ 8:5 main::{impl#1}
//@ 10:5 main::{impl#2}
//@ 12:5 main::{impl#3}
//@ 5:82 main::A
//@ 5:14 main::{impl#4}
//@ 5:14 main::{impl#5}
//@ 5:14 main::{impl#5}::clone
//@ 5:21 main::{impl#6}
//@ 5:27 main::{impl#7}
//@ 5:27 main::{impl#8}
//@ 5:27 main::{impl#8}::eq
//@ 5:38 main::{impl#9}
//@ 5:38 main::{impl#9}::assert_fields_are_eq
//@ 5:42 main::{impl#10}
//@ 5:42 main::{impl#10}::hash
//@ 5:48 main::{impl#11}
//@ 5:48 main::{impl#11}::default
//@ 5:57 main::{impl#12}
//@ 5:57 main::{impl#12}::fmt
//@ 5:64 main::{impl#13}
//@ 5:64 main::{impl#13}::partial_cmp
//@ 5:76 main::{impl#14}
//@ 5:76 main::{impl#14}::cmp
//@ 7:44 main::B
//@ 7:14 main::{impl#15}
//@ 7:14 main::{impl#15}::default
//@ 7:23 main::{impl#16}
//@ 7:23 main::{impl#16}::fmt
//@ 7:30 main::{impl#17}
//@ 7:36 main::{impl#18}
//@ 7:36 main::{impl#19}
//@ 7:36 main::{impl#19}::clone
//@ 9:38 main::C
//@ 9:14 main::{impl#20}
//@ 9:14 main::{impl#20}::partial_cmp
//@ 9:26 main::{impl#21}
//@ 9:26 main::{impl#22}
//@ 9:26 main::{impl#22}::eq
//@ 11:37 main::D
//@ 11:14 main::{impl#23}
//@ 11:14 main::{impl#23}::assert_fields_are_eq
//@ 11:18 main::{impl#24}
//@ 11:18 main::{impl#25}
//@ 11:18 main::{impl#25}::eq
//@ 11:29 main::{impl#26}
//@ 11:29 main::{impl#26}::clone
//# named-std-macros
// closures and items in std's macros' arguments, thread_local's
#![allow(dead_code)]
use std::cell::{Cell, RefCell};
trait T { fn t(&self) -> i32 { 0 } }
macro_rules! imp { ($($n:ident $v:expr;)*) => { $(#[derive(Debug, Clone, PartialEq)] struct $n(i32); impl T for $n { fn t(&self) -> i32 { (|| $v)() } })* } }
thread_local! { static A: Cell<i32> = const { Cell::new(1) }; static B: RefCell<Vec<i32>> = RefCell::new(vec![2]); }
fn main() {
    thread_local!(static C: Cell<i32> = Cell::new((|| 3)()));
    imp! { P 1; Q 2; }
    let v: Vec<i32> = vec![1, 2, 3];
    assert_eq!((|| 1)(), v.iter().map(|x| x * 1).filter(|x| *x == 1).count() as i32, "{}", (|| 2)());
    let ok = matches!(v.iter().position(|x| *x == 2), Some(n) if (|| n == 1)());
    let s = format!("{}{:?}", v.iter().map(|x| format!("{}", (|| x + 1)())).collect::<String>(), P(1).clone());
    let r = v.iter().fold(0, |a, b| { #[derive(Clone, Copy)] struct W(i32); impl T for W { fn t(&self) -> i32 { self.0 } } a + W(*b).t() });
    if !ok { panic!("{}", (|| 4)()) } else if v.len() > 9 { unreachable!("{}", (|| 5)()) }
    let w = (|| 6)() + P(1).t() + Q(1).t();
    println!("{s} {r} {w} {} {} {}", A.with(|a| a.get()), B.with(|b| b.borrow().len()), C.with(|c| c.get()));
    debug_assert!((|| true)()); let _ = dbg!((|| 7)());
}
//@ 4:1 T
//@ 4:11 T::t
//@ 7:1 main
//@ 14:30 main::{closure#0}
//@ 14:77 main::{closure#0}::{impl#0}
//@ 14:92 main::{closure#0}::{impl#0}::t
//@ 16:14 main::{closure#1}
//@ - A
//@ - A::__RUST_STD_INTERNAL_INIT
//@ - A::{constant#0}
//@ - A::{constant#0}::{closure#0}
//@ - A::{constant#0}::{closure#0}::__RUST_STD_INTERNAL_VAL
//@ - A::{constant#0}::{closure#1}
//@ - A::{constant#0}::{closure#1}::__RUST_STD_INTERNAL_VAL
//@ - B
//@ - B::__rust_std_internal_init_fn
//@ - B::{constant#0}
//@ - B::{constant#0}::{closure#0}
//@ - B::{constant#0}::{closure#0}::__RUST_STD_INTERNAL_VAL
//@ - B::{constant#0}::{closure#1}
//@ - B::{constant#0}::{closure#1}::__RUST_STD_INTERNAL_VAL
//@ - main::C
//@ - main::C::__rust_std_internal_init_fn
//@ 8:52 main::C::__rust_std_internal_init_fn::{closure#0}
//@ - main::C::{constant#0}
//@ - main::C::{constant#0}::{closure#0}
//@ - main::C::{constant#0}::{closure#0}::__RUST_STD_INTERNAL_VAL
//@ - main::C::{constant#0}::{closure#1}
//@ - main::C::{constant#0}::{closure#1}::__RUST_STD_INTERNAL_VAL
//@ 5:102 main::{impl#0}
//@ 5:118 main::{impl#0}::t
//@ 5:140 main::{impl#0}::t::{closure#0}
//@ 5:102 main::{impl#1}
//@ 5:118 main::{impl#1}::t
//@ 5:140 main::{impl#1}::t::{closure#0}
//@ 5:86 main::P
//@ 5:60 main::{impl#2}
//@ 5:60 main::{impl#2}::fmt
//@ 5:67 main::{impl#3}
//@ 5:67 main::{impl#3}::clone
//@ 5:74 main::{impl#4}
//@ 5:74 main::{impl#5}
//@ 5:74 main::{impl#5}::eq
//@ 5:86 main::Q
//@ 5:60 main::{impl#6}
//@ 5:60 main::{impl#6}::fmt
//@ 5:67 main::{impl#7}
//@ 5:67 main::{impl#7}::clone
//@ 5:74 main::{impl#8}
//@ 5:74 main::{impl#9}
//@ 5:74 main::{impl#9}::eq
//@ 11:17 main::{closure#2}
//@ 11:39 main::{closure#3}
//@ 11:57 main::{closure#4}
//@ 11:93 main::{closure#5}
//@ 12:41 main::{closure#6}
//@ 12:67 main::{closure#7}
//@ 13:44 main::{closure#8}
//@ 13:63 main::{closure#8}::{closure#0}
//@ 14:62 main::{closure#0}::W
//@ 14:48 main::{closure#0}::{impl#1}
//@ 14:48 main::{closure#0}::{impl#2}
//@ 14:48 main::{closure#0}::{impl#2}::clone
//@ 14:55 main::{closure#0}::{impl#3}
//@ 15:28 main::{closure#9}
//@ 15:81 main::{closure#10}
//@ 17:45 main::{closure#11}
//@ 17:66 main::{closure#12}
//@ 17:96 main::{closure#13}
//@ 18:20 main::{closure#14}
//@ 18:47 main::{closure#15}
//# named-inner-macros
// a macro that defines a macro, modules, guards, closures handed on
#![allow(dead_code)]
macro_rules! outer { ($n:ident) => {
    macro_rules! inner { ($v:expr) => { { #[derive(Debug)] struct $n(i32); println!("{:?}", $n($v)); fn g() -> i32 { $v } g() } } }
    #[derive(Debug, Default)] struct $n { a: u8 }
    impl $n { fn new() -> $n { let f = |a| $n { a }; f(1) } }
} }
mod m { #[derive(Debug, Clone)] pub struct X; pub mod n { #[derive(Debug)] pub struct X; impl X { pub fn a(&self) -> i32 { (|| 1)() } } } impl X { pub fn a(&self) -> i32 { (|| 2)() } } }
fn ge<U: Fn() -> i32>(u: U) -> i32 { u() }
struct S;
impl S { fn go(&self) -> i32 { outer!(Y); println!("{:?}", Y::new()); inner!(3) + inner!(4) + { struct Y; impl Y { fn z(&self) -> i32 { 5 } } Y.z() } } }
fn main() {
    #[rustfmt::skip] fn h() -> i32 { struct K; impl K { fn k(&self) -> i32 { (|| 6)() } } K.k() }
    fn k() -> i32 { 7 }
    macro_rules! k { () => { ge(|| 8) + k() } }
    #[allow(unused)] let a = k!() + ge(|| 9) + k!();
    let b = match (|| a)() { x if x == k!() => ge(|| 10), 30..=99 => { #[derive(Debug, PartialEq, Eq)] enum E { A = 1, B = 1 + 1 } println!("{:?}", E::B); ge(|| 11) } _ => k!() };
    let c = [k!(), ge(|| 12), k!()][ge(|| 1) as usize];
    println!("{} {} {} {:?} {:?} {}", h(), a, b + c, m::X.clone(), m::n::X, m::X.a() + m::n::X.a() + S.go());
    let t = (ge(move || c), k!(), if k!() > 3 { ge(|| 13) } else { 0 });
    while ge(|| 14) < k!() { break; }
    for i in 0..ge(|| 2) { println!("{}", ge(move || i) + t.0 + t.1 + t.2); }
}
//@ 8:1 m
//@ 8:47 m::n
//@ 8:90 m::n::{impl#0}
//@ 8:99 m::n::{impl#0}::a
//@ 8:125 m::n::{impl#0}::a::{closure#0}
//@ 8:139 m::{impl#0}
//@ 8:148 m::{impl#0}::a
//@ 8:174 m::{impl#0}::a::{closure#0}
//@ 9:1 ge
//@ 10:1 S
//@ 11:1 {impl#0}
//@ 11:10 {impl#0}::go
//@ 11:97 {impl#0}::go::Y
//@ 11:107 {impl#0}::go::{impl#0}
//@ 11:116 {impl#0}::go::{impl#0}::z
//@ 12:1 main
//@ 14:5 main::k
//@ 16:40 main::{closure#0}
//@ 17:20 main::{closure#1}
//@ 17:51 main::{closure#2}
//@ 17:159 main::{closure#3}
//@ 18:23 main::{closure#4}
//@ 18:40 main::{closure#5}
//@ 20:17 main::{closure#6}
//@ 20:52 main::{closure#7}
//@ 21:14 main::{closure#8}
//@ 22:20 main::{closure#9}
//@ 8:33 m::X
//@ 8:18 m::{impl#1}
//@ 8:18 m::{impl#1}::fmt
//@ 8:25 m::{impl#2}
//@ 8:25 m::{impl#2}::clone
//@ 8:76 m::n::X
//@ 8:68 m::n::{impl#1}
//@ 8:68 m::n::{impl#1}::fmt
//@ 6:5 {impl#0}::go::{impl#1}
//@ 6:15 {impl#0}::go::{impl#1}::new
//@ 6:40 {impl#0}::go::{impl#1}::new::{closure#0}
//@ 5:31 {impl#0}::go::Y#1
//@ 5:14 {impl#0}::go::{impl#2}
//@ 5:14 {impl#0}::go::{impl#2}::fmt
//@ 5:21 {impl#0}::go::{impl#3}
//@ 5:21 {impl#0}::go::{impl#3}::default
//@ 4:102 {impl#0}::go::g
//@ 4:60 {impl#0}::go::Y#2
//@ 4:52 {impl#0}::go::{impl#4}
//@ 4:52 {impl#0}::go::{impl#4}::fmt
//@ 4:102 {impl#0}::go::g#1
//@ 4:60 {impl#0}::go::Y#3
//@ 4:52 {impl#0}::go::{impl#5}
//@ 4:52 {impl#0}::go::{impl#5}::fmt
//@ 13:22 main::h
//@ 13:38 main::h::K
//@ 13:48 main::h::{impl#0}
//@ 13:57 main::h::{impl#0}::k
//@ 13:79 main::h::{impl#0}::k::{closure#0}
//@ 15:33 main::{closure#10}
//@ 15:33 main::{closure#11}
//@ 15:33 main::{closure#12}
//@ 17:104 main::E
//@ 17:81 main::{impl#0}
//@ 17:81 main::{impl#0}::fmt
//@ 17:88 main::{impl#1}
//@ 17:88 main::{impl#2}
//@ 17:88 main::{impl#2}::eq
//@ 17:99 main::{impl#3}
//@ 17:99 main::{impl#3}::assert_fields_are_eq
//@ 15:33 main::{closure#13}
//@ 15:33 main::{closure#14}
//@ 15:33 main::{closure#15}
//@ 15:33 main::{closure#16}
//@ 15:33 main::{closure#17}
//@ 15:33 main::{closure#18}
//@ 22:46 main::{closure#19}
//# named-later-macro
// a macro called by its path before its definition
#![allow(dead_code)]
trait T { fn t(&self) {} }
mod a { crate::later!(A1); impl super::T for u8 {} }
impl T for u16 {}
#[derive(Debug)] struct Z;
#[macro_export] macro_rules! later { ($n:ident) => { #[derive(Debug)] pub struct $n; impl $crate::T for $n {} } }
impl T for u32 {}
fn main() { println!("{:?} {:?}", a::A1, Z); }
//@ 3:1 T
//@ 3:11 T::t
//@ 4:1 a
//@ 4:28 a::{impl#0}
//@ 5:1 {impl#0}
//@ 8:1 {impl#1}
//@ 9:1 main
//@ 7:86 a::{impl#1}
//@ 7:71 a::A1
//@ 7:63 a::{impl#2}
//@ 7:63 a::{impl#2}::fmt
//@ 6:18 Z
//@ 6:10 {impl#2}
//@ 6:10 {impl#2}::fmt
//# named-statement-attributes
// a tool's attribute on a statement and on a match arm
#![allow(dead_code)]
trait T { fn t(&self) {} }
fn main() {
    #[rustfmt::skip] let a = { struct S; impl T for S {} 1 };
    let b = { struct S; impl T for S {} 2 };
    #[rustfmt::skip] println!("{}", { struct S; impl T for S {} 3 });
    let c = [(|| 4)()];
    let d = (|| 5)();
    match a { #[rustfmt::skip] 1 => { (|| 6)(); } _ => { (|| 7)(); } }
    #[derive(Debug, Default)] enum E { #[default] X }
    println!("{:?} {} {}", E::default(), b, c[0] + d);
}
//@ 3:1 T
//@ 3:11 T::t
//@ 4:1 main
//@ 6:15 main::S
//@ 6:25 main::{impl#0}
//@ 8:15 main::{closure#0}
//@ 9:14 main::{closure#1}
//@ 10:59 main::{closure#2}
//@ 5:32 main::S#1
//@ 5:42 main::{impl#1}
//@ 7:39 main::S#2
//@ 7:49 main::{impl#2}
//@ 10:40 main::{closure#3}
//@ 11:31 main::E
//@ 11:14 main::{impl#3}
//@ 11:14 main::{impl#3}::fmt
//@ 11:21 main::{impl#4}
//@ 11:21 main::{impl#4}::default
//# named-const-items
// closures and items in inline consts
#![allow(dead_code)]
// constants beside inline constants, the items and closures in them
fn main() {
    let a = [0u8; 1 + 2];
    let f: fn() -> i32 = const { || 1 };
    let g: fn() -> i32 = const { fn k() -> i32 { 2 } k };
    let h: [u8; 2 + 2] = [0; { 4 }];
    let i: fn() -> i32 = const { let _x = [0u8; 1 + 4]; || 3 };
    println!("{} {} {} {}", f() + g() + i(), a.len(), h.len(), const { [0u8; 3].len() });
}
//@ 4:1 main
//@ 6:26 main::{constant#1}
//@ 6:34 main::{constant#1}::{closure#0}
//@ 7:26 main::{constant#2}
//@ 7:34 main::{constant#2}::k
//@ 9:26 main::{constant#5}
//@ 9:57 main::{constant#5}::{closure#0}
//@ 10:64 main::{constant#6}
