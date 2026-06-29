#ifndef __ARCH_ARM_INCLUDE_MH22XX_CHIP_H
#define __ARCH_ARM_INCLUDE_MH22XX_CHIP_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* MH22xx supports 16 priority levels (4 bits) */

#define NVIC_SYSH_PRIORITY_MIN      0xf0
#define NVIC_SYSH_PRIORITY_DEFAULT  0x80
#define NVIC_SYSH_PRIORITY_MAX      0x00
#define NVIC_SYSH_PRIORITY_STEP     0x10

#endif /* __ARCH_ARM_INCLUDE_MH22XX_CHIP_H */
