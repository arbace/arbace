# one directory, $(obj)
src := $(top)/$(obj)
whole:
obj-y :=
lib-y :=
flags-y :=
-include include/config/auto.conf
include $(top)/scripts/functions.mk
include $(kbuild-file)
FLAGS += $(flags-y)
members = $(foreach m,$(1),$(if $($(m:.o=-objs)),$($(m:.o=-objs)),$(m)))
composite := $(foreach m,$(obj-y),$(if $($(m:.o=-objs)),$(m)))
real := $(addprefix $(obj)/,$(call members,$(obj-y)))
dirs := $(patsubst %/,%,$(filter %/,$(real)))
objects := $(filter %.o,$(real))
stem-of = $(basename $(notdir $@))
part-of = $(if $(filter $@,$(objects)),y)
flags = -Wp,$(@D)/.$(@F).d $(filter-out $(remove_$(@F)),$(FLAGS)) $(flags_$(@F)) $(if $(part-of),-part) -DN=$(stem-of) [$*] [$(depth)] $(mode)
cmd_cc = $(CC) $(flags) -c -o $@ $<
define rule_cc
	$(call cmd_and_savecmd,cc)
	$(call cmd,$(watch))
endef
cmd_watched = watch $@ \
	twice
cmd_ar = rm -f $@; ar $@ $(filter-out FORCE,$^) | $(words $^) $(firstword $|)
cmd_list = { $(foreach m,$(filter-out FORCE,$^),$(if $(filter %/names.list,$m),cat $m,echo $m);) :; } > $@
cmd_given = { cat $(lastword $^) $<; } > $@
cmd_table = table $< > $*.c $*.h
whole: $(obj)/lib.a $(obj)/names.list
$(obj)/%.o: $(obj)/%.c FORCE
	$(call if_changed_rule,cc)
$(obj)/%.o: $(obj)/%.s
	$(call if_changed,ar)
# a file that comes ready, NAME.given, with whose it is before it
$(obj)/%: $(src)/%.given $(src)/whose
	$(call cmd,given)
$(obj)/%.t.c $(obj)/%.t.h: $(src)/%.table
	$(call cmd,table)
$(obj)/lib.a: $(objects) $(addsuffix /lib.a,$(filter-out .,$(dirs))) FORCE | $(dirs)
	$(call if_changed,ar)
$(obj)/names.list: $(objects) $(addsuffix /names.list,$(dirs))
	$(call if_changed,list)
$(addsuffix /lib.a,$(dirs)) $(addsuffix /names.list,$(dirs)): $(obj)/%: $(dirs) ;
$(foreach m,$(composite),$(eval $(obj)/$(m): $(addprefix $(obj)/,$($(m:.o=-objs)))))
cmd_link = ld -r $(LDFLAGS_$(@F)) -o $@ $^ $(watch)
$(addprefix $(obj)/,$(composite)): %.o:
	$(call if_changed,link)
$(obj)/lib.a: $(addprefix $(obj)/,$(composite))
.PHONY: $(dirs) whole FORCE
$(dirs):
	$(Q)$(MAKE) $(build)=$@
FORCE:
