PSPDEV = $(shell psp-config --pspdev-path)
PSPSDK = $(shell psp-config --pspsdk-path)
CFWSDK = $(PSPDEV)/share/psp-cfw-sdk
PYTHON = $(shell which python3)

ifeq ($(PSP_MODEL), 01G)
XOR_VAL = 
else
ifeq ($(PSP_MODEL), 02G)
XOR_VAL = 
else
ifeq ($(PSP_MODEL), 05G)
XOR_VAL = --xor 2
else
XOR_VAL = --xor 1
endif
endif
endif

# 4.01, 5.00 and 5.50 load the stock IPL at 0x040f0000, the rest at 0x040ec000
ifneq (,$(filter 401 500 550,$(PSP_FW)))
IPL_SEEK = 65536
else
IPL_SEEK = 49152
endif

NEWIPL = ../../../NewIPL
CIPL_ROOT ?= $(abspath ../../..)
RESOURCES ?= ../../../Resources/$(PSP_FW)
IPL_INPUT ?= $(RESOURCES)/nandipl_$(PSP_MODEL).bin
TM_FW ?= $(PSP_FW)

ifeq ($(PSP_FW),401)
all: check_401_inputs

.PHONY: check_401_inputs
check_401_inputs:
	@test "$(PSP_CFW)" = M33 && { test "$(PSP_MODEL)" = 01G || test "$(PSP_MODEL)" = 02G; } || \
		{ echo "4.01 stage-three build requires PSP_CFW=M33 and PSP_MODEL=01G or 02G" >&2; exit 1; }
	@test -f "$(IPL_INPUT)" || { echo "Missing 4.01 IPL input: $(IPL_INPUT)" >&2; exit 1; }
endif

all:
ifeq ($(PSP_FW),401)
	$(MAKE) clean -C $(NEWIPL)/ipl_stage2_payload
	$(MAKE) clean -C $(NEWIPL)/ipl_stage1_payload
endif
	$(MAKE) PSP_CFW=$(PSP_CFW) -C $(NEWIPL)/ipl_stage2_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DMSIPL=1"
ifeq ($(PSP_FW),401)
	$(PYTHON) $(CFWSDK)/build-tools/ipltools/unpack_ipl.py "$(IPL_INPUT)" ipl_$(PSP_MODEL).dec $(XOR_VAL)
	@expected_size=$(if $(filter 01G,$(PSP_MODEL)),135120,135376); \
		test "$$(wc -c < ipl_$(PSP_MODEL).dec)" -eq "$$expected_size" || \
		{ echo "Unexpected 4.01 $(PSP_MODEL) stage-one size" >&2; exit 1; }; \
		for check in 92:0f04063c 96:801fc624 3768:32c3030d; do \
			offset=$${check%:*}; expected=$${check#*:}; \
			actual=$$(od -An -tx1 -j "$$offset" -N 4 ipl_$(PSP_MODEL).dec | tr -d '[:space:]'); \
			test "$$actual" = "$$expected" || \
			{ echo "Unexpected 4.01 $(PSP_MODEL) stage-one instructions" >&2; exit 1; }; \
		done
	$(MAKE) PSP_FW=401 -C $(NEWIPL)/ipl_stage1_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DPSP_FW=401 -DMSIPL=1"
else
	$(MAKE) -C $(NEWIPL)/ipl_stage1_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DPSP_FW=$(PSP_FW) -DMSIPL=1 $(if $(filter 555TT,$(TM_FW)),-DPSP_555TT=1)"
endif
ifeq ($(PSP_FW),401)
	@test "$$(wc -c < $(NEWIPL)/ipl_stage1_payload/ipl_stage1_payload.bin)" -le $(IPL_SEEK) || { echo "4.01 stage-one payload overlaps the stock IPL" >&2; exit 1; }
endif
	dd if=$(NEWIPL)/ipl_stage1_payload/ipl_stage1_payload.bin of=ipl_$(PSP_MODEL).bin
ifneq ($(PSP_FW),401)
	$(PYTHON) $(CFWSDK)/build-tools/ipltools/unpack_ipl.py "$(IPL_INPUT)" ipl_$(PSP_MODEL).dec $(XOR_VAL)
endif
	dd if=ipl_$(PSP_MODEL).dec of=ipl_$(PSP_MODEL).bin bs=1 seek=$(IPL_SEEK)
	$(MAKE) clean -C $(NEWIPL)/ipl_stage2_payload
	$(MAKE) clean -C $(NEWIPL)/ipl_stage1_payload
	rm ipl_$(PSP_MODEL).dec
	bin2c ipl_$(PSP_MODEL).bin msipl_$(PSP_MODEL).h msipl_$(PSP_MODEL)

clean:
	rm -f *.h *.bin *.dec | true
	rm ipl_stage2_payload/ipl_stage2_payload.h | true
