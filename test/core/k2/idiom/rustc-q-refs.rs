// static_mut_refs (rustc's, edition 2024) against idiom's static-mut-ref rule (`(& p)` or `(&mut p)` whose place stands on a
// static mut). Beside each: idiom's verdict today.
#![allow(dead_code, unused_unsafe)]
#![warn(static_mut_refs)]
#[repr(C)]
#[derive(Clone, Copy)]
pub struct P { pub f: i32, pub a: [i32; 2] }
static mut S: i32 = 0;
static mut SA: [i32; 4] = [0; 4];
static mut SP: P = P { f: 0, a: [0, 0] };
pub unsafe fn r1_ref() -> i32 { unsafe { let r = &S; *r } }                  // idiom: a finding
pub unsafe fn r2_ref_field() -> i32 { unsafe { let r = &SP.f; *r } }          // idiom: a finding
pub unsafe fn r3_ref_index() -> i32 { unsafe { let r = &SA[1]; *r } }         // idiom: a finding
pub unsafe fn r4_autoref_len() -> usize { unsafe { SA.len() } }               // idiom: none (a method's autoref)
pub unsafe fn r5_autoref_iter() -> i32 { unsafe { SA.iter().sum() } }         // idiom: none
pub unsafe fn r6_by_value() -> i32 { unsafe { S.wrapping_add(1) } }           // idiom: none (by value: no reference)
pub unsafe fn r7_index_read() -> i32 { unsafe { SA[1] } }                     // idiom: none (no reference)
pub unsafe fn r8_raw() -> *mut i32 { &raw mut S }                             // idiom: none
pub unsafe fn r9_paren_ref() -> i32 { unsafe { let r = &(S); *r } }           // idiom: a finding (through :paren)
