/* three assignments, two of them to names of the object */
SECTIONS
{
  fir = ash; yew = elm;
  trees 0x20000 : { *(.text) *(.data) }
  oak = ash;
  rest : { *(.relr.dyn) *(.got.plt) *(.got) }
  /DISCARD/ : { *(.bss) *(.dynstr) *(.dynamic) *(.dynsym) *(.gnu.hash) *(.hash) }
}
