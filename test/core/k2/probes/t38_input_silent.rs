#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// t38 (rust-front-left-1223, the types check; run with RF_CHECK_TYPES=1): t36's and t37's legal twins: the type named, a cast, a let between, `*const` all the way, a coercion of the argument itself.
// expect: ready
unsafe fn rd<T: Copy>(p: *const T) -> T { unsafe { *p } }
fn rf<T: Copy>(p: &T) -> T { *p }
fn id<T>(t: T) -> T { t }
fn g(p: *const i32) -> i32 { unsafe { *p } }
fn h(p: &i32) -> i32 { *p }
fn f(x: i32) -> i32 { let mut v = x; let mut p: *mut i32 = &raw mut v; let c: *const i32 = p; let pp: *mut *mut i32 = &raw mut p;
    let a = unsafe { *rd(rd::<*mut *mut i32>(&raw const pp)) + *rd(&raw const c) + *rd(rd(&raw const pp) as *const *mut i32) };
    let t = rf(&p); let b = g(t) + g(rf(&p) as *const i32) + g(rf(&c)) + g(id(p)) + g(id(id(p)));
    let o: Option<*const i32> = Some(p); let q: *const i32 = id(p); let m = &mut v; let d = h(id(m)); let e: &i32 = id(id(m));
    if a == 3 * x && b == 5 * x && d == *e && o.is_some() && !q.is_null() { 0 } else { 1 } }
#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 { f(argc) }
