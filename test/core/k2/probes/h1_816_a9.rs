// h1 (queue 827): 816's review H1, its input: a9.c (816's review's probe, quoted in
// the header of h2) printed by 0d4424a8b's c2r (S=2 V=2 of 4: `fn lo_of` and `fn set_get` safe, reading a union's member
// through an anonymous member, `w.__anon_0.lo`), which ran equal to ci with every Arbace judge passing; rustc refuses it.
// Run as c2r's judge runs it: K2_STD=1 (std-linked: printf's variadic stub fails codegen otherwise, G7) and
// RF_DENY_LINTS=unsafe_op_in_unsafe_fn.
// expect: refused E0133: access to union field is unsafe and requires unsafe block
#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
    fn printf(_: *mut i8, ...) -> i32;
}
#[panic_handler]
fn c2r_panic(_: &core::panic::PanicInfo) -> ! {
    unsafe {
        abort()
    }
}
#[repr(C)]
#[derive(Clone, Copy)]
union word {
    __anon_0: anon6,
    all: u32,
}
const _: () = assert!(
    core::mem::size_of::<word>() == 4 && core::mem::align_of::<word>() == 4 && core::mem::offset_of!(word, __anon_0) == 0 && core::mem::offset_of!(word, all) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
union anon3 {
    __anon_0: anon7,
    f: f32,
}
const _: () = assert!(
    core::mem::size_of::<anon3>() == 4 && core::mem::align_of::<anon3>() == 4 && core::mem::offset_of!(anon3, __anon_0) == 0 && core::mem::offset_of!(anon3, f) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
struct T {
    tag: i32,
    __anon_0: anon9,
}
const _: () = assert!(
    core::mem::size_of::<T>() == 8 && core::mem::align_of::<T>() == 4 && core::mem::offset_of!(
        T,
        tag
    ) == 0 && core::mem::offset_of!(T, __anon_0) == 4
);
#[repr(C)]
#[derive(Clone, Copy)]
struct anon6 {
    lo: u16,
    hi: u16,
}
const _: () = assert!(
    core::mem::size_of::<anon6>() == 4 && core::mem::align_of::<anon6>() == 2 && core::mem::offset_of!(anon6, lo) == 0 && core::mem::offset_of!(anon6, hi) == 2
);
#[repr(C)]
#[derive(Clone, Copy)]
struct anon7 {
    a: i32,
}
const _: () = assert!(
    core::mem::size_of::<anon7>() == 4 && core::mem::align_of::<anon7>() == 4 && core::mem::offset_of!(anon7, a) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
union anon9 {
    i: i32,
    f: f32,
}
const _: () = assert!(
    core::mem::size_of::<anon9>() == 4 && core::mem::align_of::<anon9>() == 4 && core::mem::offset_of!(anon9, i) == 0 && core::mem::offset_of!(anon9, f) == 0
);
static STR_0: [u8; 10] = *b"%d %d %d\n\0";
fn lo_of(v: u32) -> i32 {
    let w: word = word { all: v };
    w.__anon_0.lo as i32
}
fn set_get(x: i32) -> i32 {
    let mut u: anon3 = anon3 { __anon_0: anon7 { a: x } };
    u.__anon_0.a = u.__anon_0.a.wrapping_add(1);
    u.__anon_0.a
}
unsafe fn tagged(x: i32) -> i32 {
    let t: T = T { tag: 1, __anon_0: anon9 { i: x } };
    unsafe {
        t.__anon_0.i
    }.wrapping_add(t.tag)
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    {
        let c2r_a1 = unsafe {
            tagged(5)
        };
        let c2r_a2 = set_get(4);
        unsafe {
            printf(&raw const STR_0 as *mut i8, lo_of(305419896), c2r_a2, c2r_a1)
        }
    };
    0
}
