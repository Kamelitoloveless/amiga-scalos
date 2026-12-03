##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

PREFS_DIR	= ./prefs
COMMON_DIR	= $(TOPLEVEL)/common/Plugin

INCLUDES	+= -I$(COMMON_DIR)

vpath 	%.c	$(COMMON_DIR) $(PREFS_DIR)

##############################################################################

include $(COMMON_DIR)/config.mk

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-lmempools \
		-lnix \
		-lnixmain \
		-lamiga21 \
		-lamiga \
		-lstubs \
