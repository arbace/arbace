# A makefile of our own for arbace.asm.makefile and arbace.asm.made (bin/repr-asm make-check). want.txt is what GNU make 4.4.1 says of it:
# bin/repr-asm make-check --record.
show := late now more given cond nested called deep each words subst suffix wild hash dollars long brackets cmp orand value names order lines obj-y part last
base = one
late = $(base) and $(after)
now := $(base) and $(after)
after = two
base = three
more := a
more += $(base)
more += c # a comment
unset ?= was not set
given ?= $(unset)
given ?= twice
CONFIG_A := y
CONFIG_B := m
obj-$(CONFIG_A) += a.o part/
obj-$(CONFIG_B) += b.o
obj-$(CONFIG_C) += c.o
obj-y += d.o
ifeq ($(CONFIG_A),y)
  ifneq "$(CONFIG_B)" "y"
    cond := a without b
  else ifeq ($(shell never asked),)
    cond := never
  else
    cond := both
  endif
else ifdef CONFIG_B
  cond := b
endif
ifndef CONFIG_C
nested := no c
ifdef CONFIG_A
nested += but a
else
nested += nor a
endif
else
ifeq (x,x)
nested := c
endif
endif
pair = <$(1)|$2|$(3)>
called := $(call pair,a b,$(call pair,x,y),z,left out) $(call strip,  s  t )
twice = $(call pair,$(1),$(1))
deep := $(call twice,$(call twice,q))
each := $(foreach f,a b c,$(f)-$(CONFIG_A)$(if $(filter b,$f),!))
words := $(words $(more)) $(word 2,$(more)) $(wordlist 2,3,p q r s) $(firstword p q)$(lastword p q) $(sort c b a b)
subst := $(subst ee,EE,feet on the street) $(patsubst %.c,%.o,x.c y.h z.c) $(late:%o=%0) $(obj-y:.o=.c) $(filter-out %.o x,x y.o z)
suffix := $(suffix a/b.c d e.f/g h.tar.xz) $(basename a/b.c d h.tar.xz) $(dir a/b.c d) $(notdir a/b.c d) $(addprefix p/,a b) $(addsuffix .s,a b) $(join a b,.1 .2 .3) $(findstring b,abc)$(findstring z,abc)
wild := $(wildcard there/a.txt there/none.txt)
hash := a \# b
dollars := $$x $$$$ $(hash)
long := one \
        two\
three
brackets := $(subst x,[,f(x) and ${words}) $(call pair,(a,b),{c,d})
cmp := $(intcmp 1,2,less,same,more) $(intcmp 2,2,less,same,more) $(intcmp 3,2,less,same,more) [$(intcmp 3,3)$(intcmp 3,4)] $(intcmp 3,2,less,not less)
orand := $(or ,$(empty),x,$(error never)) [$(and x,$(empty),$(error never))] $(and x,y)
value := $(value late) $(origin late) $(origin nobody)
names = $(foreach v,A B C,$(CONFIG_$(v)))
define lines
first $(1)
	second \
  goes on
endef
include part/more.mk
-include part/none.mk
include part/edges.mk
include part/odd.mk
$(eval order := $(order) evaluated)

# a line's board: its times read out of a list, between the words around them
define board
	echo '"$(base)" is where line $(1) begins,' "$(2)   (three blanks)"; \
	echo; \
	echo every     ride   costs '$$2'; \
	sed -ne '$(times)' < $<; \
	echo "end of the board of $(1)"
endef
wrap = echo "\#include <$*.h>"
again = sed -ne 's/[^0-9]*\([0-9][0-9]*\)\(x*\)/<\1&\2>/g; /9/p; /^[]a]/s/a/[a]/p; /b\/c/{s:b/c:B:;p;p;}' < $<
define times
	/^stop/ { \
		s,stop[[:space:]]*,,; \
		s,^\([[:alpha:] ]*\) \([[:digit:]]*\):\([[:digit:]]*\) *\(.*\)$$,\2h\3 \1 \4,; \
		s, $$,,; \
		p; \
	}
endef
out/board.txt: there/a.txt FORCE
	$(call board,4,on weekdays)
out/again.txt: there/b.txt
	$(again)
out/%.h: there/%.h
	$(wrap)
out/special-%.h: there/%.txt
	echo special $* ; echo $@ $<
FORCE:
texts := $(texts) out/board.txt out/again.txt out/x.h out/special-a.h out/special-c.h
