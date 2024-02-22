SUBMODULE := stdio
ASM_UNITS := VTextLocateCursor VTextPositionCursor VTextPutChar VTextClearHost
C_UNITS := stdio
OBJECTS := $(addsuffix .asm~, $(ASM_UNITS)) $(addsuffix .c~, $(C_UNITS))

CLANG_FLAGS := --verbose -c -m32 -nostdlib --target=x86_64-pc-linux-gnu -I "$(SOURCE)/include"
NASM_FLAGS := -f elf32 -I "$(SOURCE)/include"
LLD_FLAGS := --verbose -m elf_i386
VPATH := $(_BUILD)/$(MODULE)
all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) --relocatable -o "$(BUILD)/$(MODULE)/$(SUBMODULE).obj" $(addsuffix ", $(addprefix "$(BUILD)/$(MODULE)/, $(OBJECTS)))

%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o "$(BUILD)/$(MODULE)/$@" "$(SOURCE)/$(MODULE)/$(SUBMODULE)/$<"

%.c~: %.c
	$(CLANG) $(CLANG_FLAGS) -o "$(BUILD)/$(MODULE)/$@" "$(SOURCE)/$(MODULE)/$(SUBMODULE)/$<"