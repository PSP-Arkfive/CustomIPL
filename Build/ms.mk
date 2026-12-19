IPL_RESOURCES_620 ?= $(CIPL_ROOT)/Resources/620
IPL_RESOURCES_639 ?= $(CIPL_ROOT)/Resources/639
IPL_RESOURCES_401 ?= $(CIPL_ROOT)/Resources/401
IPL_RESOURCES_420 ?= $(CIPL_ROOT)/Resources/420
IPL_RESOURCES_421 ?= $(CIPL_ROOT)/Resources/421
IPL_RESOURCES_500 ?= $(CIPL_ROOT)/Resources/500
IPL_RESOURCES_550 ?= $(CIPL_ROOT)/Resources/550
IPL_RESOURCES_570 ?= $(CIPL_ROOT)/Resources/570
IPL_RESOURCES_502TT ?= $(CIPL_ROOT)/Resources/502TT
IPL_RESOURCES_555TT ?= $(CIPL_ROOT)/Resources/555TT
# Name of the Time Machine directory and package, differs from PSP_FW for Testing Tool
TM_FW ?= $(PSP_FW)

.PHONY: ipl_401 check_401_inputs ipl_420 check_420_inputs ipl_421 check_421_inputs ipl_620 ipl_639 ipl_500 ipl_550 ipl_570 ipl_502tt ipl_555tt
.NOTPARALLEL:

ipl_401: override PSP_FW = 401
ipl_401: PSP_MODELS = 01G 02G
ipl_401: IPL_RESOURCES = $(IPL_RESOURCES_401)
ipl_401: check_401_inputs

check_401_inputs:
	@test "$(PSP_CFW)" = M33 || { echo "4.01 IPL build requires PSP_CFW=M33" >&2; exit 1; }
	@test "$(PSP_FW)" = 401 && test "$(TM_FW)" = 401 && test "$(PSP_MODELS)" = "01G 02G" || \
		{ echo "4.01 IPL build requires firmware 401 and models 01G 02G" >&2; exit 1; }
	@test -f "$(IPL_RESOURCES)/nandipl_01G.bin" && test -f "$(IPL_RESOURCES)/nandipl_02G.bin" || { echo "Missing 4.01 01G/02G stock IPL resources" >&2; exit 1; }
	@archive="$(if $(BOOTLOADEX_LIB),$(BOOTLOADEX_LIB),$(shell psp-config --pspsdk-path)/lib/libbootloadex.a)"; \
		test -f "$$archive" && psp-nm -g "$$archive" | grep -q ' [DR] seed_key_401$$' || \
		{ echo "BootLoadEx archive does not provide seed_key_401: $$archive" >&2; exit 1; }

ipl_420: override PSP_FW = 420
ipl_420: PSP_MODELS = 03G
ipl_420: IPL_RESOURCES = $(IPL_RESOURCES_420)
ipl_420: check_420_inputs

check_420_inputs:
	@test "$(PSP_CFW)" = M33 && test "$(PSP_FW)" = 420 && test "$(TM_FW)" = 420 && test "$(PSP_MODELS)" = 03G || \
		{ echo "4.20 IPL build requires PSP_CFW=M33, firmware 420 and model 03G" >&2; exit 1; }
	@test -f "$(IPL_RESOURCES)/nandipl_03G.bin" || { echo "Missing 4.20 03G stock IPL resource" >&2; exit 1; }
	@archive="$(if $(BOOTLOADEX_LIB),$(BOOTLOADEX_LIB),$(shell psp-config --pspsdk-path)/lib/libbootloadex.a)"; \
		test -f "$$archive" && psp-nm -g "$$archive" | grep -q ' [DR] seed_key_420$$' || \
		{ echo "BootLoadEx archive does not provide seed_key_420: $$archive" >&2; exit 1; }
	@header="$(if $(BOOTLOADEX_INCLUDE),$(BOOTLOADEX_INCLUDE),$(shell psp-config --pspsdk-path)/include)/bootloadex.h"; \
		test -f "$$header" && grep -q 'seed_key_420' "$$header" || \
		{ echo "BootLoadEx header does not declare seed_key_420: $$header" >&2; exit 1; }
	@mkdir -p "$(CIPL_ROOT)/dist/CustomIPL"

ipl_421: override PSP_FW = 421
ipl_421: PSP_MODELS = 03G
ipl_421: IPL_RESOURCES = $(IPL_RESOURCES_421)
ipl_421: check_421_inputs

