bits 32

; count of dwords in the memory bitmap
%define cdPrimitiveMemoryBitmap (16)

; DWORD __naked PrimitivePageAllocate()

global PrimitivePageAllocate

extern g_bPrimitiveMemoryPoolBitmap
extern g_isPrimitiveMemoryPoolBitmapEnabled

PrimitivePageAllocate:
    lea edx, [g_bPrimitiveMemoryPoolBitmap] ; edx = &g_bPrimitiveMemoryPoolBitMap
    mov ecx, cdPrimitiveMemoryBitmap
PrimitivePageAllocate.Try:
    test dword [edx + ecx * 4 - 4], 0xFFFF_FFFF ; 检测是否有可用的空闲位
    jnz PrimitivePageAllocate.HasAvailableBit ; 非零，说明有可用的空闲位
PrimitivePageAllocate.Loop:
    loop PrimitivePageAllocate.Try ; 尝试下个 DWORD
    mov eax, -1 ; 循环结束，分配失败，返回 -1
    ret
PrimitivePageAllocate.HasAvailableBit:
    bsf eax, [edx + ecx * 4 - 4] ; 从低位向高位扫描找到第一个空闲 bit 序号
    btr [edx + ecx * 4 - 4], eax ; 清空该 bit
    dec ecx
    shl ecx, 5 ; ecx *= 32
    add eax, ecx ; eax 存放成功分配的 bit
    ret