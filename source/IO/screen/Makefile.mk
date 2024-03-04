SUBMODULE := screen
ASM_UNITS :=
C_UNITS := screen
OBJECTS := $(addsuffix .asm~, $(ASM_UNITS)) $(addsuffix .c~, $(C_UNITS))

CLANG_FLAGS := --verbose -c -m32 -nostdlib --target=i386-pc-linux-gnu-elf -I $(SOURCE)/include -fasm-blocks
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
LLD_FLAGS := --verbose -m elf_i386 --relocatable
VPATH := $(_BUILD)/$(MODULE)
all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS))

%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<

%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<