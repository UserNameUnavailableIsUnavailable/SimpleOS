MODULE := Boot
SUBMODULES := MBR Loader
VPATH := $(SOURCE_PATH) $(BUILD_PATH)
MODULE_SOURCE_PATH := $(SOURCE_PATH)/$(MODULE)
MODULE_BUILD_PATH := $(BUILD_PATH)/$(MODULE)
TARGETS := MBR.bin Loader.bin
.PHONY: $(MODULE) $(SUBMODULES) CheckBuildPath

$(TARGETS): CheckBuildPath MBR.asm loader.asm boot_property.S DiskProperty.S RealModeUtilities ProtectedModeUtilities Memory | $(MODULE_BUILD_PATH)
	nasm -i "$(SOURCE_PATH)" "$(MODULE_SOURCE_PATH)/MBR.asm" -o "$(MODULE_BUILD_PATH)/MBR.bin" -l "$(MODULE_BUILD_PATH)/MBR.lst"
	nasm -i "$(SOURCE_PATH)" "$(MODULE_SOURCE_PATH)/loader.asm" -o "$(MODULE_BUILD_PATH)/loader.bin" -l "$(MODULE_BUILD_PATH)/loader.lst"
CheckBuildPath:
	New-Item -Type Directory -Force -Path "$(MODULE_BUILD_PATH)"