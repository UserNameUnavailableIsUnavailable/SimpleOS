MODULE := Kernel
SUBMODULE := SimpleMain IO
VPATH := $(SOURCE_PATH) $(SOURCE_PATH)/$(MODULE) $(BUILD_PATH)/$(MODULE)
MODULE_SOURCE_PATH := $(SOURCE_PATH)/$(MODULE)
MODULE_BUILD_PATH := $(BUILD_PATH)/$(MODULE)
OBJECTS := SimpleMain.o stdio.o
TARGETS := SimpleMain
.PHONY: $(MODULE) CheckBuildPath

$(TARGETS): CheckBuildPath $(OBJECTS)
	$(LLD) -m elf_i386 -o "$(MODULE_BUILD_PATH)/SimpleMain" "$(MODULE_BUILD_PATH)/SimpleMain.o" "$(MODULE_BUILD_PATH)/stdio.o" --entry=SimpleMain --image-base=0xc0065000 --verbose
SimpleMain.o: SimpleMain.c
	$(CLANG) -I "$(SOURCE_PATH)" -c -m32 -nostdlib -o "$(MODULE_BUILD_PATH)/SimpleMain.o" "$(MODULE_SOURCE_PATH)/SimpleMain.c" --target=x86_64-pc-linux-gnu
stdio.o: asm_PutChar.o asm_LocateCursor.o asm_PositionCursor.o asm_ClearHost.o IO/stdio.c
	$(CLANG) -I "$(SOURCE_PATH)" -c -m32 -nostdlib -o "$(MODULE_BUILD_PATH)/stdio.tmp.o" "$(MODULE_SOURCE_PATH)/IO/stdio.c" --target=x86_64-pc-linux-gnu
	$(LLD) --verbose -m elf_i386 --relocatable -o "$(MODULE_BUILD_PATH)/stdio.o" "$(MODULE_BUILD_PATH)/asm_PutChar.o" "$(MODULE_BUILD_PATH)/asm_LocateCursor.o" "$(MODULE_BUILD_PATH)/asm_PositionCursor.o" "$(MODULE_BUILD_PATH)/asm_ClearHost.o" "$(MODULE_BUILD_PATH)/stdio.tmp.o"
# $(LLD) -m elf_i386 -o "$(MODULE_BUILD_PATH)/stdio.o"  "$(MODULE_BUILD_PATH)/stdio.o"
asm_PutChar.o: IO/asm_PutChar.asm
	nasm "$(MODULE_SOURCE_PATH)/IO/asm_PutChar.asm" -f elf32 -i "$(SOURCE_PATH)" -o "$(MODULE_BUILD_PATH)/asm_PutChar.o"
asm_LocateCursor.o: IO/asm_LocateCursor.asm
	nasm "$(MODULE_SOURCE_PATH)/IO/asm_LocateCursor.asm" -f elf32 -i "$(SOURCE_PATH)" -o "$(MODULE_BUILD_PATH)/asm_LocateCursor.o"
asm_PositionCursor.o: IO/asm_PositionCursor.asm
	nasm "$(MODULE_SOURCE_PATH)/IO/asm_PositionCursor.asm" -f elf32 -i "$(SOURCE_PATH)" -o "$(MODULE_BUILD_PATH)/asm_PositionCursor.o"
asm_ClearHost.o: IO/asm_ClearHost.asm
	nasm "$(MODULE_SOURCE_PATH)/IO/asm_ClearHost.asm" -f elf32 -i "$(SOURCE_PATH)" -o "$(MODULE_BUILD_PATH)/asm_ClearHost.o"
# 检查构建路径是否存在，不存在则创建
CheckBuildPath:
	New-Item -Type Directory -Force -Path "$(MODULE_BUILD_PATH)"