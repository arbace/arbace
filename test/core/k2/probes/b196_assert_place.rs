// rf: overflow-checks
#![no_std]
#![no_main]

// b196 (rust-run-takes-1224): an Assert's panic says the place of its operation, kept through the passes though they renumber the
// locals its message names (`a[0] += x` in a closure, `a` captured, was at 0:0); and a #[track_caller] method called on what a macro
// made is told the method's name, not another call's place. The handler ends by a write to address 8 at rustc's place (139), by a
// function nobody defines at another (134, the probes' link's abort).
// expect: status 139
unsafe extern "C" { fn at_another() -> !; }

#[panic_handler]
fn panic(i: &core::panic::PanicInfo) -> ! {
    let w = i as *const core::panic::PanicInfo as *const [*const [u32; 6]; 2];
    let l = unsafe { (*w)[1] };
    if unsafe { (*l)[4] } == 33 && unsafe { (*l)[5] } == 29 { unsafe { *(8 as *mut u8) = 1; } }
    unsafe { at_another() }
}

struct S(u32);
impl S {
    #[track_caller]
    fn seen(&self) -> u32 { let l = core::panic::Location::caller() as *const _ as *const [u32; 6]; unsafe { (*l)[4] * 100 + (*l)[5] + self.0 } }
}
macro_rules! made { ($e:expr) => { S($e) }; }

#[unsafe(no_mangle)]
pub extern "C" fn main(argc: i32, _argv: *const *const u8) -> i32 {
    if made!(0).seen() != 2917 { unsafe { at_another() } }
    let mut a = [250u8, 1];
    let x = argc as u8;

    let mut add = |x: u8| { a[0] += x * 6; };
    add(x);
    a[1] as i32 + 20
}
