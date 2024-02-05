.SHELLFLAGS?=-NoProfile -Command
MODULE:=MBR
VPATH:=$(SOURCE_PATH)/$(MODULE)

.PHONY: clean

MBR.bin: $(BUILD_PATH)/$(MODULE) MBR.asm
	nasm -i "$(SOURCE_PATH)/include" "$(SOURCE_PATH)/$(MODULE)/MBR.asm" -o "$(BUILD_PATH)/$(MODULE)/MBR.bin" -l "$(BUILD_PATH)/$(MODULE)/MBR.lst" -Le

$(BUILD_PATH)/$(MODULE):
	New-Item -Type Directory -Force -Path "$(BUILD_PATH)/$(MODULE)"

clean: $(BUILD_PATH)/MBR
	Remove-Item -Force -Recurse "$(BUILD_PATH)/MBR"