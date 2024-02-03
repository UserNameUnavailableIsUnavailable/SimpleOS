%ifndef MEMORY_DETECTION
%define MEMORY_DETECTION
;; Address Range Descriptor Structure (ARDS) Table
ARDS_SIZE equ 20 ; 单个 ARDS 占 20 字节
ARDST_BASE equ (0xa00) ; ARDS 表起始地址
ARDST_SIZE equ (200) ; ARDS 表容纳 10 个表项，大小为 200 B
ARDST_LIMIT equ (ARDST_SIZE - 1) ; ARDS 表最大字节偏移量
%endif