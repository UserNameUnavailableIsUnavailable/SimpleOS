#define _8259A_
#include <SimpleDef.h>
#include <Utility/CLib.h>
#include <Utility/intrinsic.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <IntExcept/Debug.h>
#include <IO/VideoTextMode.h>
#include <Memory/Segmentation.h>
#include <Memory/Paging.h>
#include <ProcessThread/ProcessThread.h>
/*
@brief 中断处理函数派发
@param `lpIntExceptContext` 触发中断时保存的上下文
*/

void DispatchIntExceptHandler(LPIntExceptContext lpIntExceptContext)
{
    // VideoTextModePrintFormatted("IntExcept 0x%x.\r\n", VIDEO_TEXT_MODE_FOREGROUND_MAGENTA | VIDEO_TEXT_MODE_FOREGROUND_BRIGHT | VIDEO_TEXT_MODE_BACKGROUND_BLACK, int_except_context.dwVector);
    if (lpIntExceptContext->dwVector == 0xE) /* 缺页中断 */
    {
        if (__readcr2() == 0)
        {
            printk("cs:eip = %x:%x\r\n", lpIntExceptContext->dwCS, lpIntExceptContext->dwEIP);
            printk("ss:esp = %x:%x\r\n", lpIntExceptContext->dwSS, lpIntExceptContext->dwESP);
        }
        KERNEL_ASSERT(__readcr2() != 0, "Attempt to dereference NULL.\r\n");
        DWORD dwStatus = HandlePageFault(0);
        KERNEL_ASSERT(dwStatus == PAGE_FAULT_SUCCESS, "Fails to handle #PF. #PF error code = %d. CR2 = 0x%x.\r\n", lpIntExceptContext->dwErrorCode, __readcr2());
    }
    else if (lpIntExceptContext->dwVector == 0x20)
    {
        ScheduleThread(lpIntExceptContext);
    }
}