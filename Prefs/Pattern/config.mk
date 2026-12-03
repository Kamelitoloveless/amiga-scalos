# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

SCALOS_LOCALE	= $(OBJDIR)/ScalosPattern_locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-lnix \
		-lnixmain \
		-lmui \
		-lamiga21 \
		-lamiga \
		-lstubs
