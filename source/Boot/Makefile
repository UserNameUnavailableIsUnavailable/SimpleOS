MODULE := Boot
SUBMODULES := MBR Loader
VPATH := $(_SOURCE) $(_BUILD)
MODULE_SOURCE := $(SOURCE)/$(MODULE)
MODULE_BUILD := $(BUILD)/$(MODULE)
TARGETS := MBR.bin Loader.bin
.PHONY: $(MODULE) $(SUBMODULES) CheckBuildPath

$(TARGETS): CheckBuildPath MBR.asm loader.asm boot_property.S DiskProperty.S RealModeUtilities ProtectedModeUtilities Memory | $(MODULE_BUILD)
	nasm -i "$(SOURCE)" "$(MODULE_SOURCE)/MBR.asm" -o "$(MODULE_BUILD)/MBR.bin" -l "$(MODULE_BUILD)/MBR.lst"
	nasm -i "$(SOURCE)" "$(MODULE_SOURCE)/loader.asm" -o "$(MODULE_BUILD)/loader.bin" -l "$(MODULE_BUILD)/loader.lst"
CheckBuildPath:
	New-Item -Type Directory -Force -Path "$(MODULE_BUILD)"