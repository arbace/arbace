/* links: SIZEOF_HEADERS with the script's own program headers */
PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS {
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  . = ASSERT(SIZEOF_HEADERS == 120, "one header and one program header");
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
