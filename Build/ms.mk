IPL_RESOURCES_620 ?= $(CIPL_ROOT)/Resources/620
IPL_RESOURCES_639 ?= $(CIPL_ROOT)/Resources/639
IPL_RESOURCES_401 ?= $(CIPL_ROOT)/Resources/401
IPL_RESOURCES_500 ?= $(CIPL_ROOT)/Resources/500
IPL_RESOURCES_550 ?= $(CIPL_ROOT)/Resources/550
IPL_RESOURCES_570 ?= $(CIPL_ROOT)/Resources/570
IPL_RESOURCES_502TT ?= $(CIPL_ROOT)/Resources/502TT
IPL_RESOURCES_555TT ?= $(CIPL_ROOT)/Resources/555TT
PSPDECRYPT_SOURCE ?= $(patsubst %/ipl_decrypt.cpp,%,$(firstword $(wildcard $(CIPL_ROOT)/../pspdecrypt/ipl_decrypt.cpp $(CIPL_ROOT)/../../pspdecrypt/ipl_decrypt.cpp)))

# Name of the Time Machine directory and package, differs from PSP_FW for Testing Tool
TM_FW ?= $(PSP_FW)

.PHONY: ipl_401 check_401_inputs ipl_620 ipl_639 ipl_500 ipl_550 ipl_570 ipl_502tt ipl_555tt
.NOTPARALLEL:

ipl_401: override PSP_FW = 401
ipl_401: PSP_MODELS = 01G 02G
ipl_401: IPL_RESOURCES = $(IPL_RESOURCES_401)
ipl_401: check_401_inputs

check_401_inputs:
	@test "$(PSP_CFW)" = M33 || { echo "4.01 IPL build requires PSP_CFW=M33" >&2; exit 1; }
	@test "$(PSP_FW)" = 401 && test "$(TM_FW)" = 401 && test "$(PSP_MODELS)" = "01G 02G" || \
		{ echo "4.01 IPL build requires firmware 401 and models 01G 02G" >&2; exit 1; }
	@test -n "$(PSPDECRYPT_SOURCE)" && test -f "$(PSPDECRYPT_SOURCE)/ipl_decrypt.cpp" || { echo "Set PSPDECRYPT_SOURCE to the local pspdecrypt source directory" >&2; exit 1; }
	@test -f "$(IPL_RESOURCES)/nandipl_01G.bin" && test -f "$(IPL_RESOURCES)/nandipl_02G.bin" || { echo "Missing 4.01 01G/02G stock IPL resources" >&2; exit 1; }
	@archive="$(if $(BOOTLOADEX_LIB),$(BOOTLOADEX_LIB),$(shell psp-config --pspsdk-path)/lib/libbootloadex.a)"; \
		test -f "$$archive" && psp-nm -g "$$archive" | grep -q ' [DR] seed_key_401$$' || \
		{ echo "BootLoadEx archive does not provide seed_key_401: $$archive" >&2; exit 1; }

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

ipl_401 ipl_620 ipl_639 ipl_500 ipl_550 ipl_570 ipl_502tt ipl_555tt:
	$(MAKE) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms clean
	$(MAKE) TM_PATH=/TM/$(TM_FW)$(PSP_CFW) PSP_FW=$(PSP_FW) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage2 clean
	$(MAKE) TM_PATH=/TM/$(TM_FW)$(PSP_CFW) PSP_FW=$(PSP_FW) -C $(CIPL_ROOT)/MSIPL/newipl/stage2
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1 clean
	$(CIPL_ROOT)/minilzo/testmini $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo
	bin2c $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl_compressed.h msipl_compressed
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1
	$(PYTHON) $(BUILDTOOLS)/ipltools/make_ipl.py $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage1/ipl.bin reset_block 0x4000000
	@set -e; for model in $(PSP_MODELS); do \
		$(MAKE) PSP_MODEL=$$model PSP_FW=$(PSP_FW) TM_FW=$(TM_FW) PSP_CFW=$(PSP_CFW) IPL_INPUT="$(IPL_RESOURCES)/nandipl_$$model.bin" $(if $(filter 401,$(PSP_FW)),PSPDECRYPT_SOURCE="$(PSPDECRYPT_SOURCE)") -C $(CIPL_ROOT)/MSIPL/newipl/stage3; \
		lower_model=$$(echo $$model | tr A-Z a-z); \
		mv $(CIPL_ROOT)/MSIPL/newipl/stage3/ipl_$$model.bin $(CIPL_ROOT)/MSIPL/newipl/msipl_$$lower_model.bin; \
	done
	cd $(CIPL_ROOT) && $(PYTHON) $(BUILDTOOLS)/pack/pack.py -p dist/CustomIPL/CIPL$(TM_FW).$(PSP_CFW) Build/pkg_$(TM_FW)_ms.txt -s
