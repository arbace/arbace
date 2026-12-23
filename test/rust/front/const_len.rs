// Array lengths evaluated as rustc 1.99.1 does (fault-classes-1223): `//= N` the length of the line's static. bin/rust-front
// const-eval reads this file through the native reader, expansion, resolution, lowering and collection, with no std pack.
#![allow(dead_code)]
use std::mem::size_of;
struct Q;
impl Q {
    const K: u64 = 1 << 40 >> 36;
    const K1: u64 = 1;
    const B: u8 = 0xF1 << 4;
}
const W: u64 = 1 << 40;
const N8: u8 = 0xF1 << 4;
const M: usize = 1 << 33 >> 30;
type Wide = u64;
const A: Wide = 1 << 35;
static L1: [u8; (1u64 << 33 >> 30) as usize] = [0; (1u64 << 33 >> 30) as usize]; //= 8
static L2: [u8; ((1u64 << 40) >> 36) as usize] = [0; ((1u64 << 40) >> 36) as usize]; //= 16
static L3: [u8; (1u128 << 100 >> 96) as usize] = [0; (1u128 << 100 >> 96) as usize]; //= 16
static L4: [u8; ((1 << 40) % 1000usize) as u32 as usize] = [0; ((1 << 40) % 1000usize) as u32 as usize]; //= 776
static L5: [u8; (size_of::<u64>() << 33 >> 33) as usize] = [0; (size_of::<u64>() << 33 >> 33) as usize]; //= 8
static L6: [u8; Q::K as usize] = [0; Q::K as usize]; //= 16
static L7: [u8; (Q::K1 << 33 >> 30) as usize] = [0; (Q::K1 << 33 >> 30) as usize]; //= 8
static L8: [u8; (0xF1u8 << 4) as usize] = [0; (0xF1u8 << 4) as usize]; //= 16
static L9: [u8; Q::B as usize] = [0; Q::B as usize]; //= 16
static L10: [u8; (1u16 << 12 << 4 >> 12) as usize + 3] = [0; (1u16 << 12 << 4 >> 12) as usize + 3]; //= 3
static L11: [u8; (1i128 << 127 >> 125) as u8 as usize] = [0; (1i128 << 127 >> 125) as u8 as usize]; //= 252
static L12: [u8; (W >> 37) as usize] = [0; (W >> 37) as usize]; //= 8
static L13: [u8; N8 as usize] = [0; N8 as usize]; //= 16
static L14: [u8; M] = [0; M]; //= 8
static L15: [u8; (A >> 32) as usize] = [0; (A >> 32) as usize]; //= 8
static L16: [u8; 300u32 as u8 as usize] = [0; 300u32 as u8 as usize]; //= 44
static L17: [u8; (255u8 as i8 as i32 + 2) as usize] = [0; (255u8 as i8 as i32 + 2) as usize]; //= 1
static L18: [u8; (1 << 31 >> 31) as i8 as u8 as usize] = [0; (1 << 31 >> 31) as i8 as u8 as usize]; //= 255
static L19: [u8; 1 << 34 >> 30] = [0; 1 << 34 >> 30]; //= 16
static L20: [u8; (u64::MAX << 60 >> 60) as usize] = [0; (u64::MAX << 60 >> 60) as usize]; //= 15
static L21: [u8; ((1u8 as u64) << 36 >> 34) as usize] = [0; ((1u8 as u64) << 36 >> 34) as usize]; //= 4
static L22: [u8; { 1u64 << 33 >> 31 } as usize] = [0; { 1u64 << 33 >> 31 } as usize]; //= 4
static L23: [u8; (b"abc".len() << 33 >> 33) as usize] = [0; (b"abc".len() << 33 >> 33) as usize]; //= 3
static L24: [u8; (0xFFu8 as i8 >> 7) as u8 as usize] = [0; (0xFFu8 as i8 >> 7) as u8 as usize]; //= 255
struct Z<const N: u8>;
struct Y<const N: u64>;
static L25: [Z<{ 0xF1 << 4 }>; 1] = [Z; 1]; //= 1, Z<16>
static L26: [Y<{ 1 << 40 }>; 1] = [Y; 1]; //= 1, Y<1099511627776>
static L27: [u8; 300f32 as u8 as usize] = [0; 300f32 as u8 as usize]; //= 255
static L28: [u8; -1f32 as u8 as usize] = [0; -1f32 as u8 as usize]; //= 0
static L29: [u8; 2.75 as usize] = [0; 2.75 as usize]; //= 2
static L30: [u8; -200f64 as i8 as u8 as usize] = [0; -200f64 as i8 as u8 as usize]; //= 128
static L31: [u8; (16777217f32 as u32 - 16777210) as usize] = [0; (16777217f32 as u32 - 16777210) as usize]; //= 6
fn main() {}
