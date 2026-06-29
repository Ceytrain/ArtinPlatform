#ifndef __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_RCC_H
#define __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_RCC_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* RCC register offsets */

#define MH22XX_RCC_CR_OFFSET        0x00
#define MH22XX_RCC_CFGR_OFFSET      0x04
#define MH22XX_RCC_CIR_OFFSET       0x08
#define MH22XX_RCC_APB2RSTR_OFFSET  0x0C
#define MH22XX_RCC_APB1RSTR_OFFSET  0x10
#define MH22XX_RCC_AHBENR_OFFSET    0x14
#define MH22XX_RCC_APB2ENR_OFFSET   0x18
#define MH22XX_RCC_APB1ENR_OFFSET   0x1C
#define MH22XX_RCC_BDCR_OFFSET      0x20
#define MH22XX_RCC_CSR_OFFSET       0x24

/* RCC_CR bits */

#define RCC_CR_HSION       (1 << 0)
#define RCC_CR_HSIRDY      (1 << 1)
#define RCC_CR_HSEON       (1 << 16)
#define RCC_CR_HSERDY      (1 << 17)
#define RCC_CR_PLLON       (1 << 24)
#define RCC_CR_PLLRDY      (1 << 25)

/* RCC_CFGR bits */

#define RCC_CFGR_SW_HSI    0x00000000
#define RCC_CFGR_SW_HSE    0x00000001
#define RCC_CFGR_SW_PLL    0x00000002
#define RCC_CFGR_SWS_HSI   0x00000000
#define RCC_CFGR_SWS_HSE   0x00000004
#define RCC_CFGR_SWS_PLL   0x00000008
#define RCC_CFGR_HPRE_DIV1 0x00000000
#define RCC_CFGR_PPRE2_DIV1 0x00000000
#define RCC_CFGR_PPRE1_DIV2 0x00000400
#define RCC_CFGR_PLLSRC_HSE 0x00010000
#define RCC_CFGR_PLLMUL27  0x001C0000

/* RCC_APB2ENR bits */

#define RCC_APB2ENR_AFIOEN   (1 << 0)
#define RCC_APB2ENR_IOPAEN   (1 << 2)
#define RCC_APB2ENR_IOPBEN   (1 << 3)
#define RCC_APB2ENR_IOPCEN   (1 << 4)
#define RCC_APB2ENR_IOPDEN   (1 << 5)
#define RCC_APB2ENR_IOPEEN   (1 << 6)
#define RCC_APB2ENR_IOPFEN   (1 << 7)
#define RCC_APB2ENR_ADC1EN   (1 << 9)
#define RCC_APB2ENR_ADC2EN   (1 << 10)
#define RCC_APB2ENR_TIM1EN   (1 << 11)
#define RCC_APB2ENR_SPI1EN   (1 << 12)
#define RCC_APB2ENR_TIM8EN   (1 << 13)
#define RCC_APB2ENR_USART1EN (1 << 14)
#define RCC_APB2ENR_ADC3EN   (1 << 15)
#define RCC_APB2ENR_SYSCFGEN (1 << 0)

#endif /* __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_RCC_H */
