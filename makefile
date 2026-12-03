SVNVERSION ?= $(shell svnversion -n 2>/dev/null || echo 0000)
export SVNVERSION

include makefile-new
