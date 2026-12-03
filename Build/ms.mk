IPL_RESOURCES_620 ?= $(CIPL_ROOT)/Resources/620
IPL_RESOURCES_639 ?= $(CIPL_ROOT)/Resources/639

.PHONY: ipl_620 ipl_639
.NOTPARALLEL:

ipl_620: PSP_FW = 620
ipl_620: PSP_MODELS = 01G 02G 03G 04G 05G
ipl_620: IPL_RESOURCES = $(IPL_RESOURCES_620)

ipl_639: PSP_FW = 639
ipl_639: PSP_MODELS = 01G 02G 03G 04G 05G 07G 09G
ipl_639: IPL_RESOURCES = $(IPL_RESOURCES_639)

ipl_620 ipl_639:
	$(MAKE) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms clean
	$(MAKE) TM_PATH=/TM/$(PSP_FW)$(PSP_CFW) -C $(CIPL_ROOT)/Payloadex/$(PSP_CFW)/Ms
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage2 clean
	$(MAKE) TM_PATH=/TM/$(PSP_FW)$(PSP_CFW) -C $(CIPL_ROOT)/MSIPL/newipl/stage2
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1 clean
	$(CIPL_ROOT)/minilzo/testmini $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo
	bin2c $(CIPL_ROOT)/MSIPL/newipl/stage2/msipl.lzo $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl_compressed.h msipl_compressed
	$(MAKE) -C $(CIPL_ROOT)/MSIPL/newipl/stage1
	$(PYTHON) $(BUILDTOOLS)/ipltools/make_ipl.py $(CIPL_ROOT)/MSIPL/newipl/stage1/msipl.bin $(CIPL_ROOT)/MSIPL/newipl/stage1/ipl.bin reset_block 0x4000000
	@set -e; for model in $(PSP_MODELS); do \
		$(MAKE) PSP_MODEL=$$model PSP_FW=$(PSP_FW) PSP_CFW=$(PSP_CFW) IPL_INPUT="$(IPL_RESOURCES)/nandipl_$$model.bin" -C $(CIPL_ROOT)/MSIPL/newipl/stage3; \
		lower_model=$$(echo $$model | tr A-Z a-z); \
		mv $(CIPL_ROOT)/MSIPL/newipl/stage3/ipl_$$model.bin $(CIPL_ROOT)/MSIPL/newipl/msipl_$$lower_model.bin; \
	done
	cd $(CIPL_ROOT) && $(PYTHON) $(BUILDTOOLS)/pack/pack.py -p dist/CustomIPL/CIPL$(PSP_FW).$(PSP_CFW) Build/pkg_$(PSP_FW)_ms.txt -s
