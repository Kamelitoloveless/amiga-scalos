# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(SASLIB_DIR)
vpath	%.c	$(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/NewDrawer_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################
# Check gcc

ifeq ($(MACHINE), ppc-morphos)

###############################################################################
# MorphOS

INCLUDES	+= 	#

LFLAGS	+=	#


else
ifeq ($(MACHINE), ppc-amigaos)

###############################################################################
# AmigaOS4

INCLUDES	+= 	#

LFLAGS	+=	#


else
ifeq ($(MACHINE), i386-aros)

###############################################################################
# i386-aros

INCLUDES	+= 	#

LFLAGS	+=	-lmui


else

###############################################################################
# AmigaOS

INCLUDES	+= 	#

LFLAGS	+=	-lmui

endif
endif
endif
