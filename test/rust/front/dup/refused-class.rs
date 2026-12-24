//# refused-items-1
// rf: lines
#![allow(warnings)]
fn main() {}
mod e0038a { trait T { fn g(&self) -> Self; } fn h(x: &dyn T) -> i32 { 1 } impl T for u8 { fn g(&self) -> u8 { 1 } } pub fn main_() -> i32 { { h(&1u8) } } } //~ E0038
mod e0038b { trait T { fn g<X>(&self, x: X) -> i32; } fn h(x: &dyn T) -> i32 { 1 } } //~ E0038
mod e0044a { unsafe extern "C" { fn abs<T>(x: i32) -> i32; } } //~ E0044
mod e0046a { trait T { fn g(&self) -> i32; fn h(&self) -> i32; } impl T for u8 { fn g(&self) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0046
mod e0046b { trait T { const N: i32; fn g(&self) -> i32 { 1 } } impl T for u8 {} pub fn main_() -> i32 { { 1u8.g() } } } //~ E0046
mod e0046c { trait T { type A; fn g(&self) -> i32 { 1 } } impl T for u8 {} pub fn main_() -> i32 { { 1u8.g() } } } //~ E0046
mod e0049a { trait T { fn g<X>(&self, x: X) -> i32; } impl T for u8 { fn g(&self, x: i32) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g(2) } } } //~ E0049
mod e0050a { trait T { fn g(&self, x: i32) -> i32; } impl T for u8 { fn g(&self) -> i32 { 1 } } } //~ E0050
mod e0053a { trait T { fn g(&self, x: i32) -> i32; } impl T for u8 { fn g(&self, x: u32) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g(1) } } } //~ E0053
mod e0053b { trait T { fn g(&self) -> i32; } impl T for u8 { fn g(&self) -> u32 { 1 } } pub fn main_() -> i32 { { 1u8.g() as i32 } } } //~ E0053
mod e0053c { trait T { fn g(&self) -> i32; } impl T for u8 { fn g(&mut self) -> i32 { 1 } } } //~ E0053
mod e0072a { struct L { v: i32, n: Option<L> } } //~ E0072
mod e0072b { struct L { v: i32, n: Option<L> } fn f() -> i32 { let l = L { v: 2, n: None }; l.v } pub fn main_() -> i32 { { f() } } } //~ E0072
mod e0081a { enum E { A = 1, B = 1 } pub fn main_() -> i32 { { E::B as i32 } } } //~ E0081
mod e0084a { #[repr(i32)] enum E {} } //~ E0084
mod e0106a { fn g(x: &i32, y: &i32) -> &i32 { x } pub fn main_() -> i32 { { *g(&1, &2) } } } //~ E0106
mod e0106b { struct S { a: &i32 } pub fn main_() -> i32 { { *S { a: &1 }.a } } } //~ E0106
mod e0106c { static X: i32 = 1; fn g() -> &i32 { &X } pub fn main_() -> i32 { { *g() } } } //~ E0106
mod e0107a { struct S<T>(T); fn g(s: S<i32, u8>) -> i32 { s.0 } pub fn main_() -> i32 { { g(S(1)) } } } //~ E0107
mod e0107b { struct S<T>(T); fn g(s: S) -> i32 { 1 } } //~ E0107
mod e0107f { struct S(i32); fn g(s: S<u8>) -> i32 { s.0 } pub fn main_() -> i32 { { g(S(1)) } } } //~ E0107
mod e0109a { type X = u32<i32>; pub fn main_() -> i32 { { { let x: X = 1; x as i32 } } } } //~ E0109
mod e0117a { impl Default for &u8 { fn default() -> Self { &1 } } } //~ E0117
mod e0117b { impl core::ops::Not for char { type Output = i32; fn not(self) -> i32 { 1 } } pub fn main_() -> i32 { { !'a' } } } //~ E0117
mod e0119a { trait T { fn g(&self) -> i32; } impl<X> T for X { fn g(&self) -> i32 { 1 } } impl T for u8 { fn g(&self) -> i32 { 2 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0119
mod e0119b { trait T { fn g(&self) -> i32; } impl T for u8 { fn g(&self) -> i32 { 1 } } impl T for u8 { fn g(&self) -> i32 { 2 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0119
mod e0119c { #[derive(Clone)] struct S; impl Clone for S { fn clone(&self) -> S { S } } pub fn main_() -> i32 { { { let s = S.clone(); 1 } } } } //~ E0119
mod e0120a { trait T {} impl Drop for dyn T { fn drop(&mut self) {} } } //~ E0120
mod e0121a { fn g() -> _ { 5 } pub fn main_() -> i32 { { g() } } } //~ E0121
mod e0121b { static B: _ = 5i32; pub fn main_() -> i32 { { B } } } //~ E0121
mod e0121c { const B: _ = 5i32; pub fn main_() -> i32 { { B } } } //~ E0121
mod e0128a { struct S<T = U, U = ()> { a: U, b: T } } //~ E0128
mod e0191a { trait T { type B; fn g(&self) -> i32; } impl T for u8 { type B = u8; fn g(&self) -> i32 { 1 } } fn h(x: &dyn T) -> i32 { x.g() } pub fn main_() -> i32 { { h(&1u8) } } } //~ E0191
mod e0199a { struct S; trait T { fn g(&self) -> i32 { 1 } } unsafe impl T for S {} pub fn main_() -> i32 { { S.g() } } } //~ E0199
mod e0200a { struct S; unsafe trait T { fn g(&self) -> i32 { 1 } } impl T for S {} pub fn main_() -> i32 { { S.g() } } } //~ E0200
mod e0204a { struct N(i32); #[derive(Clone, Copy)] struct S { a: N } impl Clone for N { fn clone(&self) -> N { N(1) } } pub fn main_() -> i32 { { { let s = S { a: N(1) }; let t = s; s.a.0 } } } } //~ E0204
mod e0204b { struct S<'a> { a: &'a mut i32 } impl<'a> Clone for S<'a> { fn clone(&self) -> Self { loop {} } } impl<'a> Copy for S<'a> {} } //~ E0204
mod e0206a { #[derive(Clone)] struct B; impl Copy for &'static mut B {} } //~ E0206
mod e0220a { trait T { type B; } fn g<X: T>(x: X::Baz) -> i32 { 1 } } //~ E0220
mod e0220b { trait T { type B; fn g() -> Self::C; } } //~ E0220
mod e0223a { trait A { type X; } fn g(x: A::X) -> i32 { 1 } } //~ E0223
mod e0225a { trait A {} trait B {} fn g(x: &(dyn A + B)) -> i32 { 1 } } //~ E0225
mod e0229a { fn g<I>(x: I<Item = u32>) -> i32 { 1 } } //~ E0229
mod e0262a { fn g<'static>(x: &'static i32) -> i32 { *x } pub fn main_() -> i32 { { g(&1) } } } //~ E0262
mod e0276a { trait F { fn g<T>(x: T) -> i32; } impl F for bool { fn g<T: Copy>(x: T) -> i32 { 1 } } pub fn main_() -> i32 { { bool::g(1) } } } //~ E0276
mod e0277l { struct S<T: Default>(T); struct N; fn g(x: S<N>) -> i32 { 1 } pub fn main_() -> i32 { { g(S(N)) } } } //~ E0277
mod e0277m { trait A { type X: Default; } struct N; impl A for u8 { type X = N; } } //~ E0277
mod e0277n { trait A {} trait B: A { fn g(&self) -> i32 { 1 } } impl B for u8 {} pub fn main_() -> i32 { { 1u8.g() } } } //~ E0277
mod e0277r { static X: core::cell::Cell<i32> = core::cell::Cell::new(1); pub fn main_() -> i32 { { X.get() } } } //~ E0277
mod e0326a { trait T { const B: bool; } struct S; impl T for S { const B: u32 = 5; } pub fn main_() -> i32 { { S::B as i32 } } } //~ E0326
mod e0370a { #[repr(u8)] enum F { X = 255, Y } pub fn main_() -> i32 { { F::Y as i32 } } } //~ E0370
mod e0379a { trait F { const fn b() -> u32 { 1 } } impl F for u8 {} pub fn main_() -> i32 { { u8::b() as i32 } } } //~ E0379
mod e0391a { trait A: B {} trait B: A {} } //~ E0391
mod e0392a { struct F<T> { x: i32 } pub fn main_() -> i32 { { F::<u8> { x: 1 }.x } } } //~ E0392
mod e0392b { enum F<T> { B } pub fn main_() -> i32 { { { let x = F::<u8>::B; 1 } } } } //~ E0392
mod e0392c { struct F<'a> { x: i32 } pub fn main_() -> i32 { { F { x: 1 }.x } } } //~ E0392
mod e0404a { struct F; struct B; impl F for B {} } //~ E0404
mod e0404b { type F = i32; fn b<T: F>(t: T) -> i32 { 1 } } //~ E0404
mod e0405a { struct F; impl Zork for F {} } //~ E0405
mod e0411a { fn g() -> Self { 1 } } //~ E0411
mod e0425t { impl Zork { fn m() {} } } //~ E0425
mod e0425u { fn f(x: T) -> i32 { 1 } } //~ E0425
mod e0426a { fn f() -> i32 { loop { break 'a; } 1 } pub fn main_() -> i32 { { f() } } } //~ E0426
mod e0449a { trait F { fn g(&self) -> i32; } pub impl F for u8 { fn g(&self) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0449
mod e0449b { trait F { fn g(&self) -> i32; } impl F for u8 { pub fn g(&self) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0449
mod e0573a { enum D { B } fn o() -> D::B { D::B } } //~ E0573
mod e0576a { trait H { type W; fn h() -> <Self as H>::Y { loop {} } } } //~ E0576
mod e0587a { #[repr(packed, align(8))] struct U(u16); } //~ E0587
mod e0588a { #[repr(align(16))] struct A(i32); #[repr(packed)] struct P(A); } //~ E0588
mod e0589a { #[repr(align(15))] struct A(i32); } //~ E0589
mod e0603a { mod f { const P: i32 = 1; } pub fn main_() -> i32 { { f::P } } } //~ E0603
mod e0603b { mod f { fn g() -> i32 { 1 } } pub fn main_() -> i32 { { f::g() } } } //~ E0603
mod e0603c { mod f { struct S; pub fn g() -> i32 { 1 } } pub fn main_() -> i32 { { { let x: Option<f::S> = None; 1 } } } } //~ E0603
mod e0658a {  pub fn main_() -> i32 { { { let x: ! = loop {}; 1 } } } } //~ E0658
mod e0658d { trait A { type T = u8; } impl A for u8 {} } //~ E0658
mod e0658i { impl<T> core::marker::Unpin for W<T> {} struct W<T>(T); auto trait A {} } //~ E0658
mod e0658k { extern "rust-intrinsic" fn g() {} } //~ E0703
mod e0658p { struct Z; impl !Send for Z {} } //~ E0658
mod e0690b { #[repr(transparent)] struct L { a: f32, b: u16 } } //~ E0690
mod e0692a { #[repr(transparent, C)] struct G(f32); } //~ E0692
mod e0703a { extern "invalid" fn g() {} } //~ E0703
mod e0732a { enum E { U = 0, T(u8) = 1 } } //~ E0732
mod e0740a { struct D; impl Drop for D { fn drop(&mut self) {} } union T { a: D } } //~ E0740
mod e0741a { struct F; struct B<const X: F>; } //~ codeless
mod e0767a {  pub fn main_() -> i32 { { { 'a: loop { || { loop { break 'a } }; break } 1 } } } } //~ E0767
mod e0770a { fn f<T, const N: T>() {} } //~ E0770
mod e0782a { trait F {} fn t(a: &F) {} } //~ E0782
//# refused-items-2
// rf: lines
#![allow(warnings)]
fn main() {}
mod e0015b { fn g() -> usize { 3 } pub fn main_() -> i32 { { [1u8; g()].len() as i32 } } } //~ E0015
mod e0184a { #[derive(Clone, Copy)] struct S; impl Drop for S { fn drop(&mut self) {} } pub fn main_() -> i32 { { { let s = S; 1 } } } } //~ E0184
mod e0223b { struct S; trait A { type X; } impl A for S { type X = i32; } fn g() -> i32 { let x: S::X = 1; x } pub fn main_() -> i32 { { g() } } } //~ E0223
mod e0267a { fn f() -> i32 { let w = |_: i32| { break; }; w(1); 1 } } //~ E0267
mod e0268a { fn f() -> i32 { break; 1 } pub fn main_() -> i32 { { f() } } } //~ E0268
mod e0277i { fn f(x: [u8]) -> i32 { 1 } } //~ E0277
mod e0366a { struct S<T> { t: T } impl Drop for S<u32> { fn drop(&mut self) {} } } //~ E0366
mod e0367a { trait F {} struct S<T> { t: T } impl<T: F> Drop for S<T> { fn drop(&mut self) {} } } //~ E0367
mod e0571a { fn f() -> i32 { let r = while true { break 5; }; 1 } pub fn main_() -> i32 { { f() } } } //~ E0571
mod e0695a {  pub fn main_() -> i32 { { { loop { 'a: { break; } } 1 } } } } //~ E0695
mod e0696a {  pub fn main_() -> i32 { { { 'b: { continue 'b; } 1 } } } } //~ E0696
//# refused-bodies-1
// rf: lines
// rf: bodies
#![allow(warnings)]
fn main() {}
mod e0004a { enum E { A, B } fn f(e: E) -> i32 { match e { E::A => 1 } } pub fn main_() -> i32 { { f(E::A) } } } //~ E0004
mod e0004b { fn f(x: u8) -> i32 { match x { 0..=9 => 1 } } pub fn main_() -> i32 { { f(3) } } } //~ E0004
mod e0004c { fn f(x: Option<i32>) -> i32 { match x { Some(v) => v } } pub fn main_() -> i32 { { f(Some(2)) } } } //~ E0004
mod e0005a { fn f(x: Option<i32>) -> i32 { let Some(v) = x; v } pub fn main_() -> i32 { { f(Some(2)) } } } //~ E0005
mod e0005b { fn f(Some(v): Option<i32>) -> i32 { v } pub fn main_() -> i32 { { f(Some(2)) } } } //~ E0005
mod e0015a { fn g() -> i32 { 3 } const C: i32 = g(); pub fn main_() -> i32 { { C } } } //~ E0015
mod e0015c { fn g() -> i32 { 3 } static C: i32 = g(); pub fn main_() -> i32 { { C } } } //~ E0015
mod e0015d { fn g() -> i32 { 3 } const fn h() -> i32 { g() } pub fn main_() -> i32 { { h() } } } //~ E0015
mod e0015e { struct S; impl PartialEq for S { fn eq(&self, o: &S) -> bool { true } } const fn h() -> bool { S == S } pub fn main_() -> i32 { { h() as i32 } } } //~ E0015
mod e0023a { enum E { A(i32, i32) } fn f(e: E) -> i32 { match e { E::A(x) => x } } pub fn main_() -> i32 { { f(E::A(1, 2)) } } } //~ E0023
mod e0023b { struct S(i32, i32); fn f(s: S) -> i32 { let S(a, b, c) = s; a } pub fn main_() -> i32 { { f(S(1, 2)) } } } //~ E0023
mod e0025a { struct S { a: i32, b: i32 } fn f(s: S) -> i32 { let S { a: x, a: y, .. } = s; x } pub fn main_() -> i32 { { f(S { a: 1, b: 2 }) } } } //~ E0025
mod e0026a { struct S { a: i32 } fn f(s: S) -> i32 { let S { a, z } = s; a } pub fn main_() -> i32 { { f(S { a: 1 }) } } } //~ E0026
mod e0027a { struct S { a: i32, b: i32 } fn f(s: S) -> i32 { let S { a } = s; a } pub fn main_() -> i32 { { f(S { a: 1, b: 2 }) } } } //~ E0027
mod e0029a { fn f(s: &str) -> i32 { match s { "a"..="z" => 1, _ => 0 } } pub fn main_() -> i32 { { f("b") } } } //~ E0029
mod e0040a { struct D; impl Drop for D { fn drop(&mut self) {} } fn f() -> i32 { let mut d = D; d.drop(); 1 } pub fn main_() -> i32 { { f() } } } //~ E0040
mod e0054a {  pub fn main_() -> i32 { { { let x = 5; (x as bool) as i32 } } } } //~ E0054
mod e0057a { fn f() -> i32 { let c = |x: i32| x; c(1, 2) } pub fn main_() -> i32 { { f() } } } //~ E0057
mod e0057b { fn f() -> i32 { let c = |x: i32| 3; c() } pub fn main_() -> i32 { { f() } } } //~ E0057
mod e0060a { fn f() -> i32 { unsafe { printf() } } pub fn main_() -> i32 { { f() } } } //~ E0425
mod e0061a { fn g(x: i32) -> i32 { 1 } pub fn main_() -> i32 { { g(1, 2) } } } //~ E0061
mod e0061b { fn g(x: i32) -> i32 { 1 } pub fn main_() -> i32 { { g() } } } //~ E0061
mod e0061c { struct S; impl S { fn g(&self, x: i32) -> i32 { 1 } } pub fn main_() -> i32 { { S.g() } } } //~ E0061
mod e0061d { struct S; impl S { fn g(&self, x: i32) -> i32 { 1 } } pub fn main_() -> i32 { { S.g(1, 2) } } } //~ E0061
mod e0061e { struct S; impl S { fn mf() -> i32 { 1 } } pub fn main_() -> i32 { { S::mf(3) } } } //~ E0061
mod e0061f { struct S; impl S { fn g(&self) -> i32 { 1 } } pub fn main_() -> i32 { { S::g() } } } //~ E0061
mod e0061g { struct S(i32, i32); fn f() -> i32 { let s = S(1); s.0 } pub fn main_() -> i32 { { f() } } } //~ E0061
mod e0061h { enum E { A(i32) } fn f() -> i32 { match E::A(1, 2) { E::A(x) => x } } pub fn main_() -> i32 { { f() } } } //~ E0061
mod e0061i { trait T { fn g(x: i32) -> i32; } impl T for u8 { fn g(x: i32) -> i32 { 1 } } pub fn main_() -> i32 { { <u8 as T>::g(1, 2) } } } //~ E0061
mod e0061j { fn f() -> i32 { let x: Option<i32> = Some(1); x.unwrap_or(1, 2) } pub fn main_() -> i32 { { f() } } } //~ E0061
mod e0061k { fn f<T: Default>() -> i32 { let x = T::default(1); 1 } pub fn main_() -> i32 { { f::<i32>() } } } //~ E0061
mod e0062a { struct S { a: i32 } pub fn main_() -> i32 { { S { a: 1, a: 2 }.a } } } //~ E0062
mod e0063a { struct S { a: i32, b: i32 } pub fn main_() -> i32 { { S { a: 1 }.a } } } //~ E0063
mod e0067a { fn f() -> i32 { 12 += 1; 1 } pub fn main_() -> i32 { { f() } } } //~ E0067
mod e0069a { fn f() -> i32 { return; } pub fn main_() -> i32 { { f() } } } //~ E0069
mod e0070a { fn f() -> i32 { 1 = 3; 1 } pub fn main_() -> i32 { { f() } } } //~ E0070
mod e0070c { const C: i32 = 1; fn f() -> i32 { C = 3; 1 } pub fn main_() -> i32 { { f() } } } //~ E0070
mod e0107c { fn g<T>(x: T) -> i32 { 1 } pub fn main_() -> i32 { { g::<i32, i32>(1) } } } //~ E0107
mod e0107d { struct S; impl S { fn m<T>(&self) -> i32 { 1 } } pub fn main_() -> i32 { { S.m::<u8, u8>() } } } //~ E0107
mod e0107e { fn g<T, U>(x: T, y: U) -> i32 { 1 } pub fn main_() -> i32 { { g::<i32>(1, 2) } } } //~ E0107
mod e0107g { struct S; pub fn main_() -> i32 { { { let s = S::<u8>; 1 } } } } //~ E0107
mod e0133a { unsafe fn g() -> i32 { 1 } pub fn main_() -> i32 { { g() } } } //~ E0133
mod e0133b { static mut X: i32 = 1; pub fn main_() -> i32 { { X } } } //~ E0133
mod e0133c {  pub fn main_() -> i32 { { { let p = &1i32 as *const i32; *p } } } } //~ E0133
mod e0133d { union U { a: i32, b: f32 } pub fn main_() -> i32 { { U { a: 1 }.a } } } //~ E0133
mod e0133e { trait T { unsafe fn g(&self) -> i32; } impl T for u8 { unsafe fn g(&self) -> i32 { 1 } } pub fn main_() -> i32 { { 1u8.g() } } } //~ E0133
mod e0133f {  pub fn main_() -> i32 { { (unsafe { 1 }) + core::ptr::null::<i32>().read() } } } //~ E0133
mod e0271a { trait T { type A; } impl T for i8 { type A = u8; } fn g<X: T<A = u32>>(x: X) -> i32 { 1 } pub fn main_() -> i32 { { g(3i8) } } } //~ E0271
mod e0271b { fn g(x: impl Iterator<Item = u8>) -> i32 { 1 } pub fn main_() -> i32 { { g([1i32, 2].into_iter()) } } } //~ E0271
mod e0277a { fn g<T: Default>(x: T) -> i32 { 1 } struct S; pub fn main_() -> i32 { { g(S) } } } //~ E0277
mod e0277b { struct S; impl S { fn m<T: Default>(&self, x: T) -> i32 { 1 } } pub fn main_() -> i32 { { S.m(S) } } } //~ E0277
mod e0277c { struct W<T>(T); impl<T> W<T> where T: Default { fn mk(x: T) -> i32 { 1 } } struct S; pub fn main_() -> i32 { { W::<S>::mk(S) } } } //~ E0599
mod e0277e { fn f() -> i32 { for i in 3i32 { } 1 } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277f { fn f() -> i32 { let v = [1, 2]; v[0i32] } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277g { fn f() -> i32 { let x: Option<i32> = Some(1); let y = x?; y } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277h { fn g<T>() -> i32 { 1 } pub fn main_() -> i32 { { g::<str>() } } } //~ E0277
mod e0277j { struct S; fn f() -> bool { S == S } } //~ E0369
mod e0277k { fn f() -> bool { 1i32 == 1u8 } pub fn main_() -> i32 { { f() as i32 } } } //~ E0308
mod e0277o { fn f() -> i32 { let mut a = [3, 1]; struct N; let mut b = [N, N]; b.sort_unstable(); 1 } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277p { struct N; fn f() -> i32 { let x: Option<N> = None; x.unwrap_or_default(); 1 } } //~ E0277
mod e0277q { struct N; fn g<T: Send>(x: T) -> i32 { 1 } pub fn main_() -> i32 { { g(core::ptr::null::<u8>()) } } } //~ E0277
mod e0277s { fn f() -> i32 { let x: i32 = i32::from(1i64); x } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277t { fn f() -> i32 { let x: u8 = 3i32.into(); x as i32 } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277u { #[derive(PartialEq)] struct S(N); struct N; } //~ E0369
mod e0277v { #[derive(Clone)] struct S(N); struct N; pub fn main_() -> i32 { { { S(N).clone(); 1 } } } } //~ E0277
mod e0277x { trait T { fn g(&self) -> i32; } struct S; pub fn main_() -> i32 { { { let x: &dyn T = &S; x.g() } } } } //~ E0277
mod e0277y { fn f() -> i32 { let x = [1i32, 2]; let s: i32 = x.iter().map(|v| *v as u8).sum(); s } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277z { struct N; fn f() -> i32 { let x = [N; 2]; 1 } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0308a { fn f() -> i32 { let x: i32 = 1u8; x } pub fn main_() -> i32 { { f() } } } //~ E0308
mod e0308b { fn g(x: i32) -> i32 { x } pub fn main_() -> i32 { { g(1u32) } } } //~ E0308
mod e0308c { fn f(x: i32) -> i32 { if x { 1 } else { 2 } } pub fn main_() -> i32 { { f(1) } } } //~ E0308
mod e0308d { struct S; impl S { fn g(&self, x: i32) -> i32 { 1 } } pub fn main_() -> i32 { { S.g(1u8) } } } //~ E0308
mod e0308e { fn f<T>(x: T) -> i32 { let y: i32 = x; y } pub fn main_() -> i32 { { f(1i32) } } } //~ E0308
mod e0308f { fn f<T, U>(x: T) -> U { x } pub fn main_() -> i32 { { f::<i32, i32>(1) } } } //~ E0308
mod e0308i { static X: i32 = 1u8; pub fn main_() -> i32 { { X } } } //~ E0308
mod e0308j { const X: i32 = 1u8; pub fn main_() -> i32 { { X } } } //~ E0308
mod e0308k { fn f(x: &mut i32) -> i32 { 1 } pub fn main_() -> i32 { { f(&1) } } } //~ E0308
mod e0308p { #[derive(Clone, Copy)] struct S; pub fn main_() -> i32 { { match 1i32 { S => 1, _ => 2 } } } } //~ E0308
mod e0317a { fn f(x: i32) -> i32 { let a: i32 = if x == 5 { 1 }; a } pub fn main_() -> i32 { { f(5) } } } //~ E0317
mod e0368a { fn f() -> i32 { let mut x = 12f32; x <<= 2; 1 } pub fn main_() -> i32 { { f() } } } //~ E0368
mod e0368b { struct S; fn f() -> i32 { let mut x = S; x += S; 1 } pub fn main_() -> i32 { { f() } } } //~ E0368
mod e0369a { struct S; fn f() -> i32 { let x = S + S; 1 } pub fn main_() -> i32 { { f() } } } //~ E0369
mod e0369b { fn f<T>(x: T, y: T) -> i32 { if x == y { 1 } else { 2 } } pub fn main_() -> i32 { { f(1, 1) } } } //~ E0369
mod e0369u { #[derive(PartialEq)] struct S(N); struct N; pub fn main_() -> i32 { { (S(N) == S(N)) as i32 } } } //~ E0369
mod e0381a { fn f() -> i32 { let x: i32; x } pub fn main_() -> i32 { { f() } } } //~ E0381
mod e0382a { struct N(i32); fn f() -> i32 { let x = N(1); let y = x; x.0 } pub fn main_() -> i32 { { f() } } } //~ E0382
mod e0382b { struct N(i32); fn g(n: N) -> i32 { n.0 } fn f() -> i32 { let x = N(1); g(x) + g(x) } pub fn main_() -> i32 { { f() } } } //~ E0382
mod e0382c { struct N(i32); impl Drop for N { fn drop(&mut self) {} } fn c(x: N) { for _ in 0..2 { drop(x); } } pub fn main_() -> i32 { { c(N(1)); 1 } } } //~ E0382
mod e0384a { fn f() -> i32 { let x = 3; x = 5; x } pub fn main_() -> i32 { { f() } } } //~ E0384
mod e0425a { fn f() -> i32 { zork } pub fn main_() -> i32 { { f() } } } //~ E0425
mod e0425b { fn f() -> i32 { zork(1) } pub fn main_() -> i32 { { f() } } } //~ E0425
mod e0507a { struct N(i32); struct B { n: N } fn f(b: &B) -> i32 { let x = b.n; x.0 } pub fn main_() -> i32 { { f(&B { n: N(1) }) } } } //~ E0507
mod e0508a { struct N(i32); fn f() -> i32 { let a = [N(1)]; let v = a[0]; v.0 } pub fn main_() -> i32 { { f() } } } //~ E0508
mod e0509a { struct N(i32); struct D { n: N } impl Drop for D { fn drop(&mut self) {} } fn f() -> i32 { let d = D { n: N(1) }; let n = d.n; n.0 } pub fn main_() -> i32 { { f() } } } //~ E0509
mod e0525a { struct X; fn g(_: X) {} fn b<T: Fn(u32)>(_: T) -> i32 { 1 } fn f() -> i32 { let x = X; let c = |_| g(x); b(c) } pub fn main_() -> i32 { { f() } } } //~ E0525
mod e0525b { fn b<T: Fn()>(t: T) -> i32 { t(); 1 } fn f() -> i32 { let mut n = 0; let c = || n += 1; b(c) } pub fn main_() -> i32 { { f() } } } //~ E0525
mod e0532b { enum S { A(i32) } fn f(s: S) -> i32 { match s { S::A => 1, _ => 2 } } pub fn main_() -> i32 { { f(S::A(1)) } } } //~ E0532
mod e0593a { fn g<F: Fn()>(x: F) -> i32 { 1 } pub fn main_() -> i32 { { g(|y: i32| ()) } } } //~ E0593
mod e0593b { fn f() -> i32 { [1, 2].iter().map(|a, b| 1).count() as i32 } pub fn main_() -> i32 { { f() } } } //~ E0593
mod e0594a { fn f() -> i32 { let x = 3; let c = || { x = 4; }; 1 } pub fn main_() -> i32 { { f() } } } //~ E0594
mod e0594b { fn f(x: &i32) -> i32 { *x = 3; 1 } pub fn main_() -> i32 { { f(&1) } } } //~ E0594
mod e0596a { fn f() -> i32 { let x = 3; let y = &mut x; *y } pub fn main_() -> i32 { { f() } } } //~ E0596
mod e0596b { fn f(x: &[i32; 2]) -> i32 { x.swap(0, 1); x[0] } pub fn main_() -> i32 { { f(&[1, 2]) } } } //~ E0596
mod e0599d { struct W<T>(T); impl<T: Default> W<T> { fn g(&self) -> i32 { 1 } } struct N; pub fn main_() -> i32 { { W(N).g() } } } //~ E0599
mod e0600a { fn f() -> i32 { let x = !"a"; 1 } pub fn main_() -> i32 { { f() } } } //~ E0600
mod e0600b { enum Q { Y } fn f() -> i32 { let x = !Q::Y; 1 } pub fn main_() -> i32 { { f() } } } //~ E0600
mod e0600c { fn f() -> i32 { let x = -1u32; 1 } pub fn main_() -> i32 { { f() } } } //~ E0600
mod e0604a {  pub fn main_() -> i32 { { (65u32 as char) as i32 } } } //~ E0604
mod e0605a { fn f() -> i32 { let x = 0u8; let v = [1u8, 2] as u32; 1 } pub fn main_() -> i32 { { f() } } } //~ E0605
mod e0607a { fn f() -> i32 { let v = core::ptr::null::<u8>(); v as *const [u8]; 1 } pub fn main_() -> i32 { { f() } } } //~ E0607
mod e0610a {  pub fn main_() -> i32 { { { let v = 0u32; v.foo; 1 } } } } //~ E0610
mod e0616a { mod m { pub struct F { x: i32 } impl F { pub fn n() -> F { F { x: 3 } } } } pub fn main_() -> i32 { { m::F::n().x } } } //~ E0616
mod e0616b { mod m { pub struct F(i32); impl F { pub fn n() -> F { F(3) } } } pub fn main_() -> i32 { { m::F::n().0 } } } //~ E0616
mod e0617a {  pub fn main_() -> i32 { { { unsafe { printf(c"%f".as_ptr() as *const u8, 1.0f32); } 1 } } } } //~ E0425
mod e0618a { enum X { E } pub fn main_() -> i32 { { { X::E(); 1 } } } } //~ E0618
mod e0618b {  pub fn main_() -> i32 { { { let x = 0i32; x() } } } } //~ E0618
mod e0624a { mod i { pub struct F; impl F { fn m(&self) -> i32 { 1 } } } pub fn main_() -> i32 { { i::F.m() } } } //~ E0624
mod e0658f {  pub fn main_() -> i32 { { core::intrinsics::abs(1i32) } } } //~ E0425
mod e0658o { struct S { a: i32, b: i32 } trait Q { type A; } impl Q for u8 { type A = S; } pub fn main_() -> i32 { { match (S { a: 1, b: 2 }) { <u8 as Q>::A { a, b } => a } } } } //~ E0658
mod e0784a { union B { p: u8, q: u16 } pub fn main_() -> i32 { { { let b = B { p: 0, q: 1 }; 1 } } } } //~ E0784
mod e0793a { #[repr(packed)] struct F { a: u8, f: u32 } pub fn main_() -> i32 { { { let x = F { a: 1, f: 2 }; let r = &x.f; *r as i32 } } } } //~ E0793
mod e_struct_match { #[derive(Clone, Copy)] struct S(i32); const C: S = S(1); fn f(x: S) -> i32 { match x { C => 1, _ => 2 } } pub fn main_() -> i32 { { f(S(1)) } } } //~ codeless
mod e_struct_match2 { struct S(i32); impl PartialEq for S { fn eq(&self, o: &S) -> bool { true } } const C: S = S(1); fn f(x: S) -> i32 { match x { C => 1, _ => 2 } } pub fn main_() -> i32 { { f(S(1)) } } } //~ codeless
mod e_struct_match3 { struct S(i32); const C: Option<S> = Some(S(1)); fn f(x: Option<S>) -> i32 { match x { C => 1, _ => 2 } } pub fn main_() -> i32 { { f(None) } } } //~ codeless
mod l_empty_range {  pub fn main_() -> i32 { { match 5u8 { 9..=1 => 1, _ => 2 } } } } //~ E0030
mod e0308_else { fn f(o: Option<i32>) -> i32 { let Some(x) = o else { return 2; 3 }; x } pub fn main_() -> i32 { { f(None) } } } //~ E0308
mod e0308_else2 { fn f(o: Option<i32>) -> i32 { let Some(x) = o else { if o.is_some() { return 1; } }; x } pub fn main_() -> i32 { { f(None) } } } //~ E0308
mod e0308_after { fn f(c: bool) -> i32 { while { if c { return 3; } true } {} } pub fn main_() -> i32 { { f(true) } } } //~ E0308
mod e0308_stmt { macro_rules! st { ($($s:stmt;)*) => { $($s;)* }; } fn f(x: i32) -> i32 { st! { x + 1; } 1 } pub fn main_() -> i32 { { f(1) } } } //~ E0308
mod e0277_never { fn f() -> i32 { let a = 1 + return 2; } pub fn main_() -> i32 { { f() } } } //~ E0277
mod e0277_add { use core::ops::Add; fn f(a: u32, b: u16) -> u32 { a.add(b) } pub fn main_() -> i32 { { f(1, 2) as i32 } } } //~ E0277
mod e0308_stmts { macro_rules! two { ($a:stmt, $b:stmt) => { $a $b } } fn f() -> i32 { two!(1 + 1, let b = 2); b } pub fn main_() -> i32 { { f() } } } //~ E0308
