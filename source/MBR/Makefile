SHELL?=pwsh.exe
.SHELLFLAGS?=-NoProfile -Command
MODULE:=MBR
VPATH:=$(SOURCE_PATH)/MBR
MBR.bin: MBR.asm
	@echo $(SHELL)
	New-Item -Type Directory -Force -Path "$(BUILD_PATH)/$(MODULE)"
	nasm -i "$(SOURCE_PATH)" "$(SOURCE_PATH)/$(MODULE)/MBR.asm" -o "$(BUILD_PATH)/$(MODULE)/MBR.bin"
clean:
	Remove-Item -Force -Recurse "$(BUILD_PATH)/MBR"