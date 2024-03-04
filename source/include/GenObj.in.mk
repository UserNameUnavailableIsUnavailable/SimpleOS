# 通用构建规则
# -fasm-blocks 允许使用 MSVC 内联汇编格式
CLANG_FLAGS := --verbose $(CLANG_DEBUG_FLAG) -c -m32 --no-standard-libraries --target=i386-pc-linux-gnu-elf -I $(SOURCE)/include -fasm-blocks
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
# --relocatable 使用部分链接方式
LLD_FLAGS := --verbose --relocatable -m elf_i386

OBJECTS := $(addsuffix .c~, $(C_UNITS)) $(addsuffix .asm~, $(ASM_UNITS))
VPATH := $(_BUILD)

all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS)) 
%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<
%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<