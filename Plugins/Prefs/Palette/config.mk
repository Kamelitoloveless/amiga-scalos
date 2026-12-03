##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

DATATYPESMCC_DIR  = $(TOPLEVEL)/common/DataTypesMCC
COMMON_DIR	= $(TOPLEVEL)/common/Plugin

INCLUDES	+= -I$(DATATYPESMCC_DIR) -I$(COMMON_DIR)

SCALOS_LOCALE	= $(OBJDIR)/ScalosPalette_locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

vpath 	%.c	$(COMMON_DIR)

##############################################################################

include $(COMMON_DIR)/config.mk

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-lmempools \
		-ldebug \
		-lmui \
		-lnix \
		-lnixmain \
		-lamiga21 \
		-lamiga \
		-lstubs \
