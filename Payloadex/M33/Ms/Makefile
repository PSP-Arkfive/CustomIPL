include ../../ARK/Ms/Makefile

CFLAGS += -DTM_PATH=\"$(TM_PATH)\"
ifneq (,$(filter 401 420 421,$(PSP_FW)))
CFLAGS += -DPSP_FW=$(PSP_FW)
ifdef BOOTLOADEX_INCLUDE
INCDIR := $(BOOTLOADEX_INCLUDE) $(INCDIR)
endif
ifdef BOOTLOADEX_LIB
LIBS := $(filter-out -lbootloadex,$(LIBS))
main.elf: $(BOOTLOADEX_LIB)
endif
endif
