# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(SASLIB_DIR)
vpath	%.c	$(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/Execute_Command_Locale.h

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

LFLAGS	+=	-lauto

else
ifeq ($(MACHINE), i386-aros)

###############################################################################
# i386-aros

INCLUDES	+= 	-DMUI_OBSOLETE

LFLAGS	+=	-lmui -larossupport -lasl -lgraphics

else

###############################################################################
# AmigaOS

INCLUDES	+= 	#

LFLAGS	+=	-lmui

endif
endif
endif
