##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

COMMON_DIR	= $(TOPLEVEL)/common/Plugin

INCLUDES	+= -I$(COMMON_DIR)

vpath 	%.c	$(COMMON_DIR)

##############################################################################

include $(COMMON_DIR)/config.mk

##############################################################################

INCLUDES	+= -I. -Ivolumegauge -Iwbrexx

vpath	%.c	volumegauge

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
