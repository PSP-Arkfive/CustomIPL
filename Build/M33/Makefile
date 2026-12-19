PYTHON = $(shell which python3)
PSPDEV = $(shell psp-config --pspdev-path)
CFWSDK = $(PSPDEV)/share/psp-cfw-sdk
BUILDTOOLS = $(CFWSDK)/build-tools

PSP_CFW = M33

.PHONY: all

all: ipl_401 ipl_420 ipl_421 ipl_500 ipl_550 ipl_570 ipl_502tt ipl_555tt

include $(CIPL_ROOT)/Build/ms.mk
