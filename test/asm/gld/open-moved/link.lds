/* a program for a loader, which moves. Our own, for gld-check. */
OUTPUT_FORMAT("elf64-x86-64")
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)
PHDRS
{
  headers PT_PHDR PHDRS FLAGS(4);
  interp PT_INTERP FLAGS(4);
  loader PT_LOAD FILEHDR PHDRS FLAGS(4);
  text PT_LOAD FLAGS(5);
  rodata PT_LOAD FLAGS(4);
  data PT_LOAD FLAGS(6);
  dynamic PT_DYNAMIC FLAGS(6);
  threads PT_TLS FLAGS(4);
  stack 0x6474e551 FLAGS(6);
}
SECTIONS
{
  . = SIZEOF_HEADERS;
  .interp : { *(.interp) } :loader :interp
  .hash : { *(.hash) } :loader
  .gnu.hash : { *(.gnu.hash) } :loader
  .dynsym : { *(.dynsym) } :loader
  .dynstr : { *(.dynstr) } :loader
  .rela.dyn : { *(.rela.dyn .rela.data .rela.data.* .rela.got .rela.bss .rela.init_array .rela.fini_array .rela.ifunc) } :loader
  .rela.plt : { *(.rela.plt) } :loader
  . = ALIGN(0x1000);
  .init : { KEEP(*(.init)) } :text
  .plt : { *(.plt) } :text
  .plt.got : { *(.plt.got) } :text
  .text : { *(.text .text.*) } :text
  .fini : { KEEP(*(.fini)) } :text
  . = ALIGN(0x1000);
  .rodata : { *(.rodata .rodata.*) } :rodata
  .eh_frame : { KEEP(*(.eh_frame)) } :rodata
  . = ALIGN(0x1000);
  .tdata : { *(.tdata .tdata.*) } :data :threads
  .tbss : { *(.tbss .tbss.*) } :data :threads
  .init_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) } :data
  .fini_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*))) KEEP(*(.fini_array)) } :data
  .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) } :data
  .dynamic : { *(.dynamic) } :data :dynamic
  .got : { *(.got.plt) *(.got) } :data
  . = ALIGN(8);
  .data : { *(.data .data.*) } :data
  . = ALIGN(8);
  .bss : { *(.dynbss) *(.bss .bss.*) *(COMMON) . = ALIGN(8); } :data
  /DISCARD/ : { *(.comment) *(.note .note.*) }
}
