MODULE := Boot
SUBMODULES := MBR Loader
VPATH := $(_SOURCE) $(_BUILD)
TARGETS := MBR.bin Loader.bin
.PHONY: $(MODULE) $(SUBMODULES)
NASM_FLAGS := -I $(SOURCE)

$(TARGETS):
	New-Item -Type Directory -Force -Path $(BUILD)/$(MODULE)
	nasm $(NASM_FLAGS) $(SOURCE)/$(MODULE)/MBR.asm -o $(BUILD)/$(MODULE)/MBR.bin -l $(BUILD)/$(MODULE)/MBR.lst
	nasm $(NASM_FLAGS) $(SOURCE)/$(MODULE)/loader.asm -o $(BUILD)/$(MODULE)/loader.bin -l $(BUILD)/$(MODULE)/loader.lst
	Move-Item -Destination $(BUILD) -Path $(BUILD)/$(MODULE)/*.bin