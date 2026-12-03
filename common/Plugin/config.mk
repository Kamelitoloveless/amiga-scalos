##############################################################################
# Check gcc


###############################################################################

BEGIN_OBJS	:= $(OBJDIR)/plugin-classic.o
END_OBJS	:=


ifeq ($(MACHINE), m68k-amigaos)
LFLAGS		+= -nostartfiles
LFLAGS2		= $(LFLAGS)
endif
