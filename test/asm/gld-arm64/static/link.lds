/* a program's three segments, each on pages of its own; the headers in the first */
OUTPUT_FORMAT("elf64-littleaarch64")
OUTPUT_ARCH(aarch64)
ENTRY(_start)
PHDRS
{
  text PT_LOAD FILEHDR PHDRS FLAGS(5);
  constants PT_LOAD FLAGS(4);
  data PT_LOAD FLAGS(6);
}
SECTIONS
{
  . = 0x500000 + SIZEOF_HEADERS;
  .text : { *(.text .text.*) } :text
  . = ALIGN(0x10000) + (. & 0xffff);
  .rodata : { *(.rodata .rodata.*) } :constants
  . = ALIGN(0x10000) + (. & 0xffff);
  .init_array : { PROVIDE_HIDDEN(first_of_list = .); KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array)) PROVIDE_HIDDEN(last_of_list = .); } :data
  .data : { *(.data .data.*) } :data
  . = ALIGN(8);
  .bss : { *(.bss .bss.*) . = ALIGN(8); } :data
  _end = .;
  /DISCARD/ : { *(.comment) *(.note .note.*) }
}
