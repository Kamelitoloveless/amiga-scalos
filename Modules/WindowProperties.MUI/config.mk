# $Date$
# $Revision$
#############################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

TOOLTYPE_DIR	=  ../IconProperties.MUI
SASLIB_DIR	= $(TOPLEVEL)/common/saslib
ICONOBJMCC_DIR	= $(TOPLEVEL)/common/IconobjectMCC
BITMAPMCC_DIR	= $(TOPLEVEL)/common/BitMapMCC
BACKFILLMCC_DIR	= $(TOPLEVEL)/common/BackfillMCC

vpath	%.c	$(TOOLTYPE_DIR) $(SASLIB_DIR) $(ICONOBJMCC_DIR) $(BITMAPMCC_DIR) $(BACKFILLMCC_DIR)

INCLUDES	+= 	-I$(TOOLTYPE_DIR) \
			-I$(SASLIB_DIR) \
			-I$(BITMAPMCC_DIR) \
			-I$(BACKFILLMCC_DIR) \
			-I$(ICONOBJMCC_DIR)

SCALOS_LOCALE	= $(OBJDIR)/WindowProperties_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################
# Check gcc

ifeq ($(MACHINE), ppc-morphos)

###############################################################################
# MorphOS

LFLAGS	+=	#


else
ifeq ($(MACHINE), ppc-amigaos)

###############################################################################
# AmigaOS4

LFLAGS	+=	#


else
ifeq ($(MACHINE), i386-aros)

###############################################################################
# i386-aros

LFLAGS	+=	-lmui -lutility


else

###############################################################################
# AmigaOS

LFLAGS	+=	-lmui

endif
endif
endif
