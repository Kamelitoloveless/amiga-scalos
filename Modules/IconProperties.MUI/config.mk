# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

ICONOBJMCC_DIR	= $(TOPLEVEL)/common/IconobjectMCC
SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(SASLIB_DIR)
vpath	%.c	$(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/IconProperties_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-lmui
