##############################################################################
# $Date$
# $Revision$
##############################################################################

ifndef TOPLEVEL
	TOPLEVEL=$(shell pwd)/../..
endif

###############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

LFLAGS	+=	-nostartfiles -lnix -lnixmain -lamiga -lstubs
