##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

COMMON_DIR	= $(TOPLEVEL)/common/Plugin
SASLIB_DIR	= $(TOPLEVEL)/common/saslib

INCLUDES	+= -I$(COMMON_DIR) -I$(SASLIB_DIR)

vpath 	%.c	$(COMMON_DIR) $(SASLIB_DIR)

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
