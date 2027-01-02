/* a library whose names have versions. Our own, for gld-check. */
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
  . = ALIGN(CONSTANT(MAXPAGESIZE));
  .plt : { *(.plt) }
  .plt.got : { *(.plt.got) }
  .text : { *(.text .text.*) }
  . = ALIGN(CONSTANT(MAXPAGESIZE));
  .rodata : { *(.rodata .rodata.*) }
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
  . = DATA_SEGMENT_END(.);
  /DISCARD/ : { *(.comment) *(.note .note.*) *(.ctors .ctors.* .dtors .dtors.*) }
}
