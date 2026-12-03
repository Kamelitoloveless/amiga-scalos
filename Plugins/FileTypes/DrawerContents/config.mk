# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

COMMON_DIR	= $(TOPLEVEL)/common/Plugin
SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(COMMON_DIR) -I$(SASLIB_DIR)

SCALOS_LOCALE	= $(OBJDIR)/DrawerContents_locale.h

CFLAGS 		+= -D SCALOSLOCALE=$(SCALOS_LOCALE)

vpath 	%.c	$(COMMON_DIR) $(SASLIB_DIR)

##############################################################################

include $(COMMON_DIR)/config.mk

##############################################################################

# Check gcc


###############################################################################
# AmigaOS

INCLUDES	+=	#

LFLAGS	+=	-lmempools \
		-ldebug \
		-lamiga21 \
		-lamiga \
		-lstubs
