#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// rf: overflow-checks
// h4 (doc/core/SPEC.md §15.6.9): a function item or a function pointer called through a Fn trait in a run without a record: its
// FnPtrShim is no body of core's, native-core-plan builds it. Each check its own exit status; rustc 1.99.1 (debug and -O): 0
// expect: status 0
fn double(x: i32) -> i32 { x.wrapping_mul(2) }
fn negate(x: i32) -> i32 { 0 - x }
fn same<T: Copy>(x: T) -> T { x }
struct Meters(i32);
fn once<F: FnOnce(i32) -> i32>(f: F, x: i32) -> i32 { f(x) }
fn twice<F: FnMut(i32) -> i32>(mut f: F, x: i32) -> i32 { let y = f(x); f(y) }
fn both<F: Fn(i32) -> i32>(f: &F, x: i32) -> i32 { f(x).wrapping_add(f(1)) }
fn sum<F: FnOnce(i32, i32) -> i32>(f: F) -> i32 { f(40, 2) }
fn add(a: i32, b: i32) -> i32 { a.wrapping_add(b) }
fn run(mut o: Option<&mut [i32]>, sel: i32) -> i32 {
    // the methods the reference rungs print: as_deref, as_deref_mut (Option::map at DerefMut::deref_mut and Deref::deref)
    o.as_deref_mut().unwrap()[1] = 7;
    if o.as_deref().unwrap()[1] != 7 { return 1; }
    // map at a path to a function: a local one, a generic instance, one of core's
    if Some(21).map(double).unwrap() != 42 { return 2; }
    if Some(5i32).map(same::<i32>).unwrap() != 5 { return 3; }
    if Some(-3i32).map(i32::wrapping_neg).unwrap() != 3 { return 4; }
    // tuple constructors as functions: core's and the program's
    if Some(4).map(Some).unwrap().unwrap() != 4 { return 5; }
    if Some(6).map(Meters).unwrap().0 != 6 { return 6; }
    // a function pointer from a variable
    let f: fn(i32) -> i32 = if sel > 0 { double } else { negate };
    if Some(8).map(f).unwrap() != 16 { return 7; }
    // the program's own generic functions: call_once, call_mut, call; by value and by reference; two arguments
    if once(double, 9) != 18 || once(f, 9) != 18 { return 8; }
    if twice(double, 3) != 12 || twice(f, 3) != 12 { return 9; }
    if both(&double, 4) != 10 || both(&f, 4) != 10 { return 10; }
    if sum(add) != 42 { return 11; }
    // a reference to one, core's impls for &F and &mut F: Fn, FnMut and FnOnce through &F, FnMut and FnOnce through &mut F
    let mut g = f;
    if Some(8).map(&f).unwrap() != 16 || once(&double, 9) != 18 { return 12; }
    if twice(&double, 3) != 12 || both(&&double, 4) != 10 { return 13; }
    if once(&mut g, 9) != 18 || twice(&mut g, 3) != 12 { return 14; }
    0
}
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let mut v = [1, 2, 3];
    run(Some(&mut v[..]), argc)
}
