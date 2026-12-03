# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

TOOLTYPE_DIR	=  ../IconProperties.MUI
ICONOBJMCC_DIR	= $(TOPLEVEL)/common/IconobjectMCC
INT64_DIR	= $(TOPLEVEL)/common/Int64
FS_DIR	     	= $(TOPLEVEL)/common/Fs
SASLIB_DIR	= $(TOPLEVEL)/common/saslib

vpath	%.c	$(TOOLTYPE_DIR) $(ICONOBJMCC_DIR) $(INT64_DIR) $(FS_DIR) $(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/Information_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################

INCLUDES	+= 	-I$(TOOLTYPE_DIR) \
			-I$(ICONOBJMCC_DIR) \
			-I$(INT64_DIR) \
			-I$(FS_DIR) \
			-I$(SASLIB_DIR) \

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

INCLUDES	+=

LFLAGS	+=	-lmui
