SUBMODULE := stdlib
C_UNITS := itoa utoa strlen
OBJECTS := $(addsuffix .c~, $(C_UNITS))
CLANG_FLAGS := --verbose $(CLANG_DEBUG_FLAG) -c -m32 -nostdlib --target=i386-pc-linux-gnu-elf -I $(SOURCE)/include
LLD_FLAGS := --verbose --relocatable -m elf_i386
VPATH := $(_BUILD)

all: $(OBJECTS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).obj $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS))
%.c~: %.c
	$(CLANG) $(CLANG_DEBUG_FLAG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<