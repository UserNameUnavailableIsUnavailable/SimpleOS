SUBMODULE := screen
ASM_UNITS :=
C_UNITS := screen
OBJECTS := $(addsuffix .asm~, $(ASM_UNITS)) $(addsuffix .c~, $(C_UNITS))

CLANG_FLAGS := --verbose -c -m32 -nostdlib --target=x86_64-pc-linux-gnu -I $(SOURCE)/include
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
LLD_FLAGS := --verbose -m elf_i386 --relocatable
VPATH := $(_BUILD)/$(MODULE)
all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS))

%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<

%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<