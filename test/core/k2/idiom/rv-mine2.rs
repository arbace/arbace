static mut CS: [i8; 16] = [0; 16];
#[repr(C)]
#[derive(Clone, Copy)]
struct Pair {
    x: i32,
    y: i32,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct Hl {
    lo: u16,
    hi: u16,
}
#[repr(C)]
#[derive(Clone, Copy)]
union Wd {
    w: u32,
    h: Hl,
}
#[repr(C)]
#[derive(Clone, Copy)]
struct Wrap {
    __anon_0: Wd,
    k: i32,
}
unsafe fn shapes(k: i32, pp: *mut Pair, ip: *mut i32) -> i64 {
    unsafe { (*pp).y = (*pp).y.wrapping_add(10) }
    unsafe { *ip.wrapping_add(2usize) = 30 }
    (unsafe { &raw mut (*&raw mut CS)[k as usize] } as usize as i64)
        - (unsafe { &raw mut CS as *mut i8 } as usize as i64)
}
fn anon(mut w: Wrap) -> u32 {
    unsafe { w.__anon_0.h.hi = 43981 };
    unsafe { w.__anon_0.w }
}
