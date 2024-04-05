bits 32

; count of dwords in the memory bitmap

; DWORD __naked PrimitivePageAllocate()

global PrimitivePageAllocate

extern g_dwaPrimitiveMemoryPoolBitmap
extern g_dwMemoryPoolBitmapSearchIndex

PrimitivePageAllocate:
    lea edx, [g_dwaPrimitiveMemoryPoolBitmap] ; edx = &g_dwaPrimitiveMemoryPoolBitMap
    mov ecx, [g_dwMemoryPoolBitmapSearchIndex]
PrimitivePageAllocate.Try:
    test ecx, 0xFFFF_FFFF ; 判断索引是否为 0
    jz PrimitivePageAllocate.NoAvailableBit ; 若为 0 直接失败
    test dword [edx + ecx * 4 - 4], 0xFFFF_FFFF ; 检测是否有可用的空闲位
    jnz PrimitivePageAllocate.HasAvailableBit ; 非零，说明有可用的空闲位
PrimitivePageAllocate.Loop:
    loop PrimitivePageAllocate.Try ; 尝试下个 DWORD
    mov dword [g_dwMemoryPoolBitmapSearchIndex], 0 ; 索引设置为 0，表示此时无内存可分配
PrimitivePageAllocate.NoAvailableBit:
    mov eax, -1 ; 循环结束，分配失败，返回 -1
    ret
PrimitivePageAllocate.HasAvailableBit:
    bsf eax, [edx + ecx * 4 - 4] ; 从低位向高位扫描找到第一个空闲 bit 序号
    btr [edx + ecx * 4 - 4], eax ; 清空该 bit
    mov [g_dwMemoryPoolBitmapSearchIndex], ecx ; 更新索引（仅在分配成功后更新索引）
    dec ecx
    shl ecx, 5 ; ecx *= 32
    add eax, ecx ; eax 存放成功分配的 bit
    ret