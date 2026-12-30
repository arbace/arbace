/* refused: a loaded section in no program header: its place in the file was another */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) } :NONE
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
