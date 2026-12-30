# A harbour's boards for a day (bin/repr-asm kmake-check): recipes' lines that write a file, whatever word they begin with, and lines that write none. want.txt is
# what GNU make did, each line with the files it changed, `-` for none: test/asm/kmake-lines/record.sh.
quay := $(dir $(lastword $(MAKEFILE_LIST)))
if_changed = $(cmd_$(1))
.PHONY: day sweep
day: board.txt names.txt sweep
	@echo the day is set
	ln -sf board.txt today
cmd_board = cat $^ > $@
board.txt: tides.txt boats.txt crew.txt berth.txt flag.txt ropes.txt log.txt
	@mkdir -p old && echo "the board, at last"
	$(call if_changed,board)
	echo "hoisted by the harbour master" >> $@
	@[ -s $@ ] || echo "an empty board" >&2
tides.txt:
	echo 'high 06:12' > $@
boats.txt: $(quay)boats.list
	@test -s $<
	test -n "$<" && sort $< > $@
crew.txt: tides.txt
	@if [ -s tides.txt ]; then echo "two at the crane" > $@; else echo "none" > $@; fi
	@if [ -d $@ ]; then echo "no crew; a directory"; exit 1; fi
berth.txt:
	mkdir -p plans; echo 'berth 3' > plans/third; cat plans/third > $@
flag.txt: tides.txt
	ln -sf tides.txt $@
ropes.txt:
	[ -e old/ropes ] || echo "new && dry" > $@
	@echo "ropes > hooks" > /dev/null 2>&1
define lines_of_log
@echo "06:00 calm" > $@
@test -s $@
echo "07:00 rain" >> $@
endef
log.txt:
	$(lines_of_log)
sweep:
	@test -d nets || echo "no nets to sweep"
	echo swept > sweep.log
plans/sea.txt plans/.draft.txt:
	mkdir -p plans; echo $@ > $@
# names by the shell's patterns, of files that are there and of files made before
names.txt: plans/sea.txt plans/.draft.txt
	echo $(patsubst $(quay)%,%,$(wildcard $(quay)notes/[lr]*.[ch] $(quay)notes/[!lr]*.c $(quay)notes/*.? $(quay)notes/.*.c $(quay)notes/[[:digit:]]* $(quay)*/)) > $@
	echo $(wildcard ./plans/*.txt plans/.*.txt plans/s[a-e]a.txt plans/[^s]*.txt plans/none.*) >> $@
