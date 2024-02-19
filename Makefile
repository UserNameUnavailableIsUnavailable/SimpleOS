# SimpleOS 在 Windows 平台下开发，二进制文件可以采用 PE 或 ELF 两种规范。
# 考虑到 SimpleOS 的大部分设计理念参考 Linux，因此采用 ELF 作为二进制规范。
# 若在 Windows 平台下需要使用交叉编译工具，此处使用的交叉编译工具为 LLVM-MinGW。
# 项目地址：https://github.com/mstorsjo/llvm-mingw
CROSS_TOOLCHAIN_PATH := C:/toolchain/CrossUtils/llvm-mingw-20240207-ucrt-x86_64/bin
ifeq ($(OS), Windows_NT)
	SHELL := pwsh.exe
	export CLANG := $(CROSS_TOOLCHAIN_PATH)/i686-w64-mingw32-clang.exe
	export LLD := $(CROSS_TOOLCHAIN_PATH)/ld.lld.exe
else
	SHELL := pwsh
	export CLANG := clang
	export LLD := lld
endif
# 项目名称
export PROJECT_NAME := SimpleOS
# 平台
export PLATFORM := x86
# pwsh.exe执行命令参数
export .SHELLFLAGS := -NoProfile -Command
# 项目文件根目录
export ROOT := $(shell (Get-Location).toString() -replace("\\", "/"))
# 源码文件路径
SOURCE=source
export SOURCE_PATH := $(ROOT)/$(SOURCE)
# 配置文件路径
CONFIG=config
export CONFIG_PATH := $(ROOT)/$(CONFIG)
# 构建路径
BUILD=build
export BUILD_PATH := $(ROOT)/$(BUILD)
# 测试路径
TEST=test
export TEST_PATH := $(ROOT)/$(TEST)
# 模板路径
TEMPLATE=template
TEMPLATE_PATH = $(ROOT)/$(TEMPLATE)
# 磁盘属性
DISK_FILE := hd_1GiB.img
# 操作系统镜像文件
IMG_NAME := $(PROJECT_NAME).img
# bochs配置文件名称
BOCHS_RUN_CONFIG := bochs-run.cfg
BOCHS_DEBUG_CONFIG := bochs-debug.cfg
# bochs运行日志文件名称
BOCHS_RUN_LOG := $(PROJECT_NAME)-run.log
# bochsdbg调试日志文件名称
BOCHS_DEBUG_LOG := $(PROJECT_NAME)-debug.log
MODULES :=  Boot Kernel
VPATH:=$(CONFIG_PATH) $(BUILD_PATH)
INTERMEDIATES := Boot/MBR.bin Boot/loader.bin Kernel/SimpleMain
# all: 构建所有需要构建的模块
# MODULES: 需要构建的各个模块
# clean：清理解决方案
.PHONY : all $(MODULES) clean CheckBuildPath

$(IMG_NAME): $(INTERMEDIATES)
	Copy-Item -Path "$(TEMPLATE_PATH)/$(DISK_FILE)" -Destination "$(BUILD_PATH)/$(IMG_NAME)"
# MBR 分区位于磁盘 0 号扇区
	dd if="$(BUILD_PATH)/Boot/MBR.bin" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=1 seek=0  conv=notrunc
# loader 位于磁盘 1 ~ 4 号扇区
	dd if="$(BUILD_PATH)/Boot/loader.bin" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=4 seek=1 conv=notrunc
# kernel 位于磁盘 5 ~ 196 号扇区
	dd if="$(BUILD_PATH)/Kernel/SimpleMain" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=192 seek=5 conv=notrunc
# 构建各个模块
all: CheckBuildPath $(MODULES)
	Set-Content -Path "$(BUILD_PATH)/run.ps1" -Value "bochs -f `"$(CONFIG_PATH)/$(BOCHS_RUN_CONFIG)`" -log `"$(BOCHS_RUN_LOG)`""
	Set-Content -Path "$(BUILD_PATH)/debug.ps1" -Value "bochsdbg -f `"$(CONFIG_PATH)/$(BOCHS_DEBUG_CONFIG)`" -dbglog `"$(BOCHS_DEBUG_LOG)`""
# 单独构建每个模块
$(MODULES):
	$(MAKE) --directory="$(SOURCE_PATH)/$@" SHELL="$(SHELL)"
# 清空构建记录
clean : $(BUILD_PATH)
	Remove-Item -Force -Recurse "$(BUILD_PATH)"
# 检查构建路径是否存在，不存在则创建
CheckBuildPath:
	New-Item -Type Directory -Path "$(BUILD_PATH)" -Force