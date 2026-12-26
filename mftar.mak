#===============================================================================
#
# Makefile for mftar
#
# Copyright (c) 2024, Malcolm McLean. All rights reserved.
#
#===============================================================================
#
# History Log
# 
# Ver		Date		What
# 1.1		2024-06-28	Initial version.
#
#===============================================================================

TARGET		:= mftar
PLATFORM	:= cygwin
TOPDIR		:= ..
MAKEDIR		:= d.make
SHELL		:= /bin/sh

include $(MAKEDIR)/make.$(PLATFORM)

# Components for objects that have a header file
OCOMPONENTS	:= main option app dsk_sel dsk_img cro_dsk_img uni_dsk_img

# Components for utilities that have no header file
UCOMPONENTS	:= 

# Libraries that the target depends on
#DEPLIBS		:= $(LIBDIR)/libmm++.a
DEPLIBS		:= 

# Libraries to link with the target
LIBS		:= -lmm++ -lstdc++

# Warning flags for the compiler
WFLAGS		:= -Wall -Wextra -Wshadow -Wno-unused-parameter -Wunused -Wcast-align -Wcast-qual -Wpointer-arith -Wwrite-strings -Wmissing-declarations -Wundef

#----- Shouldn't need to change anything below this line -----------------------

OBJDIRD		:= $(TARGET)d
OBJDIRN		:= $(TARGET)n
ifdef DEBUG
OBJDIR		:= $(OBJDIRD)
DFLAGS		:= -DDEBUG
else
OBJDIR		:= $(OBJDIRN)
DFLAGS		:= -UDEBUG
endif

INCFLAGS	:= -I$(INCLUDEDIR)
LIBFLAGS	:= -L$(LIBDIR)

CXXFLAGS	:= -g -O2 -pipe $(WFLAGS) -pedantic -fno-common $(INCFLAGS)

COMPONENTS	:= $(OCOMPONENTS) $(UCOMPONENTS)
HEADERS		:= $(foreach comp, $(OCOMPONENTS), $(comp).h)
#OBJECTS		:= $(foreach comp, $(COMPONENTS), $(OBJDIR)/$(comp).o)
OBJECTS		:= $(foreach comp, $(COMPONENTS), $(comp).o)

#
# Configuration parameters for object modules.
#
CPPFLAGS	:= $(INCFLAGS) -std=c++20 $(DFLAGS)
CPPFLAGS	+= -DPROGRAM=$(TARGET)

LDFLAGS		:= $(LIBS) $(LIBFLAGS)

#-------------------------------------------------------------------------------

all:		$(TARGET)
	@echo $(TARGET) is up to date

$(TARGET)::	$(DEPLIBS) $(OBJECTS)
	$(CC) $(OBJECTS) $(CFLAGS) $(LDFLAGS) -o $@
	chmod 775 $@

.PRECIOUS:	$(TARGET)

#-------------------------------------------------------------------------------

final:		$(TARGET)
	strip $(TARGET)
	@echo Final $(TARGET) is up to date

install:
	$(INSTALL) $(TARGET)$(EXEEXT) $(BINDIR)


clean:
	rm -f $(OBJDIRD)/*.o
	rm -f $(OBJDIRN)/*.o
	@echo $(TARGET) is clean

.phoney:	all final install clean

#-------------------------------------------------------------------------------

#include $(MAKEDIR)/make.suffixes
include .depend

#===============================================================================
# vi: sw=4 ts=4 noexpandtab foldmethod=marker
#===============================================================================
