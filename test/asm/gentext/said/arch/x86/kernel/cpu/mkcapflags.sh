# Not a script to run: the sentences of our own that stand for those of arch/x86/kernel/cpu/mkcapflags.sh, in the shape arbace.asm.gentext asks for.
echo "static const text $ARRAY[$SIZE] = { // a table"
printf "\t<%s + %s>%.*s: %s;\n" "$PFX$NAME" "$POSTFIX" "$TABCOUNT" "$TABS" "$VALUE"
printf "\t<%s>%.*s: %s;\n" "$PFX$NAME" "$TABCOUNT" "$TABS" "$VALUE"
echo "}; // of it"
echo "// three tables of names"
echo "#include <ours/names.h>"
echo "// the first"
echo "// for all"
dump_array "our_names" "WORDS" "X86_FEATURE_" "" $2
echo "// the second"
dump_array "our_faults" "FAULTS" "X86_BUG_" "OUR_WORDS" $2
echo "// the third"
echo "// it is for guests"
echo "#if GUESTS"
echo "#include <ours/guests.h>"
echo "// and no more"
dump_array "our_guests" "GUEST_WORDS" "VMX_FEATURE_" "" $3
echo "#endif // guests"
