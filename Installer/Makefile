TARGET = cipl_flasher
OBJS = crt0.o main.o flasher.o

UNAME := $(shell uname)

CFLAGS = -O2 -Os -G0 -Wall -std=c99 -fshort-wchar
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LDFLAGS = -nostartfiles -nostdlib

BUILD_PRX = 1

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = cIPL Flasher
PSP_EBOOT_ICON = res/icon0.png
PSP_EBOOT_PIC1 = res/pic1.png

LIBDIR = 
LIBS = -lvlfgui -lvlfgu -lvlfutils -lvlflibc -lpspgum -lpspsdk -lpsppower -lpspkubridge -lpspsystemctrl_user -larkctrl -lpspiplupdate -lpspkbootiupdate -lkpspident -lpspuser -lpspmodinfo -lgcc

PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
