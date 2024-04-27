SECTIONS
{
    .data :
    {
        /* 以下符号指定为绝对符号，在可重定位文件中写死 */
        g_VideoTextModeMemory = ABSOLUTE(0xC001A000);
        g_VideoBlackWhiteMemory = ABSOLUTE(0xC0012000);
        g_VideoColorMemory = ABSOLUTE(0xC0002000);
        g_MemoryAddressMap = ABSOLUTE(0xC0062000);
        g_PageDirectory = ABSOLUTE(0xFFFFF000);
        g_UserPageTable = ABSOLUTE(0xFFC00000);
        g_KernelPageTable = ABSOLUTE(0xFFF00000);
        g_GDT = ABSOLUTE(0xC0000000);
        g_IDT = ABSOLUTE(0xC0000800);
        g_LocalAPIC = ABSOLUTE(0xC0063000);
        g_aRunningThread = ABSOLUTE(0xC0064000);
    }
}