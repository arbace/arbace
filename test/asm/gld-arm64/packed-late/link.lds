/* each .farN stands 0x1000 further on while the table has more than so many bytes, or none: the shorter it is, the closer the places, the fewer words they need */
SECTIONS
{
  rest 0x30000 : { *(.got) *(.text) *(.got.plt) }
  . = 0x31000;
  .relr.dyn : { *(.relr.dyn) }
  . = 0x32000;
  .data : { *(.data) }
  . += (SIZEOF(.relr.dyn) > 64 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far1 : { *(.far1) }
  . += (SIZEOF(.relr.dyn) > 56 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far2 : { *(.far2) }
  . += (SIZEOF(.relr.dyn) > 48 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far3 : { *(.far3) }
  . += (SIZEOF(.relr.dyn) > 40 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far4 : { *(.far4) }
  . += (SIZEOF(.relr.dyn) > 32 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far5 : { *(.far5) }
  . += (SIZEOF(.relr.dyn) > 24 || SIZEOF(.relr.dyn) == 0) * 0x1000;
  .far6 : { *(.far6) }
  /DISCARD/ : { *(.bss) *(.dynamic) *(.hash) *(.gnu.hash) *(.dynsym) *(.dynstr) }
}
