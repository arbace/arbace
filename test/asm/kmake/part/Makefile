obj-y += a.o two.o
obj-$(CONFIG_PLAIN) += plain.o
obj-$(CONFIG_NONE) += word.o
obj-y += low/ taken.o gen.t.o
two-objs := x.o y.o
flags-y := -part-wide
flags_a.o = -of-$(stem-of)
remove_x.o := -base -good
$(obj)/y.o $(obj)/x.o: watch := watched
$(obj)/%.o: private FLAGS += -percent
$(obj)/two.o: private watch = kept
$(obj)/a.o: ./$(obj)/late.h $(obj)/gen.t.h $(obj)/x.h $(obj)/plain.v
cmd_static = static $* $< $@
$(obj)/x.h $(obj)/y.h: $(obj)/%.h: $(src)/%.c
	$(call if_changed,static)
cmd_long = long $*
cmd_short = short $*
$(obj)/%.v: $(src)/%.c
	$(call if_changed,long)
$(obj)/pl%.v: $(src)/pl%.c
	$(call if_changed,short)
$(obj)/late.h: | $(obj)/later.h
	$(call if_changed,late)
$(obj)/late.h: LATE := $(FLAGS)
FLAGS += -after
cmd_late = late $(LATE) $^ $@
$(obj)/later.h: ; $(call cmd,late)
