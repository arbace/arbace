/* error: two sections share addresses, each in a segment of its own */
PHDRS { one PT_LOAD; two PT_LOAD; }
SECTIONS {
  .text 0x10000 : { *(.text) QUAD(1) } :one
  .data 0x10004 : AT(0x20000) { *(.data) } :two
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
