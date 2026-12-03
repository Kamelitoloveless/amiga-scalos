# $Date$
# $Revision$
##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

ICONOBJMCC_DIR	= $(TOPLEVEL)/common/IconobjectMCC
AMISSL_INC_DIR	= /gg/amissl-v3-sdk/include/include_h

SCALOS_LOCALE	= $(OBJDIR)/Updater_Locale.h

CFLAGS += -D SCALOSLOCALE=$(SCALOS_LOCALE)

##############################################################################
# Check gcc


###############################################################################
# AmigaOS

OPTIONS		:=	$(filter-out -noixemul,$(OPTIONS))
CFLAGS		:=	$(filter-out -noixemul,$(CFLAGS)) -mcrt=clib2
LFLAGS		:=	-mcrt=clib2 \
			-L$(TOPLEVEL)/68k-gcc-lib \
			-L$(AMIGA_TARGET_PREFIX)/clib2/lib \
			$(filter-out -noixemul,$(LFLAGS))

INCLUDES	+=      -I$(AMISSL_INC_DIR)\

LFLAGS	+=	-nodefaultlibs \
		-Wl,--start-group \
		-lcurl \
		-lamissl \
		-lmui \
		-lz \
		-lc \
		-lm \
		-ldebug \
		$(AMIGA_TARGET_PREFIX)/lib/libamiga.a \
		-lstubs \
		-lgcc \
		-Wl,--end-group \
		-Wl,--wrap=ioctl \

CFLAGS		+=	-Dfd_set=APTR
