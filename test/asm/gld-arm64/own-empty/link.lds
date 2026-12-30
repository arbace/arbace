/* each of ld's own behind a byte at an odd place, then several by one pattern, then a .bss, whose bytes would be read only without it */
SECTIONS
{
  . = 0x20001;
  own0 : { *(.beside0) *(.plt) }
  . = 0x20101;
  own1 : { *(.beside1) *(.rela.plt) }
  . = 0x20201;
  own2 : { *(.beside2) *(.rela.got) }
  . = 0x20401;
  own4 : { *(.beside4) *(.data.rel.ro) }
  . = 0x20501;
  own5 : { *(.beside5) *(.gnu.version) }
  . = 0x20601;
  own6 : { *(.beside6) *(.gnu.version_d) }
  . = 0x20801;
  several : { *(.beside7) *(.gnu.version*) }
  . = 0x20901;
  zeros : { *(.dynbss) *(.zeros) }
  code 0x30000 : { *(.text) *(.data) *(.bss) }
  got : { *(.got) *(.got.plt) }
  /DISCARD/ : { *(.relr.dyn) *(.rela.*) *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
