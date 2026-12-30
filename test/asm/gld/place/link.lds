ENTRY(_start)
PHDRS { text PT_LOAD FLAGS(5); data PT_LOAD FLAGS(6); }
SECTIONS
{
  . = 0x400000;
  .text : { *(.text.b .text.a) *(.text) } :text
  .tab : { KEEP(*(SORT(.tab.*))) }
  .al : { *(SORT_BY_ALIGNMENT(.al.*)) }
  .only : { *b.o(.only) *(EXCLUDE_FILE(*b.o) .only) }
  . = ALIGN(CONSTANT(MAXPAGESIZE));
  .data : { *(.d.x[0-9]*) *(.d.late) *(.d.early) *(.d.?q) *(.data) } :data
  .bss : { *(.bss) }
  /DISCARD/ : { *(.drop.*) *(.note.*) }
}
