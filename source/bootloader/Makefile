.SHELLFLAGS?=-NoProfile -Command
MODULE := bootloader
VPATH := $(SOURCE_PATH)/$(MODULE)

.PHONY: clean

bootloader.bin: $(BUILD_PATH)/$(MODULE) bootloader.asm
	nasm -i "$(SOURCE_PATH)/include/" -i "$(SOURCE_PATH)/$(MODULE)/" "$(SOURCE_PATH)/$(MODULE)/bootloader.asm" -o "$(BUILD_PATH)/$(MODULE)/bootloader.bin" -l "$(BUILD_PATH)/$(MODULE)/bootloader.lst" -Le

$(BUILD_PATH)/$(MODULE):
	New-Item -Type Directory -Force -Path $(BUILD_PATH)/$(MODULE)

clean: $(BUILD_PATH)/$(MODULE)
	Remove-Item $(BUILD_PATH)/$(MODULE)