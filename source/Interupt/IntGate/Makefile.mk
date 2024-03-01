SUBMODULE := IntGate
# EXTERNALS := IO/screen.obj
C_UNITS := IntGate InstallIDT
ASM_UNITS := IntGate
OBJECTS := $(addsuffix .c~, $(C_UNITS)) $(addsuffix .asm~, $(ASM_UNITS))
CLANG_FLAGS := --verbose $(CLANG_DEBUG_FLAG) -c -m32 -nostdlib --target=x86_64-pc-linux-gnu -I $(SOURCE)/include
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
LLD_FLAGS := --verbose --relocatable -m elf_i386
VPATH := $(_BUILD)
# $(addprefix $(BUILD)/, $(EXTERNALS))
all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS)) 
%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<
%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$< -Le -l $(BUILD)/$(MODULE)/$(subst .asm,.lst,$<)