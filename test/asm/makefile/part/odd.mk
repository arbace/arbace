# Where a value or a rule is easily taken for another: blanks, `override`, `!=`, a comma out of a value, names like a keyword's, which of two rules holds.
show += sorted cut fit ends dots added both isset blanks kept asked spaced again-called scoped heard matched marks named
none :=
gap := $(none) $(none)
clay := red$(gap)
glaze = $(gap)red
sorted := [$(filter ash%ash,ashash ash)] [$(filter ash%sh,ashsh ash)]
cut := $(basename kiln.d/pot kiln.d/pot.old .rc) $(suffix kiln.d/pot kiln.d/pot.old)
ends := $(subst ,.old,pot)$(subst ,,pot)
dots := $(dir pot) $(notdir kiln.d/pot)
added := $(join kiln pot shard,.a) $(wordlist 2,2,kiln pot shard)
fit := $(and kiln,pot) $(intcmp 7,7) $(sort pot ash pot)
void :=
ifdef void
isset := yes
endif
later = $(void)
ifdef later
isset += later
endif
$(foreach i,1 2 3 4 5 6 7 8,$(eval same$i := differs))
ifeq ($(clay),red)
same1 := same
endif
ifeq (red,$(glaze))
same2 := same
endif
ifeq "red " "red"
same3 := same
endif
ifeq (red ,	red)
same4 := same
endif
ifeq "$(glaze)" ' red'
same5 := same
endif
ifeq ( red,red)
same6 := same
endif
ifneq ($(none)$(gap),$(none))
same7 := differs too
endif
ifeq "red" "red" # as a remark
same8 := same
endif
both := $(foreach i,1 2 3 4 5 6 7 8,$(same$i))
override heat = low
heat = high
heat += higher
override heat += slow
heat := none
heat ?= any
warmth = 1
override warmth ?= 2
warmth = 3
override chill := 4
chill += 5
undefine heat
override gone = 6
override undefine gone
override riveted += told
riveted += again
blanks := [$(clay)] [$(glaze)]
kept := $(heat) $(origin heat), $(warmth) $(origin warmth), $(chill), [$(gone)] $(origin gone), $(riveted)
says != printf ' three\npots  \n\n'
echoed!=echo '$$(void)$$$$'
price :::= $$5 $(warmth)$$$$
price += $(void)$$
bang! = loud
asked := [$(says)] $(flavor says) [$(echoed)] [$(price)] $(flavor price) [$(value price)] $(bang!)
spaced := [$(shell printf '  two\n pots \n\n')]
comma := ,
pair-of = kiln,pot
coin = $$void
again-called := $(call subst,i,$(pair-of),wide) [$(call strip, $(coin)  b )] [$(call if,,$(coin),$$(clay))] $(call addsuffix,$(comma)x,a b) $(call words,$(pair-of) c,d) $(call value,pair-of) $(call foreach,i,a b,$$(i)$(coin)) $(call call,pair,1,2) $(call origin,pair-of)
$(foreach v,ash clay,$(eval heap += $$(v)))
$(foreach v,ash clay,$(eval pile := $(pile)$$(v)-))
through = $(origin 1) $(value 1) $(flavor 2)
scoped := $(foreach v,kiln $$,$(origin v) $(flavor v) $(value v)) $(origin v) [$(heap)] $(pile) $(call through,$(coin)) $(origin 1)
late-kiln = $(eval late-kiln := once $(origin late-kiln))$(late-kiln)
heard := $(late-kiln) $(late-kiln) $(flavor late-kiln)
shards = a.c %.c b\%.c b%.c b\a.c
matched := $(patsubst %.c ,%.o,$(shards)) | $(patsubst \%.c,Z%,$(shards)) | $(patsubst b\%.%,%\%%,$(shards)) | $(patsubst b\\%.c,<%>,$(shards)) | $(patsubst %.c,\%-%-%,$(shards)) | $(filter \%.c,$(shards)) | $(shards:.c=.%) | $(shards:\%.c=Z)
mark1 := one\\# not here
mark2 := two\\\# here \\ \x # not here
mark3 := $(subst #,;,three#$(none)) $(subst \#,;,\#) # not here
marks := [$(mark1)] [$(mark2)] [$(mark3)]
export-kiln := 1
override-kiln := 2
define-kiln := 3
else-kiln = 4
define = 5
include := 6
export = 7
private-kiln += 8
named := $(export-kiln)$(override-kiln)$(define-kiln)$(else-kiln)$(define)$(include)$(export)$(private-kiln)

# which of two rules, and what it needs first
out/two.txt: there/a.txt ; echo first $^
out/two.txt: there/x.h
out/two.txt: there/b.txt ; echo second '$< of $^' \# '# no remark'
out/two.txt: there/special-c.h
out/fixed.txt: out/%.txt: there/a.txt ; echo of a pattern $*
out/fixed.txt: there/b.txt ; echo of its own '[$*]' $^
out/whole.txt: out/whole.txt%: there/a.txt ; echo a stem of nothing '[$*]'
out/%.pot: there/%.txt ; echo first $@ $<
out/%.pot: there/%.h ; echo by the header $@ $<
out/%.pot: there/%.txt ; echo last $@ $<
out/%.jar: there/%.txt ; echo never
out/%.jar: there/%.txt
out/cup%.lid: there/a.txt ; echo '[$*]'
out/order.txt: there/a.txt | there/b.txt there/a.txt there/b.txt there/*.h ; echo '[$^] [$|] [$+]'
out/lone.txt:: there/a.txt ; echo '$^'
texts += out/two.txt out/fixed.txt out/whole.txt out/a.pot out/x.pot out/a.jar out/cup.lid out/cups.lid out/order.txt out/lone.txt out/own.txt out/all.txt
# a target's own: `?=` counts when nobody has set the name before the line
early = before
out/own.txt: slip ?= own
out/own.txt: early ?= own
out/own.txt: early ?= $(slip)
slip = everybody's
out/own.txt: slip += more
out/own.txt out/all.txt: slip2 ?= $(early)
out/own.txt: slip2 ?= second
out/%.txt: slip3 ?= pattern
out/own.txt: slip3 ?= target
out/all.txt: override grog = held
out/all.txt: grog = lost
out/all.txt: heard2 != echo by the shell
override marl = held
out/all.txt: marl = own
own-values = $(slip), $(early), $(slip2), $(slip3), $(grog), $(heard2), $(marl)
out/own.txt out/all.txt: ; echo "$(own-values)"
