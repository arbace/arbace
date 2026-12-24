// b130 (rust-refuse-2-1223; rustc's output): the tags' sizes and signs of enums with a negative discriminant, a `match` of two arms at -1, a niche in one
// expect: ready
// expect: prints 2 1 2 2 4 1 4 2 1 -10 200 -10 127 -10 255 -1290 1 -10 40000 -70 -2 -10 3 1 4 77 
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn ph(_: &core::panic::PanicInfo) -> ! { loop {} }
unsafe extern "C" { fn printf(f: *const u8, ...) -> i32; }
fn p(x: i64) { unsafe { printf(c"%lld ".as_ptr() as *const u8, x); } }
fn sz<T>(_: &T) -> i64 { size_of::<T>() as i64 }
#[derive(Clone, Copy)] enum A { X = -1, Y = 200 } #[derive(Clone, Copy)] enum B { X = -1, Y = 127 } #[derive(Clone, Copy)] enum C { X = -1, Y = 255 } #[derive(Clone, Copy)] enum D { X = -129, Y = 1 } #[derive(Clone, Copy)] enum E { X = -1, Y = 40000 } #[derive(Clone, Copy)] enum F { X = -7 , Y = -2 } #[derive(Clone, Copy)] #[repr(C)] enum G { X = -1, Y = 3 } #[derive(Clone, Copy)] #[repr(i8)] enum H { X(u8) = -1, Y = 3 }
macro_rules! t { ($($f:ident $t:ident $v:literal),*) => { $(#[inline(never)] fn $f(x: $t) -> i64 { match x { $t::X => x as i64 * 10, $t::Y => x as i64 } })* } }
t!(a A 1, b B 1, c C 1, d D 1, e E 1, f F 1, g G 1);
fn s<T>() -> i64 { core::mem::size_of::<T>() as i64 } fn h(x: H) -> i64 { match x { H::X(n) => n as i64, H::Y => 77 } }
#[unsafe(no_mangle)]
pub extern "C" fn main() -> i32 { p(s::<A>()); p(s::<B>()); p(s::<C>()); p(s::<D>()); p(s::<E>()); p(s::<F>()); p(s::<G>()); p(s::<Option<A>>()); p(s::<Option<F>>());
 p(a(A::X)); p(a(A::Y)); p(b(B::X)); p(b(B::Y)); p(c(C::X)); p(c(C::Y)); p(d(D::X)); p(d(D::Y)); p(e(E::X)); p(e(E::Y)); p(f(F::X)); p(f(F::Y)); p(g(G::X)); p(g(G::Y)); p(match Some(A::X) { Some(A::X) => 1, Some(A::Y) => 2, None => 3 }); p(h(H::X(4))); p(h(H::Y)); 0 }
