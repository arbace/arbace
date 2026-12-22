// h2 (queue 827): 816's review H1 fixed: a9.c printed by this branch's c2r, H1 fixed at 5b08d20bf (S=0 V=4 of 4, each
// union read in an unsafe block of its own). a9.c, 816's review's probe:
//   union word { struct { unsigned short lo, hi; }; unsigned all; };
//   static int lo_of(unsigned v) { union word w = { .all = v }; return w.lo; }
//   static int set_get(int x) { union { struct { int a; }; float f; } u = { .a = x }; u.a += 1; return u.a; }
//   struct T { int tag; union { int i; float f; }; };
//   static int tagged(int x) { struct T t = { 1, { x } }; return t.i + t.tag; }
//   int main(void) { printf("%d %d %d\n", lo_of(0x12345678u), set_get(4), tagged(5)); return 0; }
// Run as c2r's judge runs it: K2_STD=1 (std-linked: printf's variadic stub fails codegen otherwise, G7) and
// RF_DENY_LINTS=unsafe_op_in_unsafe_fn.
// expect: ready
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
    __anon_0: word__anon_0,
    all: u32,
}
const _: () = assert!(
    core::mem::size_of::<word>() == 4 && core::mem::align_of::<word>() == 4 && core::mem::offset_of!(word, __anon_0) == 0 && core::mem::offset_of!(word, all) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
union anon_261529ed {
    __anon_0: anon_261529ed__anon_0,
    f: f32,
}
const _: () = assert!(
    core::mem::size_of::<anon_261529ed>() == 4 && core::mem::align_of::<anon_261529ed>() == 4 && core::mem::offset_of!(anon_261529ed, __anon_0) == 0 && core::mem::offset_of!(anon_261529ed, f) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
struct T {
    tag: i32,
    __anon_0: T__anon_0,
}
const _: () = assert!(
    core::mem::size_of::<T>() == 8 && core::mem::align_of::<T>() == 4 && core::mem::offset_of!(
        T,
        tag
    ) == 0 && core::mem::offset_of!(T, __anon_0) == 4
);
#[repr(C)]
#[derive(Clone, Copy)]
struct word__anon_0 {
    lo: u16,
    hi: u16,
}
const _: () = assert!(
    core::mem::size_of::<word__anon_0>() == 4 && core::mem::align_of::<word__anon_0>() == 2 && core::mem::offset_of!(word__anon_0, lo) == 0 && core::mem::offset_of!(word__anon_0, hi) == 2
);
#[repr(C)]
#[derive(Clone, Copy)]
struct anon_261529ed__anon_0 {
    a: i32,
}
const _: () = assert!(
    core::mem::size_of::<anon_261529ed__anon_0>() == 4 && core::mem::align_of::<anon_261529ed__anon_0>() == 4 && core::mem::offset_of!(anon_261529ed__anon_0, a) == 0
);
#[repr(C)]
#[derive(Clone, Copy)]
union T__anon_0 {
    i: i32,
    f: f32,
}
const _: () = assert!(
    core::mem::size_of::<T__anon_0>() == 4 && core::mem::align_of::<T__anon_0>() == 4 && core::mem::offset_of!(T__anon_0, i) == 0 && core::mem::offset_of!(T__anon_0, f) == 0
);
static STR_0: [u8; 10] = *b"%d %d %d\n\0";
unsafe fn lo_of(v: u32) -> i32 {
    let w: word = word { all: v };
    (unsafe {
        w.__anon_0.lo
    }) as i32
}
unsafe fn set_get(x: i32) -> i32 {
    let mut u: anon_261529ed = anon_261529ed { __anon_0: anon_261529ed__anon_0 { a: x } };
    unsafe {
        u.__anon_0.a = u.__anon_0.a.wrapping_add(1)
    }
    unsafe {
        u.__anon_0.a
    }
}
unsafe fn tagged(x: i32) -> i32 {
    let t: T = T { tag: 1, __anon_0: T__anon_0 { i: x } };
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
        let c2r_a2 = unsafe {
            set_get(4)
        };
        unsafe {
            printf(&raw const STR_0 as *mut i8, lo_of(305419896), c2r_a2, c2r_a1)
        }
    };
    0
}
