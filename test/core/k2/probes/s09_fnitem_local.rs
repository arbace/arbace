#![no_std]
#![no_main]
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { loop {} }

// s09 (G9, compcert's perlin as c2r prints it): a function item called through a local of its own type, not a constant: rustc's
// collector takes the callee by `func.ty(body)`, so `init` is a mono item of the crate; the front's collector took constants
// alone, and refused the module ("a local instance not collected"). The local's three shapes: a `let`, c2r's
// `match Some(init) { Some(g1) => g1(), None => .. }`, and a core method's item (an upstream instance); the code the first
// failing check
static mut N: i32 = 0;
unsafe extern "C" fn init() { unsafe { N = N.wrapping_add(7); } }
fn twice(x: i32) -> i32 { x.wrapping_mul(2) }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    let g = init;
    unsafe { g() };
    if unsafe { N } != 7 { return 1; }
    match Some(init) { Some(g1) => unsafe { g1() }, None => return 2 }
    if unsafe { N } != 14 { return 3; }
    let t = twice;
    if t(21) != 42 { return 4; }
    let w = i32::wrapping_sub;
    if w(i32::MIN, 1) != i32::MAX { return 5; }
    0
}
