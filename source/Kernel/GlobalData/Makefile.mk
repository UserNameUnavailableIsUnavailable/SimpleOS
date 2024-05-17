C_UNITS := GlobalData
LINK_SCRIPT := DataFromLoader
OBJECTS := $(addsuffix .ld~, $(LINK_SCRIPT))
include $(SOURCE)/include/MakeSubmodule.in.mk

%.ld~: %.ld
	Copy-Item -Destination $(BUILD)/$(MODULE)/$@ -Path $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<