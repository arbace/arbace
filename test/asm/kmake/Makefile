# A small tree of our own for bin/repr-asm kmake-check: what a make of many makes says, by GNU make (want.txt) and by arbace.asm.kmake.
here := $(realpath $(dir $(lastword $(MAKEFILE_LIST))))
__all: all
ifneq ($(second),yes)
# the first make begins another in the build's directory
export second := yes
export mode = $(kind) of $(what)
export unset
kind := made
export what := parts
export top := $(here)
given-here := lost
goals:= $(or $(MAKECMDGOALS),all)
.PHONY: again
$(goals): again ;
again:
	@$(MAKE) --no-print-directory -C $(O) \
	  -f $(here)/Makefile $(goals)
else
VPATH := $(top)
export VPATH
include $(top)/scripts/functions.mk
-include $(top)/no-such.mk
-include include/config/auto.conf

CC = cc
export CC
FLAGS := $(empty)
FLAGS += -base
FLAGS += $(call cc-option,-good)
FLAGS += $(call cc-option,-bad,-instead)
FLAGS +=
FLAGS += -last
ifdef CONFIG_PLAIN
FLAGS += -plain
endif
ifneq ($(CONFIG_WORD),none)
FLAGS += -word=$(CONFIG_WORD)
endif
export FLAGS
override CC += -driven
override depth += more
lib-list := $(patsubst %/, %/lib.a, part/ other/)
unexport what
undefine kind
kinds := $(flavor CC) $(flavor FLAGS) $(flavor kind) $(origin CC) $(origin FLAGS) $(origin mode) $(origin kind)

PHONY := all early final
all: image
early: include/early.h include/dir/version.h
filechk_early = echo "early $(kinds)"
include/early.h:
	$(call filechk,early)
cmd_version = echo "$(mode)" > $@
include/dir/version.h: | include/early.h
	$(call if_changed,version)

$(sort $(lib-list) names.list): . ;
.: early
	$(Q)$(MAKE) $(build)=. depth=1
cmd_joined = join $(lib-list) -o $@ [$(depth)] [$(MAKECMDGOALS)] $(filter --%,$(MAKEFLAGS)) $(if $(findstring depth,$(MAKEFLAGS)),deep)
joined: $(lib-list) names.list
	$(call if_changed,joined)
final: private kept := $(FLAGS)
final: export FLAGS = $(kept) -final
final: joined inherit
	$(Q)$(MAKE) -f $(top)/scripts/final.mk
cmd_inherit = inherit $(FLAGS) [$(kept)]
inherit:
	$(call if_changed,inherit)
image: joined final
	@:
	$(call cmd,seal)
cmd_seal = seal < finished > image
.PHONY: $(PHONY)
endif
