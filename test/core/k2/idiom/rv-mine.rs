#![no_std]
#![no_main]
unsafe extern "C" {
    fn abort() -> !;
}
mod c2r_rt {
    pub fn vla(p: *mut u8, n: usize, s: usize) -> *mut u8 {
        p.wrapping_add(n.wrapping_mul(s))
    }
}
#[repr(C)]
#[derive(Clone, Copy)]
union Num {
    i: i64,
    d: f64,
    b: [u8; 8],
}
static mut TOTAL: i64 = 0;
static NAMES: [u8; 3] = *b"ab\0";
static mut PTR: *mut i32 = core::ptr::null_mut::<i32>();
unsafe fn tally(v: i64) {
    unsafe { (&raw mut TOTAL).write((&raw const TOTAL).read().wrapping_add(v)) }
}
fn bits(x: f64) -> i64 {
    let mut n: Num = Num { i: 0 };
    unsafe { n.d = x };
    unsafe { n.b[0] = 1 };
    unsafe { n.i }
}
unsafe fn step(p: *mut i32, n: i32) -> i32 {
    let mut st: u32 = 0;
    let mut acc: i32 = 0;
    'go_done: {
        'd: loop {
            match st {
                0 => {
                    acc = acc.wrapping_add(unsafe { *p.wrapping_add(n as usize) });
                    st = 1;
                    continue 'd;
                }
                1 => {
                    if acc > 10 {
                        break 'go_done;
                    }
                    st = 0;
                    continue 'd;
                }
                _ => break 'd,
            }
        }
        unsafe {
            tally(acc as i64);
            unsafe { abort() }
        }
    }
    acc
}
unsafe fn esc(cb: Option<unsafe extern "C" fn(i32) -> i32>, x: i32) -> i32 {
    let mut slot: i32 = x;
    let p: *mut u8 = &raw mut slot as *mut u8;
    let q: *mut i32 = p as usize as *mut i32;
    if q.is_null() {
        return 0;
    }
    match cb {
        Some(g) => unsafe { g(*q) },
        None => -1,
    }
}
fn use_vla(n: usize) -> i32 {
    let mut buf: [i32; 4] = [0; 4];
    let v: *mut i32 = unsafe { c2r_rt::vla(&raw mut buf as *mut u8, n, 4) as *mut i32 };
    unsafe { *v.add(1) }
}
fn cmp3(a: i32, b: i32, c: u32) -> i32 {
    let m: bool = a < b && b < 10 && !(c >> 2 == 0);
    if m {
        return -(a ^ b);
    } else if c > 3 {
        return (a | b) & 7;
    } else {
        return 0;
    }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 {
    unsafe { step(core::ptr::null_mut::<i32>(), 0) }
}
