# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(SASLIB_DIR)
vpath	%.c	$(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/FormatDisk_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)
DEFINES += -DSCALOSLOCALE=$(SCALOS_LOCALE)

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

DEFINES	+= -DINTUITION_PRE_V36_NAMES

else

###############################################################################
# AmigaOS

INCLUDES	+= 	#

LFLAGS	+=	#

endif
endif

