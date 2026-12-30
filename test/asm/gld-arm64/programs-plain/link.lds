PHDRS { all PT_LOAD FILEHDR PHDRS FLAGS(5); way PT_DYNAMIC; }
SECTIONS
{
  . = SIZEOF_HEADERS;
  .gnu.hash : { *(.gnu.hash) } :all
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version : { *(.gnu.version) }
  .rodata : { *(.rodata) }
  .text : { *(.text) }
  .got : { *(.got) *(.got.plt) }
  .dynamic : { *(.dynamic) } :all :way
  /DISCARD/ : { *(.data) *(.bss) *(.plt) *(.rela.*) }
}
