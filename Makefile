#===============================================================================
#
# Makefile for Everything in project
#
# Copyright (c) 2024, Malcolm H. McLean. All rights reserved.
#
#===============================================================================
#
# History Log
# 
# Ver		Date		What
# 1.1		2024-06-28	Initial version.
#
#===============================================================================

TARGETS		:= mftar
#TARGETS		:= mftar tt
PLATFORM	:= cygwin
TOPDIR		:= ..
CURPATH		:= $(shell pwd)
CURDIR		:= $(shell basename $(CURPATH))
MAKEDIR		:= d.make
SUBDIRS		:= Stash

NOW			:= $(shell date +%Y%m%d-%H%M%S)
BACKUPFILE	:= $(CURDIR)-$(NOW).tar
ZIPFILE		:= $(BACKUPFILE).gz
MAKEFLAGS	+= --no-print-directory
SHELL		:= /bin/sh

include $(MAKEDIR)/make.$(PLATFORM)

#-------------------------------------------------------------------------------

all:		$(TARGETS)

$(TARGETS)::
	@$(MAKE) -f $@.mak

install:	$(TARGETS)
	@for t in $(TARGETS) ; do \
		$(MAKE) -f $${t}.mak install ; \
	done

final:
	-@for t in $(TARGETS) ; do \
		$(MAKE) -f $${t}.mak final ; \
	done

#-------------------------------------------------------------------------------
# Housekeeping

clean:
	@rm -f *.o
	-@for t in $(TARGETS) ; do \
		$(MAKE) -f $${t}.mak clean ; \
	done

distclean:	clean
	rm -f .depend

include $(MAKEDIR)/make.depend

#-------------------------------------------------------------------------------
# Phoney targets are not real files so should never be created

.phoney::	install clean distclean

#===============================================================================
# vi: sw=4 ts=4 noexpandtab foldmethod=marker
#===============================================================================
