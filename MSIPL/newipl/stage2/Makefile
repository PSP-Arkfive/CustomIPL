PSPDEV = $(shell psp-config --pspdev-path)
PSPSDK = $(shell psp-config --pspsdk-path)
CFWSDK = $(PSPDEV)/share/psp-cfw-sdk

TARGET = msipl
OBJS = crt0.o main.o

INCDIR = $(PSPSDK)/include $(PSPSDK)/include/iplsdk/
CFLAGS = -Os -G0 -Wall -fno-pic -std=c99 $(BFLAGS) -fdata-sections -ffunction-sections -Wl,--gc-sections
ifneq ($(TM_PATH),)
CFLAGS += -DTM_PATH=\"$(TM_PATH)\"
endif
ifneq (,$(filter 401 420 421,$(PSP_FW)))
CFLAGS += -DPSP_FW=$(PSP_FW)
endif
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti 
ASFLAGS = $(CFLAGS)

LIBS = -liplsdk
LIBDIR = $(PSPSDK)/lib
LDFLAGS = -nostartfiles  -T linkfile.l -fdata-sections -ffunction-sections -Wl,--gc-sections


PSPSDK=$(shell psp-config --pspsdk-path)
include $(CFWSDK)/build-tools/build_ipl.mak

clean:
	rm -f *.h *.bin *.dec *.o *.lzo | true