# The recipes of our own that stand for two of the kernel's first makefile, in the shape arbace.asm.genmake asks for; record.sh has make run them.
define filechk_utsrelease.h
	test -n "$(KERNELRELEASE)" || echo 'no release' >&2; \
	echo \#define OUR_RELEASE \"$(KERNELRELEASE)\"
endef

define filechk_version.h
	if test 255 -lt $(SUBLEVEL); then echo \#define OUR_CODE $(shell echo $$((($(VERSION) * 256 + $(PATCHLEVEL)) * 256 + 255))); \
	else echo \#define OUR_CODE $(shell echo $$((($(VERSION) * 256 + $(PATCHLEVEL)) * 256 + $(SUBLEVEL)))); fi; \
	echo '#define OUR_CODE_OF(first, second, third)   \
	ours(first, second, third)'; \
	echo \#define OUR_FIRST $(VERSION); \
	echo \#define OUR_SECOND $(PATCHLEVEL); \
	echo \#define OUR_THIRD $(SUBLEVEL)
endef
