SUBMODULE := SimpleMain
C_UNITS := SimpleMain
OBJECTS := $(addsuffix .c~, $(C_UNITS))
EXTERNALS := IO/screen.obj Interupt/IntGate.obj Util/stdlib.obj
LLD_FLAGS := --verbose -m elf_i386
CLANG_FLAGS := --verbose -g -c -m32 -nostdlib --target=x86_64-pc-linux-gnu -I $(SOURCE)/include
VPATH := $(_BUILD)

all: $(OBJECTS) $(EXTERNALS)
	$(LLD) $(LLD_FLAGS) -o $(BUILD)/$(MODULE)/$(SUBMODULE).out $(addprefix $(BUILD)/, $(EXTERNALS)) $(addprefix $(BUILD)/$(MODULE)/, $(OBJECTS)) --image-base=0xC0065000 --entry=SimpleMain
%.c~: %.c
	$(CLANG) $(CLANG_FLAGS) -o $(BUILD)/$(MODULE)/$@ $(SOURCE)/$(MODULE)/$(SUBMODULE)/$<