SHELL		=	/bin/sh

ifndef MACHINE
	MACHINE		=	m68k-amigaos
endif

ifneq ($(MACHINE),m68k-amigaos)
$(error This checkout supports classic AmigaOS 3 only (MACHINE=m68k-amigaos))
endif

ifndef CROSS
	CROSS = 1
endif
export CROSS

ifeq ($(MAKECMDGOALS),install)
	SVNVERSION	=	0000
endif
ifeq ($(MAKECMDGOALS),clean)
	SVNVERSION	=	0000
endif
ifeq ($(MAKECMDGOALS),nodebug)
	SVNVERSION	=	0000
endif
ifndef SVNVERSION
	SVNVERSION	=	$(shell svnversion -n)
endif

ifndef AMIGA_CROSS_PREFIX
	AMIGA_CROSS_PREFIX := /home/kamelito/ApolloCrossDev/Compilers/GCC-6.50-Dev
endif

AMIGA_TARGET_PREFIX	=	$(AMIGA_CROSS_PREFIX)/m68k-amigaos
AMIGA_BIN_PREFIX	=	$(AMIGA_CROSS_PREFIX)/bin

CC		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-gcc
AS		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-as
LD		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-ld
AR		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-ar
RANLIB		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-ranlib
STRIP		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-strip
DUMP		=	$(AMIGA_BIN_PREFIX)/m68k-amigaos-objdump

CODETYPE	=	M68K

WARNINGS	=	-Wall -Wno-parentheses -Wno-unused -Wno-missing-braces \
			-Wno-multichar
CPU		=	-m68020-60
OPTIONS		=	-noixemul -msoft-float -fno-strict-aliasing
OPTIMIZE	=	-O2 -fomit-frame-pointer

INCLUDES	=	-I$(TOPLEVEL)/common/IconobjectMCC \
			-I$(TOPLEVEL)/include

DEBUG		=	-g
LFLAGS		=	-noixemul -L $(TOPLEVEL)/68k-gcc-lib \
			-L$(AMIGA_TARGET_PREFIX)/lib \
			-L$(AMIGA_TARGET_PREFIX)/libnix/lib

CFLAGS		=	$(WARNINGS) $(OPTIMIZE) $(DEBUG) $(CPU) $(OPTIONS) $(INCLUDES) -I.
SFLAGS		=	--strip-all --strip-unneeded --remove-section .comment
DFLAGS		=	--syms --reloc --disassemble-all
ASFLAGS		=

LIBPATH		=	$(AMIGA_TARGET_PREFIX)/libnix/lib
STARTUP		=
OBJDIR		=	.obj_os3
BINDIR		=	.bin_os3

DEFINES		=	-D$(CODETYPE) -D__UtilityBase=UtilityBase \
			-DSVN_VERSION=$(SVNVERSION)

CD		=	cd
CP		=	cp
RM		=	rm
ECHO		=	echo
MKDIR		=	mkdir
LN		=	ln
SED		=	sed
CATCOMP		=	CatComp
ifndef FLEXCAT
	FLEXCAT		=	/home/kamelito/ApolloOS/bin/linux-x86_64/tools/flexcat
endif

TOOLSDIR	=	$(TOPLEVEL)/tools
FIXDEPS		=	$(TOOLSDIR)/fixdeps