check_421_inputs:
	@test "$(PSP_CFW)" = M33 && test "$(PSP_FW)" = 421 && test "$(TM_FW)" = 421 && test "$(PSP_MODELS)" = 03G || \
		{ echo "4.21 IPL build requires PSP_CFW=M33, firmware 421 and model 03G" >&2; exit 1; }
	@test -f "$(IPL_RESOURCES)/nandipl_03G.bin" || { echo "Missing 4.21 03G stock IPL resource" >&2; exit 1; }
	@archive="$(if $(BOOTLOADEX_LIB),$(BOOTLOADEX_LIB),$(shell psp-config --pspsdk-path)/lib/libbootloadex.a)"; \
		test -f "$$archive" && psp-nm -g "$$archive" | grep -q ' [DR] seed_key_420$$' || \
		{ echo "BootLoadEx archive does not provide seed_key_420: $$archive" >&2; exit 1; }
	@header="$(if $(BOOTLOADEX_INCLUDE),$(BOOTLOADEX_INCLUDE),$(shell psp-config --pspsdk-path)/include)/bootloadex.h"; \
		test -f "$$header" && grep -q 'seed_key_420' "$$header" || \
		{ echo "BootLoadEx header does not declare seed_key_420: $$header" >&2; exit 1; }
	@mkdir -p "$(CIPL_ROOT)/dist/CustomIPL"

ipl_620: override PSP_FW = 620
ipl_620: PSP_MODELS = 01G 02G 03G 04G 05G
ipl_620: IPL_RESOURCES = $(IPL_RESOURCES_620)

ipl_639: override PSP_FW = 639
ipl_639: PSP_MODELS = 01G 02G 03G 04G 05G 07G 09G
ipl_639: IPL_RESOURCES = $(IPL_RESOURCES_639)

ipl_500: override PSP_FW = 500
ipl_500: PSP_MODELS = 01G 02G 03G
ipl_500: IPL_RESOURCES = $(IPL_RESOURCES_500)

ipl_550: override PSP_FW = 550
ipl_550: PSP_MODELS = 01G 02G 03G
ipl_550: IPL_RESOURCES = $(IPL_RESOURCES_550)

ipl_570: override PSP_FW = 570
ipl_570: PSP_MODELS = 04G 05G
ipl_570: IPL_RESOURCES = $(IPL_RESOURCES_570)

# The 5.02 Testing Tool IPL has the same stage 1/2 code as retail 5.00 (01G only)
ipl_502tt: override PSP_FW = 500
ipl_502tt: TM_FW = 502TT
ipl_502tt: PSP_MODELS = 01G
ipl_502tt: IPL_RESOURCES = $(IPL_RESOURCES_502TT)

# The 5.55 Testing Tool IPL shares the 5.50 stage-one layout (01G only).
ipl_555tt: override PSP_FW = 550
ipl_555tt: TM_FW = 555TT
ipl_555tt: PSP_MODELS = 01G
ipl_555tt: IPL_RESOURCES = $(IPL_RESOURCES_555TT)

ipl_401 ipl_420 ipl_421 ipl_620 ipl_639 ipl_500 ipl_550 ipl_570 ipl_502tt ipl_555tt:
	$(MAKE) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms clean
	$(MAKE) TM_PATH=/TM/$(TM_FW)$(PSP_CFW) PSP_FW=$(PSP_FW) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms
	@if test "$(PSP_FW)" = 420 || test "$(PSP_FW)" = 421; then \
		test -s $(CIPL_ROOT)/Payloadex/M33/Ms/reboot.bin && \
		test "$$(wc -c < $(CIPL_ROOT)/Payloadex/M33/Ms/reboot.bin)" -le 131072 || \
		{ echo "4.xx M33 payload exceeds decompression buffer" >&2; exit 1; }; \
	fi
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage2 clean
	$(MAKE) TM_PATH=/TM/$(TM_FW)$(PSP_CFW) PSP_FW=$(PSP_FW) -C $(CIPL_ROOT)/MSIPL/newipl/stage2
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1 clean
	$(CIPL_ROOT)/minilzo/testmini $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo
	bin2c $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl_compressed.h msipl_compressed
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1
	$(PYTHON) $(BUILDTOOLS)/ipltools/make_ipl.py $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage1/ipl.bin reset_block 0x4000000
	@set -e; for model in $(PSP_MODELS); do \
		$(MAKE) PSP_MODEL=$$model PSP_FW=$(PSP_FW) TM_FW=$(TM_FW) PSP_CFW=$(PSP_CFW) IPL_INPUT="$(IPL_RESOURCES)/nandipl_$$model.bin" -C $(CIPL_ROOT)/MSIPL/newipl/stage3; \
		lower_model=$$(echo $$model | tr A-Z a-z); \
		mv $(CIPL_ROOT)/MSIPL/newipl/stage3/ipl_$$model.bin $(CIPL_ROOT)/MSIPL/newipl/msipl_$$lower_model.bin; \
	done
	cd $(CIPL_ROOT) && $(PYTHON) $(BUILDTOOLS)/pack/pack.py -p dist/CustomIPL/CIPL$(TM_FW).$(PSP_CFW) Build/pkg_$(TM_FW)_ms.txt -s
