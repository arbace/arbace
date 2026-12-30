# The functions by the names Kbuild documents, for GNU make: they write down what they are asked to do. arbace.asm.kmake does its own by these names.
empty :=
space := $(empty) $(empty)
Q := @
# what a directory has of the two files that may say what is made in it; the first of them counts
sayings = $(wildcard $(addprefix $(src)/,Kbuild Makefile))
kbuild-file = $(firstword $(sayings))
noted = $(file >>$(LOG),$(2)$@	$(1))@mkdir -p $(dir $@) && $(if $(filter {%,$(1)),$(1),touch $@ $(3))
if_changed = $(call noted,$(cmd_$(1)))
if_changed_dep = $(if_changed)
if_changed_rule = $(rule_$(1))
cmd_and_savecmd = $(if_changed)
cmd = $(if $(strip $(cmd_$(1))),$(call noted,$(cmd_$(1)),also ),@:)
filechk = $(call noted,$(filechk_$(1)),text )
__cc-option = $(if $(filter $(3),$(KNOWN)),$(3),$(4))
cc-option = $(call __cc-option,$(CC),$(FLAGS),$(1),$(2))
build := -f $(top)/scripts/build.mk obj
