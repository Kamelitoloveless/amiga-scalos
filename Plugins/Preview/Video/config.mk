##############################################################################

include $(TOPLEVEL)/config.mk
include $(TOPLEVEL)/rules.mk

##############################################################################

COMMON_DIR	= $(TOPLEVEL)/common/Plugin
FFMPEG_DIR	= $(TOPLEVEL)/include/ffmpeg

INCLUDES	+= -I$(COMMON_DIR) -I$(FFMPEG_DIR)

vpath 	%.c	$(COMMON_DIR)

##############################################################################

LFLAGS	:=	\
		-lavcodec \
		-lavformat \
		-lavcodec \
		-lavutil \
		-lz \
		$(LFLAGS) \

##############################################################################

include $(COMMON_DIR)/config.mk

##############################################################################

# Check gcc


###############################################################################
# AmigaOS

INCLUDES	+=	#

LFLAGS	+=	-lmempools \
		-lnix \
		-lnixmain \
		-ldebug \
		-lamiga21 \
		-lamiga \
		-lstubs \
		-lm \
		-lgcc \
		-Wl,-Map,video.map \
#		--verbose \


COMPAT_OBJS =	$(OBJDIR)/compat_68k.o
