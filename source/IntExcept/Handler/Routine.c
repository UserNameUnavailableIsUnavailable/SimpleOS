#define _8259A_
#include <SimpleDef.h>
#include <Utility/stdlib.h>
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
        DWORD dwStatus = HandlePageFault(0);
        VideoTextModePrintFormatted("[ERR] #PF. Error Code = %x.\r\n", VIDEO_TEXT_MODE_COLOR_ERR, lpIntExceptContext->dwErrorCode);
        KERNEL_ASSERT(dwStatus == PAGE_FAULT_SUCCESS);
        VideoTextModePrintFormatted("[OK] Successfully handles #PF. CR2 = 0x%x.\r\n", VIDEO_TEXT_MODE_COLOR_OK, __readcr2());
    }
    else if (lpIntExceptContext->dwVector == 0x20)
    {
        ScheduleThread(lpIntExceptContext);
    }
}