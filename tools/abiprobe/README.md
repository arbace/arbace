# A unit's own types, asked of gcc and of its Rust

`bin/core-kernel c2r-abi-probe LIST OUT` (doc/core/SPEC.md §15.47). A fixture shows a shape somebody thought of; a unit's types are the shapes
there are. For each unit the probe makes one program out of the types the unit holds.

- `probe.py UNIT.i UNIT.o DIR ID [gcc's options]`: UNIT.o is gcc's object of the preprocessed UNIT.i with `-gbtf`, whose BTF names every type the unit
  uses, says which are passed or returned by value, and which bits of each are a member's. The text loses the bodies of its functions, its objects and its
  asm; behind its types stand C functions over each one, `abp_KIND_N` for type number N. A function that calls the other language's names it `abp_x_KIND_N`.
- `harness.h`: the program's other half. It runs gcc's functions and the Rust ones on the same bytes, in turn called by each other.

| part | asked | a difference is |
| --- | --- | --- |
| 1 layout | size, alignment, each member's place and size; each scalar member and bit-field read and written, eight patterns, over 0x00 and 0xaa | any |
| 2 by value | passed between two longs, behind six, through a pointer, returned, both; each language as the caller | a member's bit, or a scalar beside it (over 16 bytes also: padding neither 0 nor the source's, told as part 3) |
| 3 padding | copied; built whole and in part; a local changed; chosen by `?:`; given back; over a target of 0xaa | a member's bit; a padding byte neither gcc's, nor 0, nor the source's |
| 4 enums, narrow types | an enumeration's size, sign and constants; its values and those of `_Bool`, `char`, `short` at the border, with a register that holds more than the type | any |

Padding: gcc itself leaves old bytes in some shapes (it copies a structure's words), so what gcc leaves is allowed, and zero always is.

What is not asked: a type gcc cannot name at file scope (one a function declares, or one without a tag inside another: it is asked there, as a member), a
type of no size, a structure over 1 MiB, volatile and atomic access, bodies of the unit's own functions. `OUT/ID.PART.types.tsv` says why for each.
A function c2r refuses is refused by its name (`refused.tsv`), never counted equal.

An output under /dev is refused by its name, by the verb and by `probe.py`, as `c2r-objects` refuses it (bin/lib/out-path.bash): objcopy, a linker and every
write-then-rename unlink what stands at their output, and `/dev/stdout` became a plain file that way once.

- `run-a64.sh`: the run.sh of a pack for arm64 (`c2r-abi-probe --a64 LIST PACK`), which an arm64 host runs by itself: the C compiled there, linked with
  the Rust objects made here. `ABI_PROBE_MACHINE=aarch64` gives probe.py what AAPCS64 decides besides (its `more_calls` and `fixed_calls`); a structure in
  its registers is also given with those registers' unused bits at random, from the register gcc's own function takes it.

Everything here is Arbace's own; what the probe writes holds the unit's text and stays with it, outside the repository.
