/* ends: what is asserted in a section nothing is put into was never asked */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .nobody : { *(.nobody) ASSERT(0, "nothing stands here"); }
  .data : { *(.data) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
