MODULE := Register
ASM_UNITS := ReadEFLAGS
C_UNITS :=
OBJECTS := $(addsuffix .c~, $(C_UNITS)) $(addsuffix .asm~, $(ASM_UNITS))
CLANG_FLAGS := --verbose $(CLANG_DEBUG_FLAG) -c -m32 -nostdlib --target=i386-pc-linux-gnu-elf -I $(SOURCE)/include -fasm-blocks
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
LLD_FLAGS := --verbose --relocatable -m elf_i386
VPATH := $(_BUILD)
.PHONY := folder
all: folder $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(MODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS)) 
	Move-Item -Force -Destination $(BUILD) -Path $(BUILD)/$(MODULE)/*.obj
%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$<
%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$<
folder:
	New-Item -Type Directory -Force -Path $(BUILD)/$(MODULE)