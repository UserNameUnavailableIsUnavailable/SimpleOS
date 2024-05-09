# SimpleOS 在 Windows 平台下开发，二进制文件可以采用 PE 或 ELF 两种规范。
# 考虑到 SimpleOS 的大部分设计理念参考 Linux，因此采用 ELF 作为二进制规范。
# 若在 Windows 平台下编译，由于需要生成 ELF 格式的二进制文件，需要使用交叉编译工具此处使用的交叉编译工具为 LLVM-MinGW。
# 项目地址：https://github.com/mstorsjo/llvm-mingw

CROSS_TOOLCHAIN_PATH := C:/toolchain/CrossUtils/llvm-mingw-20240207-ucrt-x86_64/bin
ifeq ($(OS), Windows_NT)
	SHELL := pwsh.exe
	export CLANG := &"$(CROSS_TOOLCHAIN_PATH)/i686-w64-mingw32-clang.exe"
	export LLD := &"$(CROSS_TOOLCHAIN_PATH)/ld.lld.exe"
	export NASM := nasm
	export CLANG_DEBUG_FLAG := -g
else
	SHELL := pwsh
	export CLANG := clang
	export LLD := ld.lld
	export NASM := nasm
	export CLANG_DEBUG_FLAG := -g
endif

# 项目名称
export PROJECT_NAME := SimpleOS
# 平台
export PLATFORM := x86
# pwsh.exe执行命令参数
export .SHELLFLAGS := -NoProfile -Command
# 项目文件根目录，可能存在空格
# make 应使用带下划线的宏作为路径，如 _ROOT，其中空格被替换为 \空格 以确保空格能被正确处理
# powershell 应使用不带下划线的宏作为路径，如 ROOT 其中空格被替换为 `u{20} （`空格 也可以）以确保空格能被正确处理
export ROOT := $(shell (Get-Location).toString() -replace("\\", "/") -replace(" ", "``u{20}"))
export _ROOT := $(shell (Get-Location).toString() -replace("\\", "/") -replace(" ", "\ "))
# 源码文件路径
export SOURCE := $(ROOT)/source
export _SOURCE := $(_ROOT)/source
# 配置文件路径
export CONFIG := $(ROOT)/config
export _CONFIG := $(_ROOT)/config
# 构建路径
export BUILD := $(ROOT)/build
export _BUILD := $(_ROOT)/build
# 论文路径
export PAPER := $(ROOT)/Paper
export _PAPER := $(ROOT)/Paper
# 模板路径
# TEMPLATE := $(ROOT)/template
# _TEMPLATE := $(_ROOT)/template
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
MODULES :=  Boot IO Kernel Util Interupt
VPATH:=$(_CONFIG) $(_BUILD)
# all: 构建所有需要构建的模块
# MODULES: 需要构建的各个模块
# clean：清理解决方案
.PHONY : all $(MODULES) CLEAN Img Binary Paper

all: $(MODULES)
	New-Item -Type Directory -Path $(BUILD) -Force
	$(MAKE) binary --file=Makefile.mk --directory=$(ROOT) SHELL="$(SHELL)"
	$(MAKE) img --file=Makefile.mk --directory=$(ROOT) SHELL="$(SHELL)"

# 单独构建每个模块，采用部分链接方式分阶段产生 .obj，最后制作镜像时完成最终链接
$(MODULES):
	$(MAKE) --file=Makefile.mk --directory=$(SOURCE)/$@ SHELL="$(SHELL)"
# 将各个 .obj 链接并重定向，入口为 SimpleMain
Binary:
	$(LLD) $(BUILD)/*.obj -o $(BUILD)/SimpleOS.out --image-base=0xC0065000 --entry=SimpleMain --verbose -m elf_i386
Img:
	qemu-img create -q -u $(BUILD)/SimpleOS.img 1G
# MBR 分区位于磁盘 0 号扇区
	dd if=$(BUILD)/MBR.bin of=$(BUILD)/$(IMG_NAME) bs=512 count=1 seek=0  conv=notrunc
# loader 位于磁盘 1 ~ 4 号扇区
	dd if=$(BUILD)/loader.bin of=$(BUILD)/$(IMG_NAME) bs=512 count=4 seek=1 conv=notrunc
# kernel 位于磁盘 5 ~ 196 号扇区
	dd if=$(BUILD)/SimpleOS.out of=$(BUILD)/$(IMG_NAME) bs=512 count=192 seek=5 conv=notrunc
Assets:
# 构建资源非常耗时，因此单独作为一个目标
	cd $(PAPER)/Assets && ./MakePDF.ps1
CleanAssets:
	Get-ChildItem $(PAPER)/Assets -Filter "*.pdf" -Recurse | Remove-Item
Paper:
	if (Test-Path $(BUILD)/Paper/main.aux) {Remove-Item $(BUILD)/Paper/main.aux}
	xelatex --shell-escape -8bit --output-dir=$(BUILD)/Paper $(PAPER)/main.tex
# 注意，texlive 根目录下 texlive/2023/texmf-dist/web2c/texmf.cnf 文件中 openout_any 必须设置成 a 或 r，不能为 p
	bibtex $(BUILD)/Paper/main
	New-Item -Type Directory -Force -Path $(BUILD)/Paper
	xelatex --shell-escape -8bit --output-dir=$(BUILD)/Paper $(PAPER)/main.tex
	xelatex --shell-escape -8bit --output-dir=$(BUILD)/Paper $(PAPER)/main.tex
# 清空构建记录
clean: | $(_BUILD)
	Remove-Item -Force -Recurse $(BUILD)