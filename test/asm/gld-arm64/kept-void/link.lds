/* one kept, one not, one nobody has, and one behind everything */
SECTIONS
{
  .text 0x20000 : { *(.text) }
  .hollow : { KEEP(*(.hollow)) }
  one = .;
  .data : { *(.data) }
  .loose : { *(.loose) }
  two = .;
  .nobody : { KEEP(*(.nobody)) }
  .got : { *(.got) *(.got.plt) *(.bss) }
  .last : { three = .; KEEP(*(.last)) }
  /DISCARD/ : { *(.relr.dyn) *(.rela.*) *(.dynstr) *(.dynamic) *(.gnu.hash) *(.dynsym) *(.hash) }
}
