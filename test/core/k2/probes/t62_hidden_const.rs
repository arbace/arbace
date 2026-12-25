// t62 (rust-ctor-cast-1224): a type hidden behind `impl Trait` that names its function's const parameter, at two instances: a closure that
// captures and one that does not, an array's length, a closure within a closure, an iterator's adapter, one hidden type captured by another
// expect: status 0
#![no_std]
#![no_main]
#![allow(warnings)]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }
macro_rules! ck { ($($n:literal $a:expr, $b:expr;)*) => { $( if $a != $b { return $n; } )* } }
fn mk<const K: i32>(a: i32) -> impl Fn(i32) -> i32 + Copy { move |x| x * K + a } fn no<const K: i32>() -> impl Fn(i32) -> i32 { |x| x * K }
fn ar<const K: usize>() -> impl Fn(u8) -> [u8; K] { |x| [x; K] } struct W<T, const N: usize>([T; N]); impl<T, const N: usize> W<T, N> { fn n(&self) -> usize { N } }
trait Num { fn n(&self) -> usize; } impl<T, const N: usize> Num for W<T, N> { fn n(&self) -> usize { N * 10 + core::mem::size_of::<T>() } }
fn w<T: Copy, const N: usize>(t: T) -> impl Num { W([t; N]) } fn both<const A: i32, T: Fn(i32) -> i32, const B: i32>(f: T) -> impl Fn(i32) -> i32 { let g = mk::<A>(B); move |x| f(g(x)) }
fn ne<const K: i32>() -> impl Fn(i32) -> i32 { |x| { let g = |y: i32| y * K + x; g(x) + (|| K)() } } fn it<const K: u8>(n: u8) -> impl Iterator<Item = u8> { (0..n).map(|x| x * K) }
fn sum<I: Iterator<Item = u8>>(i: I) -> u8 { let mut t = 0; for x in i { t += x; } t }
#[unsafe(no_mangle)]
pub extern "C" fn main(c: i32, _v: *const *const u8) -> i32 {
    ck! { 1 mk::<3>(1)(c + 1), 7; 2 mk::<5>(2)(c + 1), 12; 3 no::<3>()(c), 3; 4 no::<7>()(c), 7; 5 ar::<3>()(c as u8).len(), 3; 6 ar::<2>()(c as u8)[1], 1;
        7 w::<u16, 4>(1).n(), 42; 8 w::<u8, 3>(1).n(), 31; 9 both::<2, _, 1>(mk::<3>(4))(c), 13; 10 both::<4, _, 3>(no::<2>())(c), 14; 11 core::mem::size_of_val(&w::<u16, 5>(1)), 10;
        12 ne::<3>()(c + 1), 11; 13 ne::<5>()(c + 1), 17; 14 sum(it::<2>(4)), 12; 15 sum(it::<3>(4)), 18; }
    0
}
