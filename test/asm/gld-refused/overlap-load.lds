/* error: two sections share load addresses */
PHDRS { one PT_LOAD; two PT_LOAD; }
SECTIONS {
  .text 0x10000 : { *(.text) QUAD(1) } :one
  .data 0x20000 : AT(0x10004) { *(.data) } :two
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
