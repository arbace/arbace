/* Our own writing: a shared library for x86-64 under Linux, linked by Arbace's own linker (arbace.asm.gld): what the loader reads, code, constants and data on pages of their own rights;
 * what only the loader writes (the addresses in the table of offsets, in .data.rel.ro and in .dynamic) stands first in the data, up to a page's end, and PT_GNU_RELRO says to the loader to
 * take the right to write there away (-z relro; the linker makes the program headers itself, as GNU ld does, which writes none of that kind by a script's own). */
OUTPUT_FORMAT("elf64-x86-64")
OUTPUT_ARCH(i386:x86-64)
SECTIONS
{
  . = SIZEOF_HEADERS;
  .hash : { *(.hash) }
  .gnu.hash : { *(.gnu.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version : { *(.gnu.version) }
  .gnu.version_d : { *(.gnu.version_d) }
  .gnu.version_r : { *(.gnu.version_r) }
  .rela.dyn : { *(.rela.dyn .rela.data .rela.data.* .rela.got .rela.bss .rela.init_array .rela.fini_array .rela.ifunc) }
  .rela.plt : { *(.rela.plt) }
  . = ALIGN(0x1000);
  .init : { KEEP(*(.init)) }
  .plt : { *(.plt) }
  .plt.got : { *(.plt.got) }
  .text : { *(.text .text.*) }
  .fini : { KEEP(*(.fini)) }
  . = ALIGN(0x1000);
  .rodata : { *(.rodata .rodata.*) }
  .eh_frame_hdr : { *(.eh_frame_hdr) }
  .eh_frame : { KEEP(*(.eh_frame)) }
  . = DATA_SEGMENT_ALIGN(CONSTANT(MAXPAGESIZE), CONSTANT(COMMONPAGESIZE));
  .tdata : { *(.tdata .tdata.*) }
  .tbss : { *(.tbss .tbss.*) }
  .init_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) }
  .fini_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*))) KEEP(*(.fini_array)) }
  .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) }
  .dynamic : { *(.dynamic) }
  .got : { *(.got.plt) *(.got) }
  . = DATA_SEGMENT_RELRO_END(0, .);
  .data : { *(.data .data.*) }
  . = ALIGN(8);
  .bss : { *(.dynbss) *(.bss .bss.*) *(COMMON) . = ALIGN(8); }
  .ctors : { KEEP(*(.ctors .ctors.* .dtors .dtors.*)) }
  . = DATA_SEGMENT_END(.);
  ASSERT(SIZEOF(.ctors) == 0, "an object lists constructors in .ctors or .dtors, which no loader calls: .init_array and .fini_array are the lists")
  /DISCARD/ : { *(.comment) *(.note .note.*) }
}
