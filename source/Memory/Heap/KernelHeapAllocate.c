#include <Memory/Heap.h>
#include <Memory/Paging.h>

/*
@brief 在堆中分配内存空间
@param lpHeap 指向堆描述符表的指针
@param dwFlags 选项
@param dwBytes 需要分配的字节数，不能超过 4096
*/
LPVOID KernelHeapAllocate(LPArenaDescriptorTable lpHeap, DWORD dwFlags, DWORD dwBytes)
{
    if (dwBytes > 4096) return NULL;
    if (dwBytes == 0) dwBytes = 16;
    __asm
    {
        mov eax, 1 ; 最终结果由 eax 移位得到
        mov edx, dwBytes
        bsr ecx, edx ; ecx 保存 most significant set bit 出现的位置
        btr edx, ecx ; most significant set bit 清空
        test edx, 0xFFFFFFFF ; 检测 edx 中是否还有非 0 的位
        jz _end ; 只剩下 0，说明是 2 的整数次幂
        inc ecx ; 还有非 0 的位，不是 2 的整数次幂，移位次数需要加 1
    _end:
        shr eax, cl
        mov dwBytes, eax ; 更新 dwBytes 为不小于其的最小 2 的整数次幂
    }
    if (dwBytes < 256) /* 执行小页面分配 */
    {
    }
    else /* 执行大页面分配 */
    {

    }
}

