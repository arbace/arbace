// queue 600k: an inherent impl's associated constant of a named type as an array length, as hashbrown's sse2 Group
// (`static_empty() -> &'static [Tag; Group::WIDTH]`, `WIDTH = mem::size_of::<Self>()` of a newtype around core::arch's
// __m128i, whose one field is `[i64; 2]`): type_of writes the length evaluated, 16
use std::mem;
use std::num::Wrapping;

#[derive(Copy, Clone)]
struct M([i64; 2]);

#[derive(Copy, Clone)]
pub struct Group(M);

impl Group {
    pub const WIDTH: usize = mem::size_of::<Self>();

    pub fn static_empty() -> &'static [u8; Group::WIDTH] {
        #[repr(C)]
        struct AlignedTags {
            _align: [Group; 0],
            tags: [u8; Group::WIDTH],
        }
        const ALIGNED_TAGS: AlignedTags = AlignedTags { _align: [], tags: [0xff; Group::WIDTH] };
        &ALIGNED_TAGS.tags
    }
}

// another crate's struct through the interface's fields, at its argument (`Wrapping<T>(pub T)`, T = [i64; 2]), as a newtype's
// only field, as __m128i is Group's
pub struct Lanes(Wrapping<[i64; 2]>);

impl Lanes {
    const W: usize = mem::size_of::<Self>();

    fn zeros() -> [u8; Lanes::W] {
        [0; Lanes::W]
    }
}

// negative: beside another field, whose offset its alignment decides (the interface carries no repr: repr(align) and
// repr(simd) raise it), another crate's struct is not sized, the length stays the constant's text
pub struct Mixed(Wrapping<[i64; 2]>, u32);

impl Mixed {
    const W: usize = mem::size_of::<Self>();

    fn zeros() -> [u8; Mixed::W] {
        [0; Mixed::W]
    }
}

// negative: an enum's size (its tag and niche) is not guessed, the length stays the constant's text
pub enum E {
    A(u8),
    B(u32),
}

impl E {
    const S: usize = mem::size_of::<Self>();

    fn ones() -> [u8; E::S] {
        [1; E::S]
    }
}

fn main() {
    assert_eq!(Group::static_empty().len(), 16);
    assert_eq!(Lanes::zeros().len(), 16);
    assert_eq!(Mixed::zeros().len(), 24);
    assert_eq!(E::ones().len(), 8);
}
