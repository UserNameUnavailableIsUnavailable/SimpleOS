%ifndef MEMORY_DETECTION_S
%define MEMORY_DETECTION_S
%include "bootloader.S"
;; Address Range Descriptor Structure (ARDS) Table 
; 单个 ARDS 占 20 字节
%define ARDS_SIZE (20)
; ARDS 表容纳20个表项
%define ARDST_SIZE (20 * ARDS_SIZE) 
; ARDS 表最大字节偏移量
%define ARDST_LIMIT (ARDST_SIZE - 1) 
%endif