##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-lscalos -lpreferences -lnix -lnixmain -lamiga2 -lamiga -lstubs
