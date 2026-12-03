# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

SCALOS_LOCALE	= $(OBJDIR)/Find_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

ICONOBJMCC_DIR	= $(TOPLEVEL)/common/IconobjectMCC
SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(SASLIB_DIR)
vpath	%.c	$(SASLIB_DIR)

##############################################################################
# Check gcc



###############################################################################
# AmigaOS

LFLAGS	+=	-lmui
