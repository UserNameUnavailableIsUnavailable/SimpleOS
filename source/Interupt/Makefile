MODULE := Interupt
SUBMODULES := IntGate
VPATH := $(_SOURCE) $(_BUILD)
.PHONY: CheckBuildPath $(SUBMODULES)
all: $(SUBMODULES) 
$(SUBMODULES):
	New-Item -Type Directory -Force -Path "$(BUILD)/$(MODULE)"
	$(MAKE) --directory="$(SOURCE)/$(MODULE)/$@" SHELL="$(SHELL)" MODULE="$(MODULE)"