// rust-refuse-1223: two inherent items of one name in impls that overlap (E0592), and impls that do not; rustc 1.99.1's answers
//# o01_same
struct S; impl S { fn f() {} } impl S { fn f() {} } fn main() { } //~ E0592
//# o02_diff_args
struct S<T>(T); impl S<u8> { fn f() {} } impl S<u16> { fn f() {} } fn main() { }
//# o03_generic_and_concrete
struct S<T>(T); impl<T> S<T> { fn f() {} } impl S<u16> { fn f() {} } fn main() { } //~ E0592
//# o04_generic_both
struct S<T>(T); impl<T> S<T> { fn f() {} } impl<T: Copy> S<T> { fn f() {} } fn main() { } //~ E0592
//# o05_bound_not_met_local
trait Tr {} struct S<T>(T); impl<T: Tr> S<T> { fn f() {} } impl S<u16> { fn f() {} } fn main() { }
//# o06_bound_met_local
trait Tr {} impl Tr for u16 {} struct S<T>(T); impl<T: Tr> S<T> { fn f() {} } impl S<u16> { fn f() {} } fn main() { } //~ E0592
//# o07_bound_std_not_met
struct S<T>(T); impl<T: Copy> S<T> { fn f() {} } impl S<String> { fn f() {} } fn main() { } //~ E0592
//# o08_unsized
struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<str> { fn f() {} } fn main() { }
//# o09_unsized_q
struct S<T: ?Sized>(Box<T>); impl<T: ?Sized> S<T> { fn f() {} } impl S<str> { fn f() {} } fn main() { } //~ E0592
//# o10_lifetimes
struct S<'a>(&'a u8); impl S<'static> { fn f() {} } impl<'a> S<'a> { fn f() {} } fn main() { } //~ E0592
//# o11_ref_static
struct S<T>(T); impl S<&'static u8> { fn f() {} } impl<'a> S<&'a u8> { fn f() {} } fn main() { } //~ E0592
//# o12_ref_mut
struct S<T>(T); impl<'a> S<&'a mut u8> { fn f() {} } impl<'a> S<&'a u8> { fn f() {} } fn main() { }
//# o13_const
struct S<const N: usize>; impl S<1> { fn f() {} } impl S<2> { fn f() {} } fn main() { }
//# o14_const_generic
struct S<const N: usize>; impl S<1> { fn f() {} } impl<const N: usize> S<N> { fn f() {} } fn main() { } //~ E0592
//# o15_const_bool
struct S<const N: bool>; impl S<true> { fn f() {} } impl S<false> { fn f() {} } fn main() { }
//# o16_diff_names
struct S; impl S { fn f() {} } impl S { fn g() {} } fn main() { }
//# o17_const_fn
struct S; impl S { const f: u8 = 1; } impl S { fn f() {} } fn main() { } //~ E0592
//# o18_trait_and_inherent
trait T { fn f(); } struct S; impl S { fn f() {} } impl T for S { fn f() {} } fn main() { }
//# o19_enum_union
enum E { A } union U { a: u8 } impl E { fn f(&self) {} } impl E { fn f(&self) {} } impl U { fn f(&self) {} } impl U { fn f(&self) {} } fn main() { } //~ E0592 E0592
//# o20_alias
struct S; type A = S; impl A { fn f() {} } impl S { fn f() {} } fn main() { } //~ E0592
//# o21_modules
struct S; mod m { impl super::S { fn f() {} } } mod n { impl super::S { fn f() {} } } fn main() { } //~ E0592
//# o22_in_fn
struct S; impl S { fn f() {} } fn main() { impl S { fn f() {} } } //~ E0592
//# o23_dyn
trait T {} impl dyn T { fn f(&self) {} } impl dyn T { fn f(&self) {} } fn main() { } //~ E0592
//# o24_dyn_send
trait T {} impl dyn T { fn f(&self) {} } impl dyn T + Send { fn f(&self) {} } fn main() { }
//# o25_macro
macro_rules! m { ($t:ty) => { impl S<$t> { fn f() {} } } } struct S<T>(T); m!(u8); m!(u16); fn main() { }
//# o26_macro_same
macro_rules! m { ($t:ty) => { impl S<$t> { fn f() {} } } } struct S<T>(T); m!(u8); m!(u8); fn main() { } //~ E0592
//# o27_nested
struct S<T>(T); impl<T> S<Vec<T>> { fn f() {} } impl<T> S<Option<T>> { fn f() {} } impl<T> S<Vec<Option<T>>> { fn f() {} } fn main() { } //~ E0592
//# o28_two_params
struct S<A, B>(A, B); impl<A> S<A, A> { fn f() {} } impl S<u8, u16> { fn f() {} } fn main() { }
//# o29_two_params_overlap
struct S<A, B>(A, B); impl<A> S<A, u8> { fn f() {} } impl<B> S<u8, B> { fn f() {} } fn main() { } //~ E0592
//# o30_tuple
struct S<T>(T); impl<A> S<(A, u8)> { fn f() {} } impl<A> S<(A, u8, u8)> { fn f() {} } fn main() { }
//# o31_array
struct S<T>(T); impl S<[u8; 1]> { fn f() {} } impl S<[u8; 2]> { fn f() {} } fn main() { }
//# o32_array_generic
struct S<T>(T); impl S<[u8; 1]> { fn f() {} } impl<const N: usize> S<[u8; N]> { fn f() {} } fn main() { } //~ E0592
//# o33_array_expr
const K: usize = 2; struct S<T>(T); impl S<[u8; 1]> { fn f() {} } impl S<[u8; K]> { fn f() {} } fn main() { }
//# o34_array_expr_same
const K: usize = 2; struct S<T>(T); impl S<[u8; 2]> { fn f() {} } impl S<[u8; K]> { fn f() {} } fn main() { } //~ E0592
//# o35_const_expr
const K: usize = 2; struct S<const N: usize>; impl S<{ K + 1 }> { fn f() {} } impl S<{ K }> { fn f() {} } fn main() { }
//# o36_fnptr
struct S<T>(T); impl S<fn(u8)> { fn f() {} } impl S<fn(u16)> { fn f() {} } fn main() { }
//# o39_iter_item
struct S<T>(T); impl<T: Iterator<Item = u8>> S<T> { fn f() {} } impl<T: Iterator<Item = u16>> S<T> { fn f() {} } fn main() { } //~ E0592
//# o40_proj
trait Tr { type A; } impl Tr for u8 { type A = u16; } struct S<T>(T); impl S<<u8 as Tr>::A> { fn f() {} } impl S<u16> { fn f() {} } fn main() { } //~ E0592
//# o41_proj_diff
trait Tr { type A; } impl Tr for u8 { type A = u16; } struct S<T>(T); impl S<<u8 as Tr>::A> { fn f() {} } impl S<u32> { fn f() {} } fn main() { }
//# o42_clause_concrete
trait Tr {} struct S<T>(T); impl<T> S<T> where Vec<T>: Tr { fn f() {} } impl S<u8> { fn f() {} } fn main() { }
//# o43_clause_args
trait Tr<X> {} impl Tr<u8> for u16 {} struct S<T>(T); impl S<u16> where u16: Tr<u8> { fn f() {} } impl<T: Tr<u32>> S<T> { fn f() {} } fn main() { }
//# o44_two_bounds
trait A {} trait B {} impl A for u8 {} impl B for u16 {} struct S<T>(T); impl<T: A> S<T> { fn f() {} } impl<T: B> S<T> { fn f() {} } fn main() { } //~ E0592
//# o45_std_trait_ext
struct S<T>(T); impl<T: std::error::Error> S<T> { fn f() {} } impl S<u8> { fn f() {} } fn main() { } //~ E0592
//# o46_fundamental
struct L; struct S<T>(T); impl<T: Clone> S<T> { fn f() {} } impl S<L> { fn f() {} } fn main() { }
//# o47_fundamental_ref
struct L; struct S<T>(T); impl<T: std::fmt::Display> S<T> { fn f() {} } impl S<&'static L> { fn f() {} } fn main() { }
//# o48_send
struct S<T>(T); impl<T: Send> S<T> { fn f() {} } impl S<*const u8> { fn f() {} } fn main() { } //~ E0592
//# o49_send_ok
struct S<T>(T); impl<T: Send> S<T> { fn f() {} } impl S<u8> { fn f() {} } fn main() { } //~ E0592
//# o50_tail_unsized
struct U([u8]); struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<U> { fn f() {} } fn main() { }
//# o51_tail_generic
struct U<T: ?Sized>(T); struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<U<[u8]>> { fn f() {} } fn main() { }
//# o52_path
struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<std::path::Path> { fn f() {} } fn main() { }
//# o53_dynarg
struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<dyn Fn()> { fn f() {} } fn main() { }
//# o54_vec
struct S<T: ?Sized>(Box<T>); impl<T> S<T> { fn f() {} } impl S<Vec<u8>> { fn f() {} } fn main() { } //~ E0592
//# o55_three
struct S; impl S { fn f() {} } impl S { fn f() {} } impl S { fn f() {} } fn main() { } //~ E0592 E0592 E0592
//# o56_typestate
use std::marker::PhantomData; struct Open; struct Closed; struct D<St>(PhantomData<St>); impl D<Open> { fn t(self) -> D<Closed> { D(PhantomData) } } impl D<Closed> { fn t(self) -> D<Open> { D(PhantomData) } } impl<St> D<St> { fn new() -> Self { D(PhantomData) } } fn main() { }
//# o57_macro20
#![feature(decl_macro)]
macro m() { impl S { fn f() {} } } struct S; m!(); m!(); fn main() { }
//# o58_macro_ident
macro_rules! m { ($f:ident) => { impl S { fn $f() {} } } } struct S; m!(a); m!(b); m!(a); fn main() { } //~ E0592
//# o59_cfg
struct S; #[cfg(any())] impl S { fn f() {} } #[cfg(all())] impl S { fn f() {} } fn main() { }
//# o60_cfg_item
struct S; impl S { #[cfg(any())] fn f() {} } impl S { fn f() {} } fn main() { }
//# o61_two_structs
mod a { pub struct S; impl S { pub fn f() {} } } mod b { pub struct S; impl S { pub fn f() {} } } fn main() { }
//# o62_block_types
fn a() { struct S; impl S { fn f() {} } } fn b() { struct S; impl S { fn f() {} } } fn main() { }
//# o63_int_uint
struct S<T>(T); impl S<i32> { fn f() {} } impl S<u32> { fn f() {} } impl S<f32> { fn f() {} } impl S<usize> { fn f() {} } impl S<char> { fn f() {} } fn main() { }
//# o64_where_self
struct S<T>(T); impl<T> S<T> where Self: Copy { fn f() {} } impl S<u8> { fn f() {} } fn main() { }
//# o65_ptr
struct S<T>(T); impl S<*const u8> { fn f() {} } impl S<*mut u8> { fn f() {} } impl<T> S<*const T> { fn g() {} } impl<T> S<*mut T> { fn g() {} } fn main() { }
//# o66_sized_param_ty
struct S<T: ?Sized>(Box<T>); impl<T> S<[T]> { fn f() {} } impl<T> S<T> { fn f() {} } fn main() { }
//# o67_two_items
struct S; impl S { fn f() {} const G: u8 = 1; } impl S { const G: u8 = 1; fn f() {} } fn main() { } //~ E0592 E0592
//# o68_default_arg
struct S<T = u8>(T); impl S { fn f() {} } impl S<u8> { fn f() {} } fn main() { } //~ E0592
//# o69_default_arg_diff
struct S<T = u8>(T); impl S { fn f() {} } impl S<u16> { fn f() {} } fn main() { }
//# o70_box_dyn_life
trait T {} struct S<X>(X); impl S<Box<dyn T>> { fn f() {} } impl<'a> S<Box<dyn T + 'a>> { fn f() {} } fn main() { } //~ E0592
//# o71_blanket_local
trait Tr {} impl<T: Copy> Tr for T {} struct S<T>(T); impl<T: Tr> S<T> { fn f() {} } impl S<u8> { fn f() {} } fn main() { } //~ E0592
//# o73_blanket_local_not2
trait Tr {} impl<T: Copy> Tr for T {} struct N; struct S<T>(T); impl<T: Tr> S<T> { fn f() {} } impl S<N> { fn f() {} } fn main() { }
//# o74_concrete_infer
trait Tr {} impl Tr for Vec<u8> {} trait Q {} struct S<T>(T); impl<T> S<Vec<T>> where Vec<T>: Tr, T: Q { fn f() {} } impl<T> S<T> { fn f() {} } fn main() { }
