MODULE := Kernel
SUBMODULES := SimpleMain
.PHONY: $(SUBMODULES)
all: $(SUBMODULES)
$(SUBMODULES):
	New-Item -Type Directory -Force -Path $(BUILD)/$(MODULE)
	$(MAKE) --directory=$(SOURCE)/$(MODULE)/$@ SHELL="$(SHELL)" MODULE=$(MODULE)