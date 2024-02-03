%ifndef SEGMENT_SELECTOR
%define SEGMENT_SELECTOR
; Segment selector
;; 请求特权级（Request Privilege Level）
SEGMENT_SELECTOR_RPL_USER equ (0b11) ;; user mode, kernel mode by default
;; 是否 LDT
SEGMENT_SELECTOR_DESCRIPTOR_LDT equ (0b1 << 2)
%endif