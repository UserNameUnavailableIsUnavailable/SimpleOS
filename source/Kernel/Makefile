MODULE := Kernel
SUBMODULE := SimpleMain
VPATH := $(SOURCE_PATH) $(SOURCE_PATH)/$(MODULE) $(BUILD_PATH)/$(MODULE)
MODULE_SOURCE_PATH := $(SOURCE_PATH)/$(MODULE)
MODULE_BUILD_PATH := $(BUILD_PATH)/$(MODULE)
OBJECTS := SimpleMain.o
TARGETS := SimpleMain
.PHONY: $(MODULE) CheckBuildPath

$(TARGETS): CheckBuildPath $(OBJECTS)
	$(LLD) "$(MODULE_BUILD_PATH)/SimpleMain.o" -m elf_i386 --entry=SimpleMain --image-base=0xc0065000 -o $(MODULE_BUILD_PATH)/SimpleMain
SimpleMain.o: SimpleMain.c
	$(CLANG) -c -m32 -nostdlib "$(MODULE_SOURCE_PATH)/SimpleMain.c" -o "$(MODULE_BUILD_PATH)/SimpleMain.o" --target=x86_64-pc-linux-gnu
# 检查构建路径是否存在，不存在则创建
CheckBuildPath:
	New-Item -Type Directory -Force -Path "$(MODULE_BUILD_PATH)"