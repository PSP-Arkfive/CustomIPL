PSPDEV = $(shell psp-config --pspdev-path)
.DEFAULT_GOAL := all
PSPSDK = $(shell psp-config --pspsdk-path)
CFWSDK = $(PSPDEV)/share/psp-cfw-sdk

TARGET = ipl_stage1_payload
OBJS = crt0.o main.o

INCDIR = ../ipl_stage2_payload $(PSPSDK)/include $(PSPSDK)/include/iplsdk
CFLAGS = -Os -G0 -Wall -std=c99 -fno-pic $(BFLAGS) -fdata-sections -ffunction-sections -Wl,--gc-sections
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti 
ASFLAGS = $(CFLAGS)

LIBS = -liplsdk
LIBDIR = $(PSPSDK)/lib
LDFLAGS = -nostartfiles  -T linkfile.l -fdata-sections -ffunction-sections -Wl,--gc-sections

ifneq (,$(filter 401 420 421,$(PSP_FW)))
ifdef BOOTLOADEX_LIB
$(TARGET).elf: $(BOOTLOADEX_LIB)
else
LIBS += -lbootloadex
endif
endif

main.o: fw620.h fw639.h fw620_639.h fw660.h fw5xx.h fw401.h fw420.h

PSPSDK=$(shell psp-config --pspsdk-path)
include $(CFWSDK)/build-tools/build_ipl.mak
