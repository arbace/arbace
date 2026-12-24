#![no_std]
#![no_main]

// b195 (rust-run-takes-1224): the places Location::caller() and a panic say. A #[track_caller] function as a pointer or in a
// vtable is its ReifyShim, whose call is placed at the function itself; a virtual call passes its own place when the trait's
// method is #[track_caller] (the impl's read an argument never passed). Status 21: every place
// rustc's; 1 to 11: the first wrong one's number.
// expect: status 21
use core::panic::Location;

#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! {
    loop {}
}

type P = u32;

fn here(l: &Location) -> P { let w = l as *const Location as *const [u32; 6]; unsafe { (*w)[4] * 100 + (*w)[5] } }

#[track_caller]
fn plain() -> P { here(Location::caller()) }

#[track_caller]
pub fn generic<A>(_: A) -> P { here(Location::caller()) }

trait T {
    #[track_caller]
    fn told(&self) -> P;
    fn untold(&self) -> P;
    #[track_caller]
    fn given(&self) -> P { here(Location::caller()) }
}

struct S;

impl T for S {
    fn told(&self) -> P { here(Location::caller()) }
    #[track_caller]
    fn untold(&self) -> P { here(Location::caller()) }
}

fn call<F: Fn() -> P>(f: F) -> P { f() }

#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    let p: fn() -> P = plain;
    if p() != 2101 { return 1; }
    let g: fn(u8) -> P = generic;
    if g(argc as u8) != 2401 { return 2; }
    let d: &dyn T = &S;
    if d.told() != 5110 { return 3; }
    if d.untold() != 3905 { return 4; }
    if d.given() != 5310 { return 5; }
    if S.untold() != 5410 { return 6; }
    let m: fn(&S) -> P = S::untold;
    if m(&S) != 3905 { return 7; }
    let v: for<'a> fn(&'a (dyn T + 'static)) -> P = <dyn T as T>::told;
    if v(&S) != 2805 { return 8; }
    if plain() != 5908 { return 9; }
    let t: fn(&S) -> P = S::told;
    if t(&S) != 3705 { return 10; }
    if call(p) != 2101 { return 11; }
    argc + 20
}
