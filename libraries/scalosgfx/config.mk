# $Date$
# $Revision$

ifndef TOPLEVEL
	TOPLEVEL=$(shell pwd)/../..
endif

###############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

LFLAGS	+=	-nostartfiles -lm -ldebug -lgcc -lnix -lnixmain -lamiga -lstubs
