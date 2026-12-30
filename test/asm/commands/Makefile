# A small project of our own for bin/repr-asm symver-check and recorded-check (nkt-1228; doc/core/KERNEL-HOST-SURVEY.md §6): its recipes ask of the shell what a kernel's build asks of it, where several programs together do
# one thing, in words of our own. The checks read the commands by arbace.asm.makefile; none of them is run but by the steps of arbace.asm.kbuild. A real build's commands: recorded-check --build BUILD.
CPP := /x/gcc -E
CPPFLAGS := -Iours -DUNIT='"u"'
tool := ./host/genksyms

# the versions of what an object exports: asked only where nm shows an export, the compiler's text to the tool, its answer behind the object's record
exports = nm $(1) 2>/dev/null | grep -q " __export_symbol_"
versions-c = if $(call exports,$(1)); then \
	  $(CPP) $(CPPFLAGS) src/$(2) | $(tool) >> $(3); \
	fi
# (an assembler's object: its C text is made up, two headers and a line for each export)
versions-s = if $(call exports,$(1)); then \
	  { echo "// ours"; echo "\#include <ours/types.h>"; \
	    nm $(1) | sed -n "s/^.*__export_symbol_\([a-z0-9_]*\)$$/OURS(\1);/p"; } \
	  | $(CPP) -Iours -xc - | $(tool) >> $(3); \
	fi
d/u.o:
	$(call versions-c,$@,d/u.c,d/u.said)
d/s.o:
	$(call versions-s,$@,d/s.S,d/s.said)
d/other.o:
	if $(call exports,$@); then $(CPP) src/d/u.c | $(tool) -v >> d/u.said; fi
d/unasked.o:
	if nm $@ 2>/dev/null | grep -q " T "; then $(CPP) src/d/u.c | $(tool) >> d/u.said; fi

# a stub that may hold no address but in its debugging sections: a copy without them is looked at, then written over
b.stub.o: b.o
	strip --strip-debug -o $@ $<; \
	if objdump -r $@ | grep R_X86_64_64; then echo "an address in $@" >&2; /bin/false; fi; \
	objcopy --remove-section=.n1 $< $@

# a library with nothing left in it for a loader
x.so: a.o
	ld -o $@ -shared $<; if readelf -rW $@ | grep -v _NONE | grep -q "R_[A-Z0-9_]*"; then rm -f $@; exit 1; fi

# names, a line each; the members of archives, the compiler's own left out; two files, the first filled up to a page
order: d/a.o b.o
	{ $(foreach o,$^,echo $(o);) } > $@
names: x.a /g/libgcc.a
	for a in $^; do case $${a} in *libgcc.a) ;; *) ar t $${a} ;; esac done > $@
image: head body
	(dd status=none conv=sync bs=4k if=$(word 1,$^); cat $(word 2,$^)) > $@
# a file packed and its size behind it; the relocations of a program; the parts a list names moved to the front
packed: body
	{ cat $< | sh src/scripts/xz_wrap.sh; printf \\001\\002\\000\\000; } > $@
moves: prog
	host/relocs $< > $@; host/relocs --abs-relocs $<
front: x.a
	ar mPi $$(ar t $< | sed -n 1p) $< $$(ar t $< | grep -F -f list)
