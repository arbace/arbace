// rust-dup-1222: small programs, each from its `//# NAME` line on, a crate of its own, with rustc 1.99.1's resolution of every path
// (tools/rsdump's --resolve) in its `//= ` lines, which the front's must equal
//# s01_ed2015_own_vs_root
// rf: edition 2015
mod foo { pub fn x() -> i32 { 1 } }
mod c { mod foo { pub fn x() -> i32 { 2 } } use foo as g; pub fn f() -> i32 { g::x() } }
fn main() { std::process::exit(c::f()); }
//= (res [2 25 2 28] [(prim "i32")])
//= (res [3 33 3 36] [(prim "i32")])
//= (res [3 49 3 52] [(local-def "Mod" [2 5 2 8])])
//= (res [3 73 3 76] [(prim "i32")])
//= (res [3 79 3 83] [(local-def "Fn" [2 18 2 19])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 66 3 67])])
//# s02_ed2015_fn
// rf: edition 2015
fn v() -> i32 { 1 }
mod c { fn v() -> i32 { 2 } use v as w; pub fn f() -> i32 { w() } }
fn main() { std::process::exit(c::f()); }
//= (res [2 11 2 14] [(prim "i32")])
//= (res [3 19 3 22] [(prim "i32")])
//= (res [3 33 3 34] [(local-def "Fn" [2 4 2 5])])
//= (res [3 55 3 58] [(prim "i32")])
//= (res [3 61 3 62] [(local-def "Fn" [2 4 2 5])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 48 3 49])])
//# s03_ed2015_prelude
// rf: edition 2015
fn drop(x: i32) -> i32 { x } struct Vec;
mod c { use drop as d; use Vec as V; pub fn f() -> i32 { let _ = V; d(1) } }
fn main() { std::process::exit(c::f()); }
//= (res [2 12 2 15] [(prim "i32")])
//= (res [2 20 2 23] [(prim "i32")])
//= (res [2 26 2 27] [(local [2 9 2 10])])
//= (res [3 13 3 17] [(local-def "Fn" [2 4 2 8])])
//= (res [3 28 3 31] [(local-def "Ctor(Struct, Const)" [2 37 2 40]) (local-def "Struct" [2 37 2 40])])
//= (res [3 52 3 55] [(prim "i32")])
//= (res [3 66 3 67] [(local-def "Ctor(Struct, Const)" [2 37 2 40])])
//= (res [3 69 3 70] [(local-def "Fn" [2 4 2 8])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 45 3 46])])
//# s04_ed2015_plain
// rf: edition 2015
fn v() -> i32 { 1 } struct S; mod c { use v; use S; use v as w; pub fn f() -> i32 { let _ = S; v() + w() } pub mod d { use v; pub fn f() -> i32 { v() } } }
fn main() { std::process::exit(c::f() + c::d::f()); }
//= (res [2 11 2 14] [(prim "i32")])
//= (res [2 43 2 44] [(local-def "Fn" [2 4 2 5])])
//= (res [2 50 2 51] [(local-def "Ctor(Struct, Const)" [2 28 2 29]) (local-def "Struct" [2 28 2 29])])
//= (res [2 57 2 58] [(local-def "Fn" [2 4 2 5])])
//= (res [2 79 2 82] [(prim "i32")])
//= (res [2 93 2 94] [(local-def "Ctor(Struct, Const)" [2 28 2 29])])
//= (res [2 96 2 97] [(local-def "Fn" [2 4 2 5])])
//= (res [2 102 2 103] [(local-def "Fn" [2 4 2 5])])
//= (res [2 124 2 125] [(local-def "Fn" [2 4 2 5])])
//= (res [2 141 2 144] [(prim "i32")])
//= (res [2 147 2 148] [(local-def "Fn" [2 4 2 5])])
//= (res [3 13 3 31] [(def "Fn" "std::process::exit")])
//= (res [3 32 3 36] [(local-def "Fn" [2 72 2 73])])
//= (res [3 41 3 48] [(local-def "Fn" [2 134 2 135])])
//# t01_ed2018_own
// rf: edition 2018
mod foo { pub fn x() -> i32 { 1 } }
mod c { mod foo { pub fn x() -> i32 { 2 } } use foo as g; pub fn f() -> i32 { g::x() } }
fn main() { std::process::exit(c::f()); }
//= (res [2 25 2 28] [(prim "i32")])
//= (res [3 33 3 36] [(prim "i32")])
//= (res [3 49 3 52] [(local-def "Mod" [3 13 3 16])])
//= (res [3 73 3 76] [(prim "i32")])
//= (res [3 79 3 83] [(local-def "Fn" [3 26 3 27])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 66 3 67])])
//# t02_ed2018_fn
// rf: edition 2018
fn v() -> i32 { 1 }
mod c { fn v() -> i32 { 2 } use v as w; pub fn f() -> i32 { w() } }
fn main() { std::process::exit(c::f()); }
//= (res [2 11 2 14] [(prim "i32")])
//= (res [3 19 3 22] [(prim "i32")])
//= (res [3 33 3 34] [(local-def "Fn" [3 12 3 13])])
//= (res [3 55 3 58] [(prim "i32")])
//= (res [3 61 3 62] [(local-def "Fn" [3 12 3 13])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 48 3 49])])
//# t03_ed2018_prelude
// rf: edition 2018
fn drop(x: i32) -> i32 { x } struct Vec;
mod c { use drop as d; use Vec as V; pub fn f() -> i32 { let v: V<u8> = V::new(); d(v); 1 } }
fn main() { std::process::exit(c::f()); }
//= (res [2 12 2 15] [(prim "i32")])
//= (res [2 20 2 23] [(prim "i32")])
//= (res [2 26 2 27] [(local [2 9 2 10])])
//= (res [3 13 3 17] [(def "Fn" "core::mem::drop")])
//= (res [3 28 3 31] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 52 3 55] [(prim "i32")])
//= (res [3 65 3 70] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 67 3 69] [(prim "u8")])
//= (res [3 73 3 74] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 83 3 84] [(def "Fn" "core::mem::drop")])
//= (res [3 85 3 86] [(local [3 62 3 63])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 45 3 46])])
//# s05_ed2018_own
// rf: edition 2018
fn v() -> i32 { 1 }
mod c { fn v() -> i32 { 2 } use v as w; pub fn f() -> i32 { w() } }
fn main() { std::process::exit(c::f()); }
//= (res [2 11 2 14] [(prim "i32")])
//= (res [3 19 3 22] [(prim "i32")])
//= (res [3 33 3 34] [(local-def "Fn" [3 12 3 13])])
//= (res [3 55 3 58] [(prim "i32")])
//= (res [3 61 3 62] [(local-def "Fn" [3 12 3 13])])
//= (res [4 13 4 31] [(def "Fn" "std::process::exit")])
//= (res [4 32 4 36] [(local-def "Fn" [3 48 3 49])])
//# t04_ed2015_blocks
// rf: edition 2015
mod foo { pub fn x() -> i32 { 1 } pub mod k { pub fn y() -> i32 { 3 } } }
fn v() -> i32 { 1 }
mod c { pub mod foo { pub fn z() {} } fn v() {} pub fn f() -> i32 { fn v() {} mod foo {} { use v as w; use foo::x; use foo::k; w() + x() + k::y() + ::v() + ::foo::x() } } pub use self::foo::z; }
use c::*;
fn main() { z(); std::process::exit(c::f()); }
//= (res [2 25 2 28] [(prim "i32")])
//= (res [2 61 2 64] [(prim "i32")])
//= (res [3 11 3 14] [(prim "i32")])
//= (res [4 63 4 66] [(prim "i32")])
//= (res [4 96 4 97] [(local-def "Fn" [3 4 3 5])])
//= (res [4 108 4 114] [(local-def "Fn" [2 18 2 19])])
//= (res [4 120 4 126] [(local-def "Mod" [2 43 2 44])])
//= (res [4 128 4 129] [(local-def "Fn" [3 4 3 5])])
//= (res [4 134 4 135] [(local-def "Fn" [2 18 2 19])])
//= (res [4 140 4 144] [(local-def "Fn" [2 54 2 55])])
//= (res [4 149 4 152] [(local-def "Fn" [3 4 3 5])])
//= (res [4 157 4 165] [(local-def "Fn" [2 18 2 19])])
//= (res [4 180 4 192] [(local-def "Fn" [4 30 4 31])])
//= (res [5 5 5 6] [(local-def "Mod" [4 5 4 6])])
//= (res [6 13 6 14] [(local-def "Fn" [4 30 4 31])])
//= (res [6 18 6 36] [(def "Fn" "std::process::exit")])
//= (res [6 37 6 41] [(local-def "Fn" [4 56 4 57])])
//# t05_root_over_prelude
struct Option(u8); fn drop(a: u8) -> u8 { a } mod m { pub fn f(a: u8) -> Option<u8> { drop(a); Some(a) } } fn main() { m::f(1); let _ = Option(drop(1)); }
//= (res [1 15 1 17] [(prim "u8")])
//= (res [1 31 1 33] [(prim "u8")])
//= (res [1 38 1 40] [(prim "u8")])
//= (res [1 43 1 44] [(local [1 28 1 29])])
//= (res [1 67 1 69] [(prim "u8")])
//= (res [1 74 1 84] [(def "Enum" "core::option::Option")])
//= (res [1 81 1 83] [(prim "u8")])
//= (res [1 87 1 91] [(def "Fn" "core::mem::drop")])
//= (res [1 92 1 93] [(local [1 64 1 65])])
//= (res [1 96 1 100] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [1 101 1 102] [(local [1 64 1 65])])
//= (res [1 120 1 124] [(local-def "Fn" [1 62 1 63])])
//= (res [1 137 1 143] [(local-def "Ctor(Struct, Fn)" [1 8 1 14])])
//= (res [1 144 1 148] [(local-def "Fn" [1 23 1 27])])
//# q12_ed2015
// rf: edition 2015
mod foo { pub fn x() {} pub struct Vec; }
mod c { pub mod foo { pub fn y() {} } use foo::x; pub fn f() { x(); foo::y(); ::foo::x(); self::foo::y(); let _ = ::std::mem::size_of::<u8>(); } }
mod d { use foo::Vec; use std::collections::HashMap; pub fn f() -> Vec { let _: HashMap<u8, u8> = HashMap::new(); Vec } pub fn g() -> Option<u8> { None } }
struct Option; mod e { use Option as O; pub fn f() -> O { O } use foo; pub fn g() { foo::x(); } }
fn main() { c::f(); d::f(); d::g(); e::f(); e::g(); }
//= (res [3 43 3 49] [(local-def "Fn" [2 18 2 19])])
//= (res [3 64 3 65] [(local-def "Fn" [2 18 2 19])])
//= (res [3 69 3 75] [(local-def "Fn" [3 30 3 31])])
//= (res [3 79 3 87] [(local-def "Fn" [2 18 2 19])])
//= (res [3 91 3 103] [(local-def "Fn" [3 30 3 31])])
//= (res [3 115 3 140] [(def "Fn" "core::mem::size_of")])
//= (res [3 137 3 139] [(prim "u8")])
//= (res [4 13 4 21] [(local-def "Ctor(Struct, Const)" [2 36 2 39]) (local-def "Struct" [2 36 2 39])])
//= (res [4 27 4 52] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [4 68 4 71] [(local-def "Struct" [2 36 2 39])])
//= (res [4 81 4 96] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [4 89 4 91] [(prim "u8")])
//= (res [4 93 4 95] [(prim "u8")])
//= (res [4 99 4 106] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [4 115 4 118] [(local-def "Ctor(Struct, Const)" [2 36 2 39])])
//= (res [4 135 4 145] [(def "Enum" "core::option::Option")])
//= (res [4 142 4 144] [(prim "u8")])
//= (res [4 148 4 152] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}")])
//= (res [5 28 5 34] [(local-def "Ctor(Struct, Const)" [5 8 5 14]) (local-def "Struct" [5 8 5 14])])
//= (res [5 55 5 56] [(local-def "Struct" [5 8 5 14])])
//= (res [5 59 5 60] [(local-def "Ctor(Struct, Const)" [5 8 5 14])])
//= (res [5 67 5 70] [(local-def "Mod" [2 5 2 8])])
//= (res [5 85 5 91] [(local-def "Fn" [2 18 2 19])])
//= (res [6 13 6 17] [(local-def "Fn" [3 58 3 59])])
//= (res [6 21 6 25] [(local-def "Fn" [4 61 4 62])])
//= (res [6 29 6 33] [(local-def "Fn" [4 128 4 129])])
//= (res [6 37 6 41] [(local-def "Fn" [5 48 5 49])])
//= (res [6 45 6 49] [(local-def "Fn" [5 79 5 80])])
//# p16_ed2015
// rf: edition 2015
#![no_std]
#![no_main]
#![allow(warnings)]
extern "C" { fn abort() -> !; fn printf(_: *mut i8, ...) -> i32; }
#[panic_handler]
fn c2r_panic(_: &::core::panic::PanicInfo) -> ! { unsafe { abort() } }
fn show(n: i32) { unsafe { printf(b"%d \0".as_ptr() as *mut i8, n); } }
mod a { use b::k; use core::mem; pub fn f() -> i32 { k() + mem::size_of::<i32>() as i32 } } mod b { pub fn k() -> i32 { ::r() + 1 } } fn r() -> i32 { 30 } struct Option(i32); mod c { use Option; pub fn f() -> i32 { Option(2).0 } } mod d { pub fn f() -> i32 { let o: Option<i32> = Some(7); o.unwrap_or(0) } }
#[no_mangle]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { { show(a::f()); show(b::k()); show(c::f()); show(d::f()); } unsafe { printf(b"\n\0".as_ptr() as *mut i8); } 0 }
//= (res [5 49 5 51] [(prim "i8")])
//= (res [5 61 5 64] [(prim "i32")])
//= (res [7 18 7 42] [(def "Struct" "core::panic::panic_info::PanicInfo")])
//= (res [7 60 7 65] [(local-def "Fn" [5 17 5 22])])
//= (res [8 12 8 15] [(prim "i32")])
//= (res [8 28 8 34] [(local-def "Fn" [5 34 5 40])])
//= (res [8 61 8 63] [(prim "i8")])
//= (res [8 65 8 66] [(local [8 9 8 10])])
//= (res [9 13 9 17] [(local-def "Fn" [9 108 9 109])])
//= (res [9 23 9 32] [(def "Mod" "core::mem")])
//= (res [9 48 9 51] [(prim "i32")])
//= (res [9 54 9 55] [(local-def "Fn" [9 108 9 109])])
//= (res [9 60 9 79] [(def "Fn" "core::mem::size_of")])
//= (res [9 75 9 78] [(prim "i32")])
//= (res [9 85 9 88] [(prim "i32")])
//= (res [9 115 9 118] [(prim "i32")])
//= (res [9 121 9 124] [(local-def "Fn" [9 138 9 139])])
//= (res [9 145 9 148] [(prim "i32")])
//= (res [9 170 9 173] [(prim "i32")])
//= (res [9 188 9 194] [(local-def "Ctor(Struct, Fn)" [9 163 9 169]) (local-def "Struct" [9 163 9 169])])
//= (res [9 210 9 213] [(prim "i32")])
//= (res [9 216 9 222] [(local-def "Ctor(Struct, Fn)" [9 163 9 169])])
//= (res [9 254 9 257] [(prim "i32")])
//= (res [9 267 9 278] [(def "Enum" "core::option::Option")])
//= (res [9 274 9 277] [(prim "i32")])
//= (res [9 281 9 285] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [9 290 9 291] [(local [9 264 9 265])])
//= (res [11 38 11 41] [(prim "i32")])
//= (res [11 60 11 62] [(prim "i8")])
//= (res [11 67 11 70] [(prim "i32")])
//= (res [11 75 11 79] [(local-def "Fn" [8 4 8 8])])
//= (res [11 80 11 84] [(local-def "Fn" [9 41 9 42])])
//= (res [11 89 11 93] [(local-def "Fn" [8 4 8 8])])
//= (res [11 94 11 98] [(local-def "Fn" [9 108 9 109])])
//= (res [11 103 11 107] [(local-def "Fn" [8 4 8 8])])
//= (res [11 108 11 112] [(local-def "Fn" [9 203 9 204])])
//= (res [11 117 11 121] [(local-def "Fn" [8 4 8 8])])
//= (res [11 122 11 126] [(local-def "Fn" [9 247 9 248])])
//= (res [11 142 11 148] [(local-def "Fn" [5 34 5 40])])
//= (res [11 174 11 176] [(prim "i8")])
//# p17_ed2015_modcore
// rf: edition 2015
#![no_std]
#![no_main]
#![allow(warnings)]
extern "C" { fn abort() -> !; fn printf(_: *mut i8, ...) -> i32; }
#[panic_handler]
fn c2r_panic(_: &::core::panic::PanicInfo) -> ! { unsafe { abort() } }
fn show(n: i32) { unsafe { printf(b"%d \0".as_ptr() as *mut i8, n); } }
mod util { pub fn min(a: i32, b: i32) -> i32 { a + b } } mod a { use util::min; use core::cmp::max; pub fn f() -> i32 { min(1, 2) + max(1, 2) } } mod b { use util; pub fn f() -> i32 { util::min(5, 6) } }
#[no_mangle]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { { show(a::f()); show(b::f()); } unsafe { printf(b"\n\0".as_ptr() as *mut i8); } 0 }
//= (res [5 49 5 51] [(prim "i8")])
//= (res [5 61 5 64] [(prim "i32")])
//= (res [7 18 7 42] [(def "Struct" "core::panic::panic_info::PanicInfo")])
//= (res [7 60 7 65] [(local-def "Fn" [5 17 5 22])])
//= (res [8 12 8 15] [(prim "i32")])
//= (res [8 28 8 34] [(local-def "Fn" [5 34 5 40])])
//= (res [8 61 8 63] [(prim "i8")])
//= (res [8 65 8 66] [(local [8 9 8 10])])
//= (res [9 26 9 29] [(prim "i32")])
//= (res [9 34 9 37] [(prim "i32")])
//= (res [9 42 9 45] [(prim "i32")])
//= (res [9 48 9 49] [(local [9 23 9 24])])
//= (res [9 52 9 53] [(local [9 31 9 32])])
//= (res [9 70 9 79] [(local-def "Fn" [9 19 9 22])])
//= (res [9 85 9 99] [(def "Fn" "core::cmp::max")])
//= (res [9 115 9 118] [(prim "i32")])
//= (res [9 121 9 124] [(local-def "Fn" [9 19 9 22])])
//= (res [9 133 9 136] [(def "Fn" "core::cmp::max")])
//= (res [9 159 9 163] [(local-def "Mod" [9 5 9 9])])
//= (res [9 179 9 182] [(prim "i32")])
//= (res [9 185 9 194] [(local-def "Fn" [9 19 9 22])])
//= (res [11 38 11 41] [(prim "i32")])
//= (res [11 60 11 62] [(prim "i8")])
//= (res [11 67 11 70] [(prim "i32")])
//= (res [11 75 11 79] [(local-def "Fn" [8 4 8 8])])
//= (res [11 80 11 84] [(local-def "Fn" [9 108 9 109])])
//= (res [11 89 11 93] [(local-def "Fn" [8 4 8 8])])
//= (res [11 94 11 98] [(local-def "Fn" [9 172 9 173])])
//= (res [11 114 11 120] [(local-def "Fn" [5 34 5 40])])
//= (res [11 146 11 148] [(prim "i8")])
//# q02_extern_names
mod std { pub mod mem { pub fn swap() {} } }
mod a { pub fn f() { let mut x = 1; let mut y = 2; std::mem::swap(&mut x, &mut y); } }
mod b { use super::std; pub fn f() { std::mem::swap(); } }
mod c { use ::std::mem::swap; pub fn f() { let mut x = 1; let mut y = 2; swap(&mut x, &mut y); } }
fn main() { a::f(); b::f(); c::f(); self::std::mem::swap(); }
//= (res [2 52 2 66] [(def "Fn" "core::mem::swap")])
//= (res [2 72 2 73] [(local [2 30 2 31])])
//= (res [2 80 2 81] [(local [2 45 2 46])])
//= (res [3 13 3 23] [(local-def "Mod" [1 5 1 8])])
//= (res [3 38 3 52] [(local-def "Fn" [1 32 1 36])])
//= (res [4 13 4 29] [(def "Fn" "core::mem::swap")])
//= (res [4 74 4 78] [(def "Fn" "core::mem::swap")])
//= (res [4 84 4 85] [(local [4 52 4 53])])
//= (res [4 92 4 93] [(local [4 67 4 68])])
//= (res [5 13 5 17] [(local-def "Fn" [2 16 2 17])])
//= (res [5 21 5 25] [(local-def "Fn" [3 32 3 33])])
//= (res [5 29 5 33] [(local-def "Fn" [4 38 4 39])])
//= (res [5 37 5 57] [(local-def "Fn" [1 32 1 36])])
//# q08_self_super_block
mod a { pub fn t() {} pub fn f() { pub fn t() {} self::t(); t(); { mod b { pub fn u() { super::t(); } } b::u(); } } }
fn t() {}
fn main() { self::t(); crate::a::t(); a::f(); }
//= (res [1 50 1 57] [(local-def "Fn" [1 16 1 17])])
//= (res [1 61 1 62] [(local-def "Fn" [1 43 1 44])])
//= (res [1 89 1 97] [(local-def "Fn" [1 16 1 17])])
//= (res [1 105 1 109] [(local-def "Fn" [1 83 1 84])])
//= (res [3 13 3 20] [(local-def "Fn" [2 4 2 5])])
//= (res [3 24 3 35] [(local-def "Fn" [1 16 1 17])])
//= (res [3 39 3 43] [(local-def "Fn" [1 30 1 31])])
//# q10_glob_private
mod p { struct Vec; pub(self) fn drop() {} const None: u8 = 1; pub fn z() { drop(); let _ = Vec; let _ = None; } pub struct Box2; }
use p::*;
fn main() { let v: Vec<u8> = Vec::new(); drop(v); let o: Option<u8> = None; match o { None => {} Some(_) => {} } z(); let _ = Box2; }
//= (res [1 56 1 58] [(prim "u8")])
//= (res [1 77 1 81] [(local-def "Fn" [1 34 1 38])])
//= (res [1 93 1 96] [(local-def "Ctor(Struct, Const)" [1 16 1 19])])
//= (res [1 106 1 110] [(local-def "Const { is_type_const: false }" [1 50 1 54])])
//= (res [2 5 2 6] [(local-def "Mod" [1 5 1 6])])
//= (res [3 20 3 27] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 24 3 26] [(prim "u8")])
//= (res [3 30 3 33] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 42 3 46] [(def "Fn" "core::mem::drop")])
//= (res [3 47 3 48] [(local [3 17 3 18])])
//= (res [3 58 3 68] [(def "Enum" "core::option::Option")])
//= (res [3 65 3 67] [(prim "u8")])
//= (res [3 71 3 75] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}")])
//= (res [3 83 3 84] [(local [3 55 3 56])])
//= (res [3 87 3 91] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}")])
//= (res [3 98 3 102] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [3 114 3 115] [(local-def "Fn" [1 71 1 72])])
//= (res [3 127 3 131] [(local-def "Ctor(Struct, Const)" [1 125 1 129])])
//# q13_uniform_use
fn f() {} mod a { pub fn f() {} pub mod f2 { pub fn z() {} } use f as g; use f2::z; use f2 as f3; pub fn t() { g(); z(); f3::z(); } }
mod b { use Some as S; use Option::None as N; use u8 as byte; use std::vec::Vec as V; pub fn t() -> V<byte> { let _ = S(1); let _: Option<byte> = N; V::new() } }
mod Some2 {} fn main() { a::t(); b::t(); { fn f() {} use f as h; h(); } }
//= (res [1 66 1 67] [(local-def "Fn" [1 26 1 27])])
//= (res [1 78 1 83] [(local-def "Fn" [1 53 1 54])])
//= (res [1 89 1 91] [(local-def "Mod" [1 41 1 43])])
//= (res [1 112 1 113] [(local-def "Fn" [1 26 1 27])])
//= (res [1 117 1 118] [(local-def "Fn" [1 53 1 54])])
//= (res [1 122 1 127] [(local-def "Fn" [1 53 1 54])])
//= (res [2 13 2 17] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}") (def "Variant" "core::option::Option::Some")])
//= (res [2 28 2 40] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}") (def "Variant" "core::option::Option::None")])
//= (res [2 51 2 53] [(prim "u8")])
//= (res [2 67 2 80] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 101 2 108] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 103 2 107] [(prim "u8")])
//= (res [2 119 2 120] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [2 132 2 144] [(def "Enum" "core::option::Option")])
//= (res [2 139 2 143] [(prim "u8")])
//= (res [2 147 2 148] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}")])
//= (res [2 150 2 151] [(def "Struct" "alloc::vec::Vec")])
//= (res [3 26 3 30] [(local-def "Fn" [1 106 1 107])])
//= (res [3 34 3 38] [(local-def "Fn" [2 94 2 95])])
//= (res [3 58 3 59] [(local-def "Fn" [3 47 3 48])])
//= (res [3 66 3 67] [(local-def "Fn" [3 47 3 48])])
//# p03_core_mod_root
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn abort() -> !; fn printf(_: *mut i8, ...) -> i32; }
#[panic_handler]
fn c2r_panic(_: &::core::panic::PanicInfo) -> ! { unsafe { abort() } }
fn show(n: i32) { unsafe { printf(b"%d \0".as_ptr() as *mut i8, n); } }
mod core { pub mod mem { pub fn size_of() -> i32 { 77 } } } mod a { pub fn f() -> i32 { core::mem::size_of::<u32>() as i32 } } mod b { use crate::core; pub fn f() -> i32 { core::mem::size_of() } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { { show(a::f()); show(b::f()); show(self::core::mem::size_of()); show(::core::mem::size_of::<u16>() as i32); } unsafe { printf(b"\n\0".as_ptr() as *mut i8); } 0 }
//= (res [4 56 4 58] [(prim "i8")])
//= (res [4 68 4 71] [(prim "i32")])
//= (res [6 18 6 42] [(def "Struct" "core::panic::panic_info::PanicInfo")])
//= (res [6 60 6 65] [(local-def "Fn" [4 24 4 29])])
//= (res [7 12 7 15] [(prim "i32")])
//= (res [7 28 7 34] [(local-def "Fn" [4 41 4 47])])
//= (res [7 61 7 63] [(prim "i8")])
//= (res [7 65 7 66] [(local [7 9 7 10])])
//= (res [8 46 8 49] [(prim "i32")])
//= (res [8 83 8 86] [(prim "i32")])
//= (res [8 89 8 114] [(def "Fn" "core::mem::size_of")])
//= (res [8 110 8 113] [(prim "u32")])
//= (res [8 120 8 123] [(prim "i32")])
//= (res [8 140 8 151] [(local-def "Mod" [8 5 8 9])])
//= (res [8 167 8 170] [(prim "i32")])
//= (res [8 173 8 191] [(local-def "Fn" [8 33 8 40])])
//= (res [10 38 10 41] [(prim "i32")])
//= (res [10 60 10 62] [(prim "i8")])
//= (res [10 67 10 70] [(prim "i32")])
//= (res [10 75 10 79] [(local-def "Fn" [7 4 7 8])])
//= (res [10 80 10 84] [(local-def "Fn" [8 76 8 77])])
//= (res [10 89 10 93] [(local-def "Fn" [7 4 7 8])])
//= (res [10 94 10 98] [(local-def "Fn" [8 160 8 161])])
//= (res [10 103 10 107] [(local-def "Fn" [7 4 7 8])])
//= (res [10 108 10 132] [(local-def "Fn" [8 33 8 40])])
//= (res [10 137 10 141] [(local-def "Fn" [7 4 7 8])])
//= (res [10 142 10 169] [(def "Fn" "core::mem::size_of")])
//= (res [10 165 10 168] [(prim "u16")])
//= (res [10 175 10 178] [(prim "i32")])
//= (res [10 192 10 198] [(local-def "Fn" [4 41 4 47])])
//= (res [10 224 10 226] [(prim "i8")])
//# p13_glob_private_type
#![no_std]
#![no_main]
#![allow(warnings)]
unsafe extern "C" { fn abort() -> !; fn printf(_: *mut i8, ...) -> i32; }
#[panic_handler]
fn c2r_panic(_: &::core::panic::PanicInfo) -> ! { unsafe { abort() } }
fn show(n: i32) { unsafe { printf(b"%d \0".as_ptr() as *mut i8, n); } }
mod p { struct Option(i32); fn drop(x: i32) -> i32 { x } pub fn u() -> i32 { drop(Option(6).0) } } mod a { use crate::p::*; pub fn f() -> i32 { let o: Option<i32> = Some(u()); o.unwrap_or(0) } }
#[unsafe(no_mangle)]
pub unsafe extern "C" fn main(_argc: i32, _argv: *mut *mut i8) -> i32 { { show(a::f()); } unsafe { printf(b"\n\0".as_ptr() as *mut i8); } 0 }
//= (res [4 56 4 58] [(prim "i8")])
//= (res [4 68 4 71] [(prim "i32")])
//= (res [6 18 6 42] [(def "Struct" "core::panic::panic_info::PanicInfo")])
//= (res [6 60 6 65] [(local-def "Fn" [4 24 4 29])])
//= (res [7 12 7 15] [(prim "i32")])
//= (res [7 28 7 34] [(local-def "Fn" [4 41 4 47])])
//= (res [7 61 7 63] [(prim "i8")])
//= (res [7 65 7 66] [(local [7 9 7 10])])
//= (res [8 23 8 26] [(prim "i32")])
//= (res [8 40 8 43] [(prim "i32")])
//= (res [8 48 8 51] [(prim "i32")])
//= (res [8 54 8 55] [(local [8 37 8 38])])
//= (res [8 72 8 75] [(prim "i32")])
//= (res [8 78 8 82] [(local-def "Fn" [8 32 8 36])])
//= (res [8 83 8 89] [(local-def "Ctor(Struct, Fn)" [8 16 8 22])])
//= (res [8 112 8 120] [(local-def "Mod" [8 5 8 6])])
//= (res [8 139 8 142] [(prim "i32")])
//= (res [8 152 8 163] [(def "Enum" "core::option::Option")])
//= (res [8 159 8 162] [(prim "i32")])
//= (res [8 166 8 170] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [8 171 8 172] [(local-def "Fn" [8 65 8 66])])
//= (res [8 177 8 178] [(local [8 149 8 150])])
//= (res [10 38 10 41] [(prim "i32")])
//= (res [10 60 10 62] [(prim "i8")])
//= (res [10 67 10 70] [(prim "i32")])
//= (res [10 75 10 79] [(local-def "Fn" [7 4 7 8])])
//= (res [10 80 10 84] [(local-def "Fn" [8 132 8 133])])
//= (res [10 100 10 106] [(local-def "Fn" [4 41 4 47])])
//= (res [10 132 10 134] [(prim "i8")])
//# u01_glob_vis
mod p { struct Vec; fn drop(x: u8) {} pub(super) struct Box(pub u8); pub mod q { pub(super) struct Rc; pub(in crate::p) fn swap() {} pub fn y() {} } pub use self::q::*; pub fn z() { let _ = (Vec, Rc); drop(1); swap(); } }
mod r { pub use crate::p::*; pub fn f() -> Box { let v: Vec<u8> = Vec::new(); drop(v); y(); z(); Box(1) } }
mod s { use crate::p::*; pub mod t { use crate::s::*; pub fn f() -> Box { y(); Box(2) } } }
use r::*;
enum Never { A, B } mod n { use super::Never::*; pub fn g() { let _ = A; } } mod k { enum Option { Some, None } pub use self::Option::*; pub fn h() { let _ = Some; } } use k::*;
fn main() { let _ = f(); let _: Option<u8> = Some(1); let _: Option<u8> = None; s::t::f(); n::g(); h(); let _ = Never::B; let b: std::boxed::Box<u8> = std::boxed::Box::new(1); drop(b); }
//= (res [1 32 1 34] [(prim "u8")])
//= (res [1 65 1 67] [(prim "u8")])
//= (res [1 158 1 165] [(local-def "Mod" [1 78 1 79])])
//= (res [1 192 1 195] [(local-def "Ctor(Struct, Const)" [1 16 1 19])])
//= (res [1 197 1 199] [(local-def "Ctor(Struct, Const)" [1 100 1 102])])
//= (res [1 202 1 206] [(local-def "Fn" [1 24 1 28])])
//= (res [1 211 1 215] [(local-def "Fn" [1 124 1 128])])
//= (res [2 17 2 25] [(local-def "Mod" [1 5 1 6])])
//= (res [2 44 2 47] [(local-def "Struct" [1 57 1 60])])
//= (res [2 57 2 64] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 61 2 63] [(prim "u8")])
//= (res [2 67 2 70] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 79 2 83] [(def "Fn" "core::mem::drop")])
//= (res [2 84 2 85] [(local [2 54 2 55])])
//= (res [2 88 2 89] [(local-def "Fn" [1 141 1 142])])
//= (res [2 93 2 94] [(local-def "Fn" [1 177 1 178])])
//= (res [2 98 2 101] [(local-def "Ctor(Struct, Fn)" [1 57 1 60])])
//= (res [3 13 3 21] [(local-def "Mod" [1 5 1 6])])
//= (res [3 42 3 50] [(local-def "Mod" [3 5 3 6])])
//= (res [3 69 3 72] [(local-def "Struct" [1 57 1 60])])
//= (res [3 75 3 76] [(local-def "Fn" [1 141 1 142])])
//= (res [3 80 3 83] [(local-def "Ctor(Struct, Fn)" [1 57 1 60])])
//= (res [4 5 4 6] [(local-def "Mod" [2 5 2 6])])
//= (res [5 33 5 45] [(local-def "Enum" [5 6 5 11])])
//= (res [5 71 5 72] [(local-def "Ctor(Variant, Const)" [5 14 5 15])])
//= (res [5 121 5 133] [(local-def "Enum" [5 91 5 97])])
//= (res [5 159 5 163] [(local-def "Ctor(Variant, Const)" [5 100 5 104])])
//= (res [5 173 5 174] [(local-def "Mod" [5 82 5 83])])
//= (res [6 21 6 22] [(local-def "Fn" [2 37 2 38])])
//= (res [6 33 6 43] [(def "Enum" "core::option::Option")])
//= (res [6 40 6 42] [(prim "u8")])
//= (res [6 46 6 50] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [6 62 6 72] [(def "Enum" "core::option::Option")])
//= (res [6 69 6 71] [(prim "u8")])
//= (res [6 75 6 79] [(def "Ctor(Variant, Const)" "core::option::Option::None::{constructor#0}")])
//= (res [6 81 6 88] [(local-def "Fn" [3 62 3 63])])
//= (res [6 92 6 96] [(local-def "Fn" [5 57 5 58])])
//= (res [6 100 6 101] [(local-def "Fn" [5 145 5 146])])
//= (res [6 113 6 121] [(local-def "Ctor(Variant, Const)" [5 17 5 18])])
//= (res [6 130 6 149] [(def "Struct" "alloc::boxed::Box")])
//= (res [6 146 6 148] [(prim "u8")])
//= (res [6 152 6 167] [(def "Struct" "alloc::boxed::Box")])
//= (res [6 177 6 181] [(def "Fn" "core::mem::drop")])
//= (res [6 182 6 183] [(local [6 127 6 128])])
//# u02_std_names
mod std { pub mod mem { pub fn size_of() -> u8 { 1 } } pub mod vec { pub struct Vec; } }
mod core { pub fn x() {} }
mod a { use std::collections::HashMap; use crate::std::vec::Vec as W; pub fn f() -> W { let m: HashMap<u8, u8> = HashMap::new(); println!("{} {:?}", m.len(), Some(1)); assert_eq!(1, 1); W } }
use self::std::mem::size_of as z;
#[derive(Clone, Debug, PartialEq, Default)] struct S { a: u8 }
fn main() { a::f(); z(); std::mem::size_of(); ::std::mem::size_of::<u8>(); core::x(); let s = S { a: 1 }; println!("{:?} {}", s.clone(), s == S::default()); let v = vec![1u8]; for x in v { let _ = format!("{x}"); } }
//= (res [1 45 1 47] [(prim "u8")])
//= (res [3 13 3 38] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [3 44 3 64] [(local-def "Ctor(Struct, Const)" [1 81 1 84]) (local-def "Struct" [1 81 1 84])])
//= (res [3 85 3 86] [(local-def "Struct" [1 81 1 84])])
//= (res [3 96 3 111] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [3 104 3 106] [(prim "u8")])
//= (res [3 108 3 110] [(prim "u8")])
//= (res [3 114 3 121] [(def "Struct" "std::collections::hash::map::HashMap")])
//= (res [3 150 3 151] [(local [3 93 3 94])])
//= (res [3 159 3 163] [(def "Ctor(Variant, Fn)" "core::option::Option::Some::{constructor#0}")])
//= (res [3 187 3 188] [(local-def "Ctor(Struct, Const)" [1 81 1 84])])
//= (res [4 5 4 28] [(local-def "Fn" [1 32 1 39])])
//= (res [5 59 5 61] [(prim "u8")])
//= (res [6 13 6 17] [(local-def "Fn" [3 78 3 79])])
//= (res [6 21 6 22] [(local-def "Fn" [1 32 1 39])])
//= (res [6 26 6 43] [(local-def "Fn" [1 32 1 39])])
//= (res [6 47 6 72] [(def "Fn" "core::mem::size_of")])
//= (res [6 69 6 71] [(prim "u8")])
//= (res [6 76 6 83] [(local-def "Fn" [2 19 2 20])])
//= (res [6 95 6 96] [(local-def "Struct" [5 52 5 53])])
//= (res [6 127 6 128] [(local [6 91 6 92])])
//= (res [6 138 6 139] [(local [6 91 6 92])])
//= (res [6 143 6 144] [(local-def "Struct" [5 52 5 53])])
//= (res [6 186 6 187] [(local [6 162 6 163])])
//= (res [6 208 6 209] [(local [6 181 6 182])])
//# u03_super_blocks
fn t() -> u8 { 1 }
mod a { pub fn t() -> u16 { 1 } pub mod c { pub fn t() -> u32 { 1 } }
  pub fn f() { fn t() {} t(); { fn t() {} mod b { use super::t as k; use super::super::t as l; use super::c; pub fn u() -> u16 { l(); c::t(); k() + super::t() } mod d { fn v() -> u8 { super::super::super::t() } } } b::u(); { self::t(); super::t(); } } } }
use u8 as byte; use str as text; mod m { use u16; use super::byte; pub fn g(x: byte) -> u16 { x as u16 + u16::MAX } }
fn main() { a::f(); m::g(byte::MAX); let _: &text = "a"; t(); }
//= (res [1 11 1 13] [(prim "u8")])
//= (res [2 23 2 26] [(prim "u16")])
//= (res [2 59 2 62] [(prim "u32")])
//= (res [3 26 3 27] [(local-def "Fn" [3 19 3 20])])
//= (res [3 55 3 63] [(local-def "Fn" [2 16 2 17])])
//= (res [3 74 3 89] [(local-def "Fn" [1 4 1 5])])
//= (res [3 100 3 108] [(local-def "Mod" [2 41 2 42])])
//= (res [3 124 3 127] [(prim "u16")])
//= (res [3 130 3 131] [(local-def "Fn" [1 4 1 5])])
//= (res [3 135 3 139] [(local-def "Fn" [2 52 2 53])])
//= (res [3 143 3 144] [(local-def "Fn" [2 16 2 17])])
//= (res [3 149 3 157] [(local-def "Fn" [2 16 2 17])])
//= (res [3 180 3 182] [(prim "u8")])
//= (res [3 185 3 207] [(local-def "Fn" [1 4 1 5])])
//= (res [3 216 3 220] [(local-def "Fn" [3 117 3 118])])
//= (res [3 226 3 233] [(local-def "Fn" [2 16 2 17])])
//= (res [3 237 3 245] [(local-def "Fn" [1 4 1 5])])
//= (res [4 5 4 7] [(prim "u8")])
//= (res [4 21 4 24] [(prim "str")])
//= (res [4 46 4 49] [(prim "u16")])
//= (res [4 55 4 66] [(prim "u8")])
//= (res [4 80 4 84] [(prim "u8")])
//= (res [4 89 4 92] [(prim "u16")])
//= (res [4 95 4 96] [(local [4 77 4 78])])
//= (res [4 100 4 103] [(prim "u16")])
//= (res [4 106 4 109] [(prim "u16")])
//= (res [5 13 5 17] [(local-def "Fn" [3 10 3 11])])
//= (res [5 21 5 25] [(local-def "Fn" [4 75 4 76])])
//= (res [5 26 5 30] [(prim "u8")])
//= (res [5 46 5 50] [(prim "str")])
//= (res [5 58 5 59] [(local-def "Fn" [1 4 1 5])])
//# u04_glob_private_glob
mod x { pub struct Vec; pub fn drop() {} } mod b { use crate::x::*; pub fn f() -> u8 { let _ = Vec; drop(); 1 } pub mod i { use crate::b::*; pub fn g() { let _ = Vec; drop(); } } }
use b::*; fn main() { let v: Vec<u8> = Vec::new(); drop(v); f(); i::g(); }
//= (res [1 56 1 64] [(local-def "Mod" [1 5 1 6])])
//= (res [1 83 1 85] [(prim "u8")])
//= (res [1 96 1 99] [(local-def "Ctor(Struct, Const)" [1 20 1 23])])
//= (res [1 101 1 105] [(local-def "Fn" [1 32 1 36])])
//= (res [1 129 1 137] [(local-def "Mod" [1 48 1 49])])
//= (res [1 163 1 166] [(local-def "Ctor(Struct, Const)" [1 20 1 23])])
//= (res [1 168 1 172] [(local-def "Fn" [1 32 1 36])])
//= (res [2 5 2 6] [(local-def "Mod" [1 48 1 49])])
//= (res [2 30 2 37] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 34 2 36] [(prim "u8")])
//= (res [2 40 2 43] [(def "Struct" "alloc::vec::Vec")])
//= (res [2 52 2 56] [(def "Fn" "core::mem::drop")])
//= (res [2 57 2 58] [(local [2 27 2 28])])
//= (res [2 61 2 62] [(local-def "Fn" [1 76 1 77])])
//= (res [2 66 2 70] [(local-def "Fn" [1 149 1 150])])
