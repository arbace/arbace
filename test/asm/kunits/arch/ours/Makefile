ifdef CONFIG_WIDE
        WIDTH := 64
        export WIDTH
endif
FLAGS := -one
FLAGS += $(call may,-two)
export FLAGS
ifeq ($(FLAGS),)
$(error no flags)
endif
libs-y += arch/ours/lib/
core-y += arch/ours/core/
drivers-$(CONFIG_LATE) += b/
