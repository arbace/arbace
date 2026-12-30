include $(top)/scripts/functions.mk
names := $(file < names.list)
cmd_final = finish $(names) with $(FLAGS) $(unset) [$(what)]
cmd_one = one $< $(origin FLAGS) $(basename $@)
.quiet: ; $(call cmd,one)
first: finished
finished: $(names:.o=.fin)
	$(call if_changed,final)
%.fin: %.o
	$(call if_changed,one)
