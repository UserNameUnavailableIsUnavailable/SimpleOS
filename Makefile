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
MODULES :=  "MBR"
VPATH:=$(CONFIG_PATH):$(BUILD_PATH)

$(IMG_NAME): MBR/MBR.bin
	dd if="$(BUILD_PATH)/MBR/MBR.bin" of="$(BUILD_PATH)/$(IMG_NAME)" bs=512 count=1 seek=0  conv=notrunc

	Set-Content -Path "$(BUILD_PATH)/run.ps1" -Value "bochs -f `"$(CURDIR)$(CONF_PATH)/$(BOCHS_CONF)`" -log `"$(BOCHS_LOG)`""

	Set-Content -Path "$(BUILD_PATH)/debug.ps1" -Value "bochsdbg -f `"$(CURDIR)$(CONF_PATH)/$(BOCHS_CONF)`" -log `"$(BOCHS_LOG)`""

all: | $(SOURCE) $(CONFIG) $(BUILD) $(TEST)
	foreach ($$module in $(MODULES)) {$(MAKE) --directory="$(SOURCE_PATH)/$$module" SHELL="$(SHELL)"}

clean:
	Remove-Item -Force -Recurse "$(BUILD_PATH)"

$(BUILD):
	New-Item -Type Directory -Path "$(BUILD_PATH)"

$(TEST):
	New-Item -Type Directory -Path "$(TEST_PATH)"