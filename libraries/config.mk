ifndef TOPLEVEL
	TOPLEVEL=$(shell pwd)/..
endif

###############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

LFLAGS	+=	-lnix -lnixmain -lamiga -lstubs
