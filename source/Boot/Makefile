SHELL := pwsh.exe
.SHELLFLAGS ?= -NoProfile -Command
MODULE := Boot
SUBMODULES := MBR Loader
VPATH := $(SOURCE_PATH)
MODULE_SOURCE_PATH := $(SOURCE_PATH)/$(MODULE)
MODULE_BUILD_PATH := $(BUILD_PATH)/$(MODULE)
.PHONY: clean all

all: MBR.asm loader.asm boot_property.S RealModeUtilities ProtectedModeUtilities Memory
	New-Item -Type Directory -Force -Path "$(MODULE_BUILD_PATH)"
	nasm -i "$(SOURCE_PATH)" "$(MODULE_SOURCE_PATH)/MBR.asm" -o "$(MODULE_BUILD_PATH)/MBR.bin" -l "$(MODULE_BUILD_PATH)/MBR.lst"
	nasm -i "$(SOURCE_PATH)" "$(MODULE_SOURCE_PATH)/loader.asm" -o "$(MODULE_BUILD_PATH)/loader.bin" -l "$(MODULE_BUILD_PATH)/loader.lst"