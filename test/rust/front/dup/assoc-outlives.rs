//# assoc-outlives-refused
// rf: lines
#![allow(warnings)]
use std::fmt::Debug;
trait It { type I; } trait Gt<'a> { type O; } trait Lt { type G<'b> where Self: 'b; } trait Lu { type G<'b>; }
struct S0<X>(X); struct S1<X>(X); struct S2<'a, X>(&'a X); struct S3<X: 'static>(X); struct S4<'a, X>(&'a u8, X); struct S5<'a, 'b>(&'a u8, &'b u8); struct S6<X>(X); struct S7<X>(X); struct S8<X>(X); struct S9<X>(X); struct T1<'a, 'b: 'a>(&'a &'b u8); struct T2<X>(X); struct T3<X>(X);
impl<'a, X> Gt<'a> for S0<X> { type O = &'a X; } //~ E0309
impl<'a, X> It for S4<'a, X> { type I = &'a X; } //~ E0309
impl<X> It for S1<X> { type I = &'static X; } //~ E0310
impl<X> Lu for S1<X> { type G<'b> = &'b X; } //~ E0309
impl<'a, 'b> It for S5<'a, 'b> { type I = &'a &'b u8; } //~ E0491
impl<'a, 'b> Gt<'a> for S5<'b, 'b> { type O = &'a &'b u8; } //~ E0491
impl<'a, X> Gt<'a> for (X, u8) { type O = S2<'a, X>; } //~ E0309
impl<X> It for (X, u8, u8) { type I = S3<X>; } //~ E0310
impl<'a, X> Gt<'a> for fn(X) { type O = fn(&'a X); } //~ E0309
impl<'a, 'b> Gt<'a> for [&'b u8] { type O = T1<'a, 'b>; } //~ E0478
fn main() {}
//# assoc-outlives-accepted
// rf: lines
#![allow(warnings)]
use std::fmt::Debug;
trait It { type I; } trait Gt<'a> { type O; } trait Lt { type G<'b> where Self: 'b; } trait Lu { type G<'b>; }
struct S0<X>(X); struct S1<X>(X); struct S2<'a, X>(&'a X); struct S3<X: 'static>(X); struct S4<'a, X>(&'a u8, X); struct S5<'a, 'b>(&'a u8, &'b u8); struct S6<X>(X); struct S7<X>(X); struct S8<X>(X); struct S9<X>(X); struct T1<'a, 'b: 'a>(&'a &'b u8); struct T2<X>(X); struct T3<X>(X);
impl<'a, X> It for S2<'a, X> { type I = &'a X; }
impl<'a, X: 'a> Gt<'a> for S1<X> { type O = &'a X; }
impl<X> It for S3<X> { type I = &'static X; }
impl<X> Lt for S1<X> { type G<'b> = &'b X where Self: 'b; }
impl<'a, 'b> It for T1<'a, 'b> { type I = &'a &'b u8; }
impl<'a, X> It for &'a [X] { type I = Option<&'a X>; }
impl<'a, X> It for &'a S6<X> { type I = S2<'a, X>; }
impl<'a, X: Iterator> It for &'a S7<X> { type I = &'a X::Item; }
impl<'a, X: Iterator> It for S8<&'a X> { type I = &'a X::Item; }
impl<'a, X: Iterator<Item = &'a u8>> Gt<'a> for S8<X> { type O = X::Item; }
impl<'a, X> Gt<'a> for S9<X> where X: Gt<'a>, X::O: 'a { type O = &'a X::O; }
impl<'a, X: 'static> Gt<'a> for T2<X> { type O = &'a X; }
impl<'a, X: Copy + std::any::Any> Gt<'a> for T3<X> { type O = &'a [X]; }
fn main() {}
//# taken-assoc-outlives
// rf: bodies
// rf: lines
// rf: taken
#![allow(warnings)]
use std::fmt::Debug;
trait It { type I; } trait Gt<'a> { type O; } trait Lt { type G<'b> where Self: 'b; } trait Lu { type G<'b>; }
struct S0<X>(X); struct S1<X>(X); struct S2<'a, X>(&'a X); struct S3<X: 'static>(X); struct S4<'a, X>(&'a u8, X); struct S5<'a, 'b>(&'a u8, &'b u8); struct S6<X>(X); struct S7<X>(X); struct S8<X>(X); struct S9<X>(X); struct T1<'a, 'b: 'a>(&'a &'b u8); struct T2<X>(X); struct T3<X>(X);
impl<'a, X: Iterator> Gt<'a> for S7<X> { type O = &'a X::Item; } //~ E0309
fn main() {}
//# fault-rf-assoc-header
// rf: lines
// rf: fault rf-assoc-header
#![allow(warnings)]
use std::fmt::Debug;
trait It { type I; } trait Gt<'a> { type O; } trait Lt { type G<'b> where Self: 'b; } trait Lu { type G<'b>; }
struct S0<X>(X); struct S1<X>(X); struct S2<'a, X>(&'a X); struct S3<X: 'static>(X); struct S4<'a, X>(&'a u8, X); struct S5<'a, 'b>(&'a u8, &'b u8); struct S6<X>(X); struct S7<X>(X); struct S8<X>(X); struct S9<X>(X); struct T1<'a, 'b: 'a>(&'a &'b u8); struct T2<X>(X); struct T3<X>(X);
impl<'a, X> It for S2<'a, X> { type I = &'a X; } //~ E0309
impl<'a, X: 'a> Gt<'a> for S1<X> { type O = &'a X; }
impl<X> It for S3<X> { type I = &'static X; } //~ E0310
impl<X> Lt for S1<X> { type G<'b> = &'b X where Self: 'b; }
impl<'a, 'b> It for T1<'a, 'b> { type I = &'a &'b u8; } //~ E0491
impl<'a, X> It for &'a [X] { type I = Option<&'a X>; } //~ E0309
impl<'a, X> It for &'a S6<X> { type I = S2<'a, X>; } //~ E0309
impl<'a, X: Iterator> It for &'a S7<X> { type I = &'a X::Item; }
impl<'a, X: Iterator> It for S8<&'a X> { type I = &'a X::Item; }
impl<'a, X: Iterator<Item = &'a u8>> Gt<'a> for S8<X> { type O = X::Item; }
impl<'a, X> Gt<'a> for S9<X> where X: Gt<'a>, X::O: 'a { type O = &'a X::O; }
impl<'a, X: 'static> Gt<'a> for T2<X> { type O = &'a X; }
impl<'a, X: Copy + std::any::Any> Gt<'a> for T3<X> { type O = &'a [X]; }
fn main() {}
//# lt-e0491-assoc
// rf: lines
#![allow(warnings)]
struct S<'a>(&'a i32); trait T<'a> { type O; } impl<'a, X> T<'a> for X { type O = &'a X; } fn main() { } //~ E0309
