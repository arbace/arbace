/* Our own writing: a static program for x86-64 under Linux that runs wherever it is put, linked by Arbace's own linker (arbace.asm.gld): text, constants and data on pages of their own rights,
 * the start's lists between the names musl's start code asks for, and the loader's tables, by which that start code (musl's rcrt1) corrects the addresses in the data. */
OUTPUT_FORMAT("elf64-x86-64")
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)
PHDRS
{
  text PT_LOAD FILEHDR PHDRS FLAGS(5);
  rodata PT_LOAD FLAGS(4);
  data PT_LOAD FLAGS(6);
  loader PT_DYNAMIC FLAGS(6);
  threads PT_TLS FLAGS(4); /* (native-link leaves this line out of a program without thread-local objects) */
}
SECTIONS
{
  . = SIZEOF_HEADERS; /* (the headers in the text: the start code finds the thread-local template by them) */
  .init : { KEEP(*(.init)) } :text
  .text : { *(.text .text.*) } :text
  .fini : { KEEP(*(.fini)) } :text
  . = ALIGN(0x1000);
  .rodata : { *(.rodata .rodata.*) } :rodata
  .eh_frame : { KEEP(*(.eh_frame)) } :rodata
  .gnu.hash : { *(.gnu.hash) } :rodata
  .dynsym : { *(.dynsym) } :rodata
  .dynstr : { *(.dynstr) } :rodata
  .rela.dyn : { *(.rela.dyn .rela.got .rela.plt .rela.ifunc) } :rodata
  . = ALIGN(0x1000);
  .tdata : { *(.tdata .tdata.*) } :data :threads
  .tbss : { *(.tbss .tbss.*) } :data :threads
  .init_array : { PROVIDE_HIDDEN(__preinit_array_start = .); PROVIDE_HIDDEN(__preinit_array_end = .); PROVIDE_HIDDEN(__init_array_start = .); KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) PROVIDE_HIDDEN(__init_array_end = .); } :data
  .fini_array : { PROVIDE_HIDDEN(__fini_array_start = .); KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*))) KEEP(*(.fini_array)) PROVIDE_HIDDEN(__fini_array_end = .); } :data
  .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) } :data
  .dynamic : { *(.dynamic) } :data :loader
  .ctors : { KEEP(*(.ctors .ctors.* .dtors .dtors.*)) } :data
  .data : { *(.data .data.*) } :data
  . = ALIGN(8);
  .bss : { *(.bss .bss.*) *(COMMON) . = ALIGN(8); } :data
  _end = .;
  ASSERT(SIZEOF(.ctors) == 0, "an object lists constructors in .ctors or .dtors, which no start code here calls: .init_array and .fini_array are the lists")
  /DISCARD/ : { *(.comment) *(.note .note.*) }
}
