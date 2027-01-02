/* a library's script without program headers. Our own, for gld-check. */
OUTPUT_FORMAT("elf64-x86-64")
OUTPUT_ARCH(i386:x86-64)
SECTIONS
{
  . = SIZEOF_HEADERS;
  .hash : { *(.hash) }
  .gnu.hash : { *(.gnu.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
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
  .eh_frame : { KEEP(*(.eh_frame)) }
  . = ALIGN(0x1000);
  .init_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) }
  .fini_array : { KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*))) KEEP(*(.fini_array)) }
  .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) }
  .dynamic : { *(.dynamic) } :data
  .got : { *(.got.plt) *(.got) }
  . = ALIGN(0x1000);
  .data : { *(.data .data.*) }
  . = ALIGN(8);
  .bss : { *(.dynbss) *(.bss .bss.*) *(COMMON) . = ALIGN(8); }
  /DISCARD/ : { *(.comment) *(.note .note.*) *(.ctors .ctors.* .dtors .dtors.*) }
}
