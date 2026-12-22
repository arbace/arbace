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
