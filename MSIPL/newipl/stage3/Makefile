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

ifneq (,$(filter 401 420 421 500 550,$(PSP_FW)))
IPL_SEEK = 65536
else
IPL_SEEK = 49152
endif

NEWIPL = ../../../NewIPL
CIPL_ROOT ?= $(abspath ../../..)
RESOURCES ?= ../../../Resources/$(PSP_FW)
IPL_INPUT ?= $(RESOURCES)/nandipl_$(PSP_MODEL).bin
TM_FW ?= $(PSP_FW)
FW_4XX = 4.$(patsubst 4%,%,$(PSP_FW))

ifneq (,$(filter 401 420 421,$(PSP_FW)))
all: check_4xx_inputs

.PHONY: check_4xx_inputs
check_4xx_inputs:
ifneq (,$(filter 420 421,$(PSP_FW)))
	@test "$(PSP_CFW)" = M33 && test "$(PSP_MODEL)" = 03G && test "$(TM_FW)" = "$(PSP_FW)" || \
		{ echo "$(FW_4XX) stage-three build requires PSP_CFW=M33, PSP_MODEL=03G and TM_FW=$(PSP_FW)" >&2; exit 1; }
else
	@test "$(PSP_CFW)" = M33 && { test "$(PSP_MODEL)" = 01G || test "$(PSP_MODEL)" = 02G; } || \
		{ echo "$(FW_4XX) stage-three build requires PSP_CFW=M33 and PSP_MODEL=01G or 02G" >&2; exit 1; }
endif
	@test -f "$(IPL_INPUT)" || { echo "Missing $(FW_4XX) IPL input: $(IPL_INPUT)" >&2; exit 1; }

.PHONY: check_4xx_image
check_4xx_image:
	@case "$(PSP_FW):$(PSP_MODEL)" in \
		401:01G) expected_size=135120; checks="92:0f04063c 96:801fc624 3768:32c3030d" ;; \
		401:02G) expected_size=135376; checks="92:0f04063c 96:801fc624 3768:32c3030d" ;; \
		420:03G) expected_size=132848; checks="280:d0bf083c 556:0004193c 3768:32c3030d" ;; \
		421:03G) expected_size=132848; checks="280:d0bf083c 556:0004193c 3768:32c3030d" ;; \
		*) echo "Unsupported $(FW_4XX) $(PSP_MODEL) stage-one image" >&2; exit 1 ;; \
	esac; \
	test "$$(wc -c < ipl_$(PSP_MODEL).dec)" -eq "$$expected_size" || \
		{ echo "Unexpected $(FW_4XX) $(PSP_MODEL) stage-one size" >&2; exit 1; }; \
	for check in $$checks; do \
		offset=$${check%:*}; expected=$${check#*:}; \
		actual=$$(od -An -tx1 -j "$$offset" -N 4 ipl_$(PSP_MODEL).dec | tr -d '[:space:]'); \
		test "$$actual" = "$$expected" || \
		{ echo "Unexpected $(FW_4XX) $(PSP_MODEL) stage-one instructions" >&2; exit 1; }; \
	done
endif

all:
ifneq (,$(filter 401 420 421,$(PSP_FW)))
	$(MAKE) clean -C $(NEWIPL)/ipl_stage2_payload
	$(MAKE) clean -C $(NEWIPL)/ipl_stage1_payload
endif
	$(MAKE) PSP_CFW=$(PSP_CFW) -C $(NEWIPL)/ipl_stage2_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DMSIPL=1"
ifneq (,$(filter 420 421,$(PSP_FW)))
	@test -s $(NEWIPL)/ipl_stage2_payload/ipl_stage2_payload.bin && \
		test "$$(wc -c < $(NEWIPL)/ipl_stage2_payload/ipl_stage2_payload.bin)" -le 16384 || \
		{ echo "$(FW_4XX) stage-two payload exceeds scratchpad" >&2; exit 1; }
endif
ifneq (,$(filter 401 420 421,$(PSP_FW)))
	$(PYTHON) $(CFWSDK)/build-tools/ipltools/unpack_ipl.py "$(IPL_INPUT)" ipl_$(PSP_MODEL).dec $(XOR_VAL)
	$(MAKE) PSP_FW=$(PSP_FW) PSP_MODEL=$(PSP_MODEL) check_4xx_image
	$(MAKE) PSP_FW=$(PSP_FW) -C $(NEWIPL)/ipl_stage1_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DPSP_FW=$(PSP_FW) -DMSIPL=1"
else
	$(MAKE) -C $(NEWIPL)/ipl_stage1_payload BFLAGS="-DIPL_$(PSP_MODEL) -DPSP_MODEL=$(PSP_MODEL) -DPSP_FW=$(PSP_FW) -DMSIPL=1 $(if $(filter 555TT,$(TM_FW)),-DPSP_555TT=1)"
endif
ifneq (,$(filter 401 420 421,$(PSP_FW)))
	@test "$$(wc -c < $(NEWIPL)/ipl_stage1_payload/ipl_stage1_payload.bin)" -le $(IPL_SEEK) || { echo "$(FW_4XX) stage-one payload overlaps the stock IPL" >&2; exit 1; }
endif
	dd if=$(NEWIPL)/ipl_stage1_payload/ipl_stage1_payload.bin of=ipl_$(PSP_MODEL).bin
ifeq (,$(filter 401 420 421,$(PSP_FW)))
	$(PYTHON) $(CFWSDK)/build-tools/ipltools/unpack_ipl.py "$(IPL_INPUT)" ipl_$(PSP_MODEL).dec $(XOR_VAL)
endif
	dd if=ipl_$(PSP_MODEL).dec of=ipl_$(PSP_MODEL).bin bs=1 seek=$(IPL_SEEK)
ifneq (,$(filter 420 421,$(PSP_FW)))
	@test "$$(wc -c < ipl_$(PSP_MODEL).bin)" -eq 198384 || \
		{ echo "Unexpected $(FW_4XX) 03G packaged image size" >&2; exit 1; }
endif
	$(MAKE) clean -C $(NEWIPL)/ipl_stage2_payload
	$(MAKE) clean -C $(NEWIPL)/ipl_stage1_payload
	rm ipl_$(PSP_MODEL).dec
	bin2c ipl_$(PSP_MODEL).bin msipl_$(PSP_MODEL).h msipl_$(PSP_MODEL)

clean:
	rm -f *.h *.bin *.dec | true
	rm ipl_stage2_payload/ipl_stage2_payload.h | true
