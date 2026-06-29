#ifndef __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_GPIO_H
#define __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_GPIO_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* GPIO register offsets */

#define MH22XX_GPIO_CRL_OFFSET    0x00
#define MH22XX_GPIO_CRH_OFFSET    0x04
#define MH22XX_GPIO_IDR_OFFSET    0x08
#define MH22XX_GPIO_ODR_OFFSET    0x0C
#define MH22XX_GPIO_BSRR_OFFSET   0x10
#define MH22XX_GPIO_BRR_OFFSET    0x14
#define MH22XX_GPIO_LCKR_OFFSET   0x18

/* Extended GPIO registers (MH22xx specific) */

#define MH22XX_GPIO_PUPDEN_OFFSET 0x30
#define MH22XX_GPIO_PUPDLOCK_OFFSET 0x34

/* GPIO mode bits */

#define GPIO_MODE_INPUT     0x00
#define GPIO_MODE_OUTPUT_2MHZ  0x02
#define GPIO_MODE_OUTPUT_10MHZ 0x01
#define GPIO_MODE_OUTPUT_50MHZ 0x03

/* GPIO configuration bits */

#define GPIO_CNF_ANALOG     0x00
#define GPIO_CNF_FLOATING   0x04
#define GPIO_CNF_PUPD       0x08
#define GPIO_CNF_PPD        0x08
#define GPIO_CNF_PP         0x00
#define GPIO_CNF_OD         0x04
#define GPIO_CNF_AF_PP      0x08
#define GPIO_CNF_AF_OD      0x0C

#endif /* __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_GPIO_H */
