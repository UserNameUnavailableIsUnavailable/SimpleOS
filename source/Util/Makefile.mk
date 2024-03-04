MODULE := Util
SUBMODULES := stdlib
VPATH := $(_SOURCE) $(_BUILD)
.PHONY: $(SUBMODULES)
all: $(SUBMODULES) 
$(SUBMODULES):
	New-Item -Type Directory -Force -Path "$(BUILD)/$(MODULE)"
	$(MAKE) --file=Makefile.mk --directory="$(SOURCE)/$(MODULE)/$@" SHELL="$(SHELL)" MODULE="$(MODULE)"
	Move-Item -Destination $(BUILD) -Path $(BUILD)/$(MODULE)/*.obj -Force