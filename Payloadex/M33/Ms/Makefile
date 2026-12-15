include ../../ARK/Ms/Makefile

CFLAGS += -DTM_PATH=\"$(TM_PATH)\"
ifeq ($(PSP_FW),401)
CFLAGS += -DPSP_FW=401
ifdef BOOTLOADEX_INCLUDE
INCDIR := $(BOOTLOADEX_INCLUDE) $(INCDIR)
endif
ifdef BOOTLOADEX_LIB
LIBS := $(filter-out -lbootloadex,$(LIBS))
main.elf: $(BOOTLOADEX_LIB)
endif
endif
