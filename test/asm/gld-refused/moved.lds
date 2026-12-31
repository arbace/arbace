/* a program that moves itself; refused with an address in its text, the distance to a name nobody defines, an address the script gives as a number */
SECTIONS {
  . = 0;
  .text : { *(.text) }
  .gnu.hash : { *(.gnu.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .rela.dyn : { *(.rela.dyn) }
  .data : { *(.data) }
  .dynamic : { *(.dynamic) }
  seven = ABSOLUTE(7);
  /DISCARD/ : { *(.extra) *(.bss) *(.note.*) }
}
