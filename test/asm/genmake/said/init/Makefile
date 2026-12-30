# The recipe of our own that stands for one of the kernel's init/Makefile: 64 characters of what is said of a build (`about`: record.sh), and the words around them.
filechk_uts_version = \
	utsver=$$(printf %.64s "$(about)"); \
	echo '$(pound)define OUR_BUILD' \""$$utsver"\"
