## 
# @file Makefile
# @author Alan Onyme
# 
# @version 5.3
# @date 2002-02-16
# 
# @copyright Copyright (c) 2002 Alan Onyme
# 

CC = gcc

CURDIR="/ubs/home/etud/2021/e2100011/Mes documents/Master/M1/Secure Programming/Project Lab/project/tp1.2/door-locker-project"
DEBUGFLAGS = -fdebug-prefix-map=$(CURDIR)=. -ggdb
BASECFLAGS = -O1 -Wextra -Wall -Isrc/validation -Isrc/action
LEGCFLAGS  = -fno-stack-protector -z execstack -no-pie -fno-PIE
LEGLDFLAGS = -z execstack -no-pie

CFLAGS  = $(BASECFLAGS) $(DEBUGFLAGS) $(LEGCFLAGS)
LDFLAGS = $(LEGLDFLAGS)

# A makefile function to strip debug symbols
define gendbg =
@echo "-- Extracting Debug Symbols from $@ to $@.dbg before stripping..."
objcopy --only-keep-debug $@ $@.dbg
strip --strip-debug $@
objcopy --add-gnu-debuglink=$@.dbg $@
@echo "-- Done."
endef

all: door-locker

# Dependencies
HEADERS = src/validation/validation_functions.h \
		  src/action/action_functions.h
SOURCES = src/main.c \
		  src/validation/validation_functions.c \
		  src/action/action_functions.c
OBJECTS = $(patsubst %.c,%.o,$(SOURCES))

door-locker door-locker.dbg &: $(OBJECTS) | $(HEADERS)
	$(CC) -o $@ $^ $(LDFLAGS)
	$(gendbg)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	
.PHONY: clean clear
clean:
	@$(RM) -rv $(OBJECTS)
clear: clean
	@$(RM) -rv door-locker door-locker.dbg

