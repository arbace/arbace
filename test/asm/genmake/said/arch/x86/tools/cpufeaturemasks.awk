# Not a script to run: the sentences of our own that stand for those of arch/x86/tools/cpufeaturemasks.awk, in the shape arbace.asm.genmake asks for.
	print "// masks of ours";
	print "#pragma masks";
	print "// part";
	printf "// kind %s\n", s;
	print "// names:";
	printf "//%s,\n", fstr;
	printf "//%s.\n", fstr;
	printf "#define OUR_%s_%d  0x%08x\n", s, i, masks[i];
	printf "#define OUR_%s_HAS(n) ( \\\n", s;
	printf "\t0 \\\n";
	printf "\t| (word(n) == %d && OUR_%s_%d) \\\n", i, s, i;
	printf "\t| never(n) \\\n";
	printf "\t)\n";
	print "// end of ours";
