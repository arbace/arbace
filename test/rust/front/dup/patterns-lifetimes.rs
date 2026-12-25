// rust-refuse-1223: a binding missing in an alternative (E0408), a lifetime that shadows one (E0496, E0403), an impl's item its trait lacks (E0407, E0437, E0438); rustc 1.99.1's answers
//# e01_or_missing
enum E { A(u8), B } fn main() { match E::B { E::A(x) | E::B => {} } } //~ E0408
//# e02_or_missing_second
enum E { A(u8), B(u8) } fn main() { match E::B(1) { E::A(_) | E::B(y) => {} } } //~ E0408
//# e03_or_ok
enum E { A(u8), B(u8) } fn main() { match E::B(1) { E::A(x) | E::B(x) => { let _ = x; } } }
//# e04_or_three
enum E { A(u8), B(u8), C } fn main() { match E::B(1) { E::A(x) | E::B(x) | E::C => { } } } //~ E0408
//# e05_or_nested
fn main() { match (1, Some(2)) { (1, Some(x) | None) => {} _ => {} } } //~ E0408
//# e06_or_nested_ok
fn main() { match (1, Some(2)) { (y, Some(3)) | (y, Some(_) | None) => { let _ = y; } } }
//# e07_or_const
const K: u8 = 1; enum E { A, B } use E::*; fn main() { match 1u8 { K | 2 => {} _ => {} } match A { A | B => {} } match Some(1) { None | Some(K) => {} _ => {} } }
//# e08_or_two_names
fn main() { match (1, 2) { (x, 1) | (1, y) => {} _ => {} } } //~ E0408 E0408
//# e09_or_param
fn f((Ok(x) | Err(x)): Result<u8, u8>) -> u8 { x } fn main() { let (Ok(a) | Err(_)) = Ok::<u8, u8>(1); } //~ E0408
//# e10_or_iflet_macro
macro_rules! m { ($p:pat) => { if let $p = Some(1) {} } } fn main() { m!(Some(1) | None); m!(Some(x) | None); } //~ E0408
//# e11_or_macro_hyg
macro_rules! m { ($x:ident) => { match Some(1) { Some($x) | Some($x) => {} _ => {} } } } fn main() { m!(x); }
//# e12_or_at
fn main() { match 1 { x @ 1 | x @ 2 => { let _ = x; } _ => {} } match 1 { x @ 1 | 2 => {} _ => {} } } //~ E0408
//# e13_or_glob_std
use std::cmp::Ordering::*; use std::sync::atomic::Ordering as O; fn main() { match 1.cmp(&2) { Less | Equal => {} Greater => {} } matches!(O::SeqCst, O::SeqCst | O::Relaxed); }
//# e14_or_struct
struct S { a: u8, b: u8 } fn main() { match (S { a: 1, b: 2 }) { S { a, b: 1 } | S { b: a, .. } => { let _ = a; } } }
//# e15_or_struct_miss
struct S { a: u8, b: u8 } fn main() { match (S { a: 1, b: 2 }) { S { a, b: 1 } | S { b, .. } => { } } } //~ E0408 E0408
//# e16_or_typo_variant
enum E { A, B } fn main() { match E::A { E::A | B => {} _ => {} } } //~ E0408
//# e20_lt_shadow_method
struct S<'a>(&'a u8); impl<'a> S<'a> { fn f<'a>(x: &'a u8) {} } fn main() { } //~ E0496
//# e21_lt_shadow_trait
trait T<'a> { fn f<'a>(x: &'a u8); } fn main() { } //~ E0496
//# e22_lt_shadow_for
fn f<'a>(x: &'a u8, g: for<'a> fn(&'a u8)) {} fn main() { } //~ E0496
//# e23_lt_shadow_for_bound
fn f<'a, F: for<'a> Fn(&'a u8)>(x: &'a u8, g: F) {} fn g<'a, F>(x: &'a u8, g: F) where F: for<'a> Fn(&'a u8), for<'a> &'a F: Copy {} fn main() { } //~ E0496 E0496 E0496
//# e24_lt_ok
struct S<'a>(&'a u8); impl<'a> S<'a> { fn f<'b>(x: &'b u8) {} } fn g<'a>(x: &'a u8) { fn h<'a>(x: &'a u8) {} } impl<'a> Drop for S<'a> { fn drop(&mut self) { fn k<'a>(x: &'a u8) {} } } fn main() { }
//# e25_lt_for_twice
fn f(g: for<'a, 'a> fn(&'a u8)) {} fn main() { } //~ E0403
//# e26_lt_for_nested
fn f(g: for<'a> fn(&'a u8, for<'a> fn(&'a u8))) {} fn main() { } //~ E0496
//# e27_lt_for_siblings
fn f<A: for<'a> Fn(&'a u8), B: for<'a> Fn(&'a u8)>(a: A, b: B, g: for<'a> fn(&'a u8), h: &dyn for<'a> Fn(&'a u8)) {} type X = for<'a> fn(&'a u8); struct S<'a> { x: X, y: &'a u8 } fn main() { }
//# e28_lt_struct_field
struct S<'a> { x: for<'a> fn(&'a u8), y: &'a u8 } fn main() { } //~ E0496
//# e29_lt_assoc_type
trait T { type A<'a>; } impl<'a> T for &'a u8 { type A<'b> = &'b u8; } struct W<'a>(&'a u8); impl<'a> T for W<'a> { type A<'a> = &'a u8; } fn main() { } //~ E0496
//# e30_lt_dyn
fn f<'a>(x: &'a dyn for<'a> Fn(&'a u8)) {} fn main() { } //~ E0496
//# e31_lt_closure
fn f<'a>(x: &'a u8) { let c = for<'b> |y: &'b u8| -> () { }; c(&1); let d: for<'a> fn(&'a u8) = |_| {}; } fn main() { } //~ E0496
//# e33_for_for_same
fn f<F>(g: F) where for<'a> F: for<'a> Fn(&'a u8) {} fn main() { } //~ E0316 E0496
//# e34_label_shadow
fn f<'a>(x: &'a u8) { 'a: loop { break 'a; } } fn main() { }
//# e35_impl_trait
fn f<'a>(x: &'a u8, g: impl for<'a> Fn(&'a u8)) -> impl for<'b> Fn(&'b u8) + 'a { |_| {} } fn main() { } //~ E0496
//# e40_not_member
trait T { fn f(); } struct S; impl T for S { fn f() {} fn g() {} } fn main() { } //~ E0407
//# e41_not_member_type
trait T { fn f(); } struct S; impl T for S { fn f() {} type G = u8; const H: u8 = 1; } fn main() { } //~ E0437 E0438
//# e42_not_member_std
struct S; impl std::fmt::Display for S { fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { Ok(()) } fn other(&self) {} } fn main() { } //~ E0407
//# e43_member_std_ok
struct S; impl Iterator for S { type Item = u8; fn next(&mut self) -> Option<u8> { None } fn size_hint(&self) -> (usize, Option<usize>) { (0, None) } fn nth(&mut self, n: usize) -> Option<u8> { None } } impl PartialEq for S { fn eq(&self, o: &S) -> bool { true } fn ne(&self, o: &S) -> bool { false } } impl PartialOrd for S { fn partial_cmp(&self, o: &S) -> Option<std::cmp::Ordering> { None } fn lt(&self, o: &S) -> bool { true } } impl Clone for S { fn clone(&self) -> S { S } fn clone_from(&mut self, o: &S) { } } impl std::io::Write for S { fn write(&mut self, b: &[u8]) -> std::io::Result<usize> { Ok(1) } fn flush(&mut self) -> std::io::Result<()> { Ok(()) } fn write_all(&mut self, b: &[u8]) -> std::io::Result<()> { Ok(()) } } impl std::hash::Hasher for S { fn finish(&self) -> u64 { 1 } fn write(&mut self, b: &[u8]) { } fn write_u8(&mut self, b: u8) { } } impl std::error::Error for S { fn description(&self) -> &str { "" } fn cause(&self) -> Option<&dyn std::error::Error> { None } } impl std::fmt::Debug for S { fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { Ok(()) } } impl std::fmt::Display for S { fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result { Ok(()) } } fn main() { }
//# e44_supertrait_item
trait A { fn a(); } trait B: A { fn b(); } struct S; impl A for S { fn a() {} } impl B for S { fn b() {} fn a() {} } fn main() { } //~ E0407
//# e46_alloc_trait
struct S; unsafe impl std::alloc::GlobalAlloc for S { unsafe fn alloc(&self, l: std::alloc::Layout) -> *mut u8 { std::ptr::null_mut() } unsafe fn dealloc(&self, p: *mut u8, l: std::alloc::Layout) { } unsafe fn alloc_zeroed(&self, l: std::alloc::Layout) -> *mut u8 { std::ptr::null_mut() } unsafe fn realloc(&self, p: *mut u8, l: std::alloc::Layout, n: usize) -> *mut u8 { p } } impl Drop for S { fn drop(&mut self) {} } impl std::ops::Deref for S { type Target = u8; fn deref(&self) -> &u8 { &1 } } impl std::ops::Index<u8> for S { type Output = u8; fn index(&self, i: u8) -> &u8 { &1 } } fn main() { }
//# e47_macro_items
macro_rules! m { ($n:ident) => { fn $n() {} } } trait T { fn f(); } struct S; impl T for S { m!(f); } struct R; impl T for R { fn f() {} m!(g); } fn main() { } //~ E0407
//# e48_glob_trait
mod a { pub trait T { fn f(); } } use a::*; struct S; impl T for S { fn f() {} fn g() {} } fn main() { } //~ E0407
