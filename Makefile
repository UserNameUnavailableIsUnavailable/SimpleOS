# 项目名称
export PROJECT_NAME := SimpleOS
# 平台
export PLATFORM := x86
# 默认使用Powershell
SHELL := pwsh.exe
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
DISK_FILE := fd_1.44M.img
# 操作系统镜像文件
IMG_NAME := $(PROJECT_NAME).img
# bochs配置文件名称
BOCHS_CONF := bochsrc
# bochs运行日志文件名称
BOCHS_LOG := bochs.log
# bochsdbg调试日志文件名称
BOCHSDBG_LOG := bochsdbg.log
MODULES :=  MBR bootloader
VPATH:=$(CONFIG_PATH) $(BUILD_PATH)

# all: 构建所有需要构建的模块
# MODULES: 需要构建的各个模块
# clean：清理解决方案

.PHONY : all $(MODULES) clean

$(IMG_NAME): MBR/MBR.bin bootloader/bootloader.bin
	Copy-Item -Path "$(TEMPLATE_PATH)/$(DISK_FILE)" -Destination "$(BUILD_PATH)/$(IMG_NAME)"
	dd if="$(BUILD_PATH)/MBR/MBR.bin" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=1 seek=0  conv=notrunc
	dd if="$(BUILD_PATH)/bootloader/bootloader.bin" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=4 seek=1 conv=notrunc
	Set-Content -Path "$(BUILD_PATH)/run.ps1" -Value "bochs -f `"$(CONFIG_PATH)/$(BOCHS_CONF)`" -log `"$(BOCHS_LOG)`""
	Set-Content -Path "$(BUILD_PATH)/debug.ps1" -Value "bochsdbg -f `"$(CONFIG_PATH)/$(BOCHS_CONF)`" -log `"$(BOCHS_LOG)`""

# 各个模块生成后，进行最终构建前的处理（暂时留空）
all: $(MODULES)

# 对source目录下的各个模块进行生成
$(MODULES) : $(BUILD)
	$(MAKE) --directory="$(SOURCE_PATH)/$@" SHELL="$(SHELL)"

$(BUILD) :
	New-Item -Type Directory -Path "$(BUILD_PATH)"

clean : $(BUILD_PATH)
	Remove-Item -Force -Recurse "$(BUILD_PATH)"

$(TEST) :
	New-Item -Type Directory -Path "$(TEST_PATH)"