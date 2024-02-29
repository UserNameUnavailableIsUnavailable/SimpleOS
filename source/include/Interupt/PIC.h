#pragma once
/* 8259A 芯片 */
#ifdef _8259A_
#define PIC_MASTER_CTRL_PORT (0x20)
#define PIC_SLAVE_CTRL_PORT (0xA0)
#define PIC_MASTER_DATA_PORT (0x21)
#define PIC_SLAVE_DATA_PORT (0xA1)
#endif