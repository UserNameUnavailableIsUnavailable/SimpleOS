# 通用构建规则
# -fasm-blocks 允许使用 MSVC 内联汇编格式
#  必须要指定体系结构为 i386，否则开启编译优化会产生扩展指令集的代码
CLANG_FLAGS := --verbose $(OPTIMIZATION) -c -march=i386 --no-standard-libraries --target=i386-pc-linux-gnu-elf -I $(SOURCE)/include -fasm-blocks -fms-extensions
CLANG_C_MACROS := $(addprefix -D, $(C_MACROS))
NASM_FLAGS := -f elf32 -I $(SOURCE)/include
# --relocatable 使用部分链接方式
LLD_FLAGS := --verbose --relocatable -m elf_i386

OBJECTS := $(addsuffix .c~, $(C_UNITS)) $(addsuffix .asm~, $(ASM_UNITS))
VPATH := $(_BUILD)

all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS)) 
%.c~: %.c
	$(CLANG) $(CLANG_C_MACROS) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<
%.asm~: %.asm
	$(NASM) $(NASM_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<