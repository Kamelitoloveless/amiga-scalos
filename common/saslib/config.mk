ifndef $(TOPLEVEL)
	TOPLEVEL=$(shell pwd)/..
endif

###############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

###############################################################################
# Check compiler


###############################################################################
# AmigaOS

LFLAGS	+=	-lpm -lguigfx -lpreferences \
		-lscalos -lmcpgfx -lgcc -lnix -lnixmain \
		-lamiga21 -lamiga -lstubs
