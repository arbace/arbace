	# no recipe: nothing before it is a rule
half := -a
half += $(shell echo b)
ifeq ($(half),)
part := none
else
part := some
endif
include/made.h: part = none
include/made.h: ; @echo nothing
last := x \
	y \
