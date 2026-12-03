# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

MKDIR   	= mkdir -p #makedir force
DT_DIR		= scalos:IconDatatypes/datatypes

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

LFLAGS	+=	-nostartfiles -ldebug -lmempools -lpng -lz -lm -lgcc \
		-lnix -lamiga21 -lamiga -lstubs
