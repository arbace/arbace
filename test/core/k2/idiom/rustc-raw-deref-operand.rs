// rv-k2-idiom-2 (k2-idiom-1222 at ff5ed17c31, SPEC §15.6.1): does `&raw mut *E` need `unsafe` when E is a block expression
// or a method call (c2r's c-order-core / c2r-incdec prints, c2r-dispatch's duff, c2r-pointers, compcert/bisect.c)?
// idiom answers "no unsafe operation; the block unnecessary" for each (14 of the record's 89 unused-unsafe).
// The ground truth so far: q's data/rv-k2-idiom/for-rustc/idiom-q.txt, q3_raw_deref_field `unsafe { &raw const *s.p }`
// "unnecessary `unsafe` block" (a field operand); 827's n13 `&raw const **pp` E0133 (the operand's own deref is walked).
// Expected from rustc 1.99.1: four warnings "unnecessary `unsafe` block" (unused_unsafe), at blk, meth, name, blk_assign;
// no error. Any E0133 or a missing warning contradicts idiom.
#![no_std]
pub unsafe fn blk(mut to: *mut i8) -> *mut i8 {
    unsafe { &raw mut *{ let t = to; to = to.wrapping_add(1usize); t } }
}
pub unsafe fn meth(beta: *mut f64) -> *mut f64 {
    unsafe { &raw mut *beta.wrapping_add(0usize) }
}
pub unsafe fn name(v: *mut f64) -> *mut f64 {
    unsafe { &raw mut *v }
}
pub unsafe fn blk_assign(mut p: *mut i32, i: i32) -> *mut i32 {
    unsafe { &raw mut *p.wrapping_add({ let t = i.wrapping_add(1); t } as usize) }
}
