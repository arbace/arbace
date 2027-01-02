/* Our own writing: a program for x86-64 under Linux that a loader puts together with its libraries, linked by Arbace's own linker (arbace.asm.gld): the loader's name and what it reads, code,
 * constants and data on pages of their own rights, what only the loader writes closed after it (-z relro, as shared-amd64.lds has it), the copies of the libraries' objects at the head of the
 * room. At a fixed address, or, with -pie, wherever it is put. */
OUTPUT_FORMAT("elf64-x86-64")
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)
SECTIONS
{
  . = 0x400000 + SIZEOF_HEADERS; /* (native-link puts 0 there for one that moves) */
  .interp : { *(.interp) }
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
  ASSERT(SIZEOF(.ctors) == 0, "an object lists constructors in .ctors or .dtors, which no start code here calls: .init_array and .fini_array are the lists")
  /DISCARD/ : { *(.comment) *(.note .note.*) }
}
