# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

MKDIR   	= mkdir -p #makedir force
DT_DIR		= scalos:IconDatatypes/datatypes
MCPGFX_DIR	= $(TOPLEVEL)/common/McpGfx

##############################################################################
# Check gcc

###############################################################################
# AmigaOS

INCLUDES	+=	-I$(MCPGFX_DIR)/

LFLAGS	+=	-nostartfiles -ldebug -lnix -lamiga -lstubs
