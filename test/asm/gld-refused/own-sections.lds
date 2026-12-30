/* refused: one pattern for several of the sections made for a loader: their order was another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) *(.hash) *(.gnu.hash) *(.dyn*) }
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
