#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t00 (queue 875, the types check; run with RF_CHECK_TYPES=1): what the check must leave alone: diverging values, coercions (reborrow, `&mut T` to `*mut T`, `*mut T` to `*const T`, a function item to a pointer, unsizing), open types, generics, closures.
// expect: ready
struct P { a: i32, b: *const i32 }
fn stop() -> ! { loop {} }
fn never(x: i32) -> i32 { if x > 100 { stop() } x }
fn tail(x: i32) -> i32 { if x > 100 { return 1; } else if x > 90 { stop() } else { return x } }
fn arms(x: i32) -> i32 { let y = match x { 0 => 7, 1 => return 8, 2 => stop(), _ => x }; y }
fn brk(x: i32) -> i32 { let mut i = x; loop { i += 1; if i > 5 { break i; } } }
fn raw(p: *const i32) -> i32 { unsafe { *p } }
fn rawm(p: *mut i32) { unsafe { *p = 5 } }
fn sum(s: &[i32]) -> i32 { let mut t = 0; let mut i = 0usize; while i < s.len() { t += s[i]; i += 1; } t }
fn twice(f: fn(i32) -> i32, x: i32) -> i32 { f(f(x)) }
fn inc(x: i32) -> i32 { x + 1 }
fn id<T>(x: T) -> T { x }
fn pick<'a>(a: &'a mut i32) -> &'a mut i32 { a }
fn opt(f: Option<fn(i32) -> i32>) -> i32 { match f { Some(g) => g(1), None => 0 } }
static T: [Option<fn(i32) -> i32>; 2] = [Some(inc), None];
fn unit(x: i32) { if x > 3 { return; } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { let mut v = 3; rawm(&mut v); let m = &raw mut v; let a = raw(m) + raw(&v); let r = pick(&mut v); *r += 1; let q: *const i32 = m;
    let same = q == m; let n = sum(&[1, 2, 3]) + twice(inc, 4) + id(2) + id::<i32>(3) + opt(T[0]) + opt(T[1]); let p = P { a: 1, b: m };
    let sh = 1i32 << 3u8; let z = -(argc as i64) as i32; unit(a); let c = |x: i32| x + 1; let w = c(1) + p.a + raw(p.b);
    let t = (1u8, 'c'); let k = t.1 as u32 + t.0 as u32; let fl = argc as f64 + 0.5;
    if same && a == 10 { never(n) + arms(1) + brk(0) + tail(2) + sh + z + w + k as i32 + fl as i32 - n - 24 - 99 } else { 1 } }
