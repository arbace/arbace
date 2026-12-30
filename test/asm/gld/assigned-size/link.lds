PHDRS { all PT_LOAD FLAGS(7); }
SECTIONS
{
  . = 0x10000;
  .text : { *(.text) } :all
  .data : { *(.data) }
  oak = ash; yew = elm; fir = ash;
  /DISCARD/ : { *(.bss) *(.note.*) }
}
