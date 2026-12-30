obj-y := deep.o ../low/up.o
FLAGS := $(filter-out -b%,$(FLAGS))
flags_deep.o += $(call cc-option,-good -bad) $(subst /, ,$(obj))
$(obj)/up.o $(obj)/../low/up.o: FLAGS := up
