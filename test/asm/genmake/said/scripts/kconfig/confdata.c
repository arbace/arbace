/* Not a program to run: the sentences of our own that stand for those of conf_write_heading of scripts/kconfig/confdata.c, in the shape arbace.asm.genmake asks for. */
void conf_write_heading()
{
	fprintf(fp, "%s\n", prefix);
	fprintf(fp, "%s Written by a tool for our tests, from the options below.\n", decoration);
	fprintf(fp, "%s %s\n", decoration, prompt);
	fprintf(fp, "%s\n", postfix);
}
