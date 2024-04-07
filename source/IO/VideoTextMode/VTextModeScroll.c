/* 上卷若干行 */
// void __cdecl VTextModeScroll(WORD nLines)
// {
//     WORD wStart = VideoTextModeLocateStart(); // 显示区域内存起始地址
//     WORD wLine = wStart % 160; // 当前处于第几行
//     wLine += nLines; // 上卷后的行号
//     if (wLine > 7 * 25) // 处于最后一页，需要将当前页整个向上平移
//     {
//         for (int i = 0; i < 25; i++) // 每页 25 行
//         {
//             VideoTextModeCopyLine(i, wLine + i); // 将当前页面范围全部抄到起始页面
//         }
//         wLine = 0; // 从第零行开始
//     }
//     wStart += wLine * 160; // 每行 160 字节
//     VideoTextModePositionStart(wStart);
// }

