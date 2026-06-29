/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_lowputc.c
 *
 * MH22xx Low-Level UART Output
 *
 * This file provides the most basic UART output capability, used for
 * early debug output before the full serial driver is initialized.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/arch.h>
#include <nuttx/irq.h>

#include "chip.h"
#include "hardware/mh22xx_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* USART1 registers */

#define MH22XX_USART1_SR    (MH22XX_USART1_BASE + 0x00)
#define MH22XX_USART1_DR    (MH22XX_USART1_BASE + 0x04)
#define MH22XX_USART1_BRR   (MH22XX_USART1_BASE + 0x08)
#define MH22XX_USART1_CR1   (MH22XX_USART1_BASE + 0x0C)

/* USART_SR bits */

#define USART_SR_TXE        (1 << 7)
#define USART_SR_TC         (1 << 6)

/* USART_CR1 bits */

#define USART_CR1_UE        (1 << 13)
#define USART_CR1_TE        (1 << 3)

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline void putreg32(uint32_t val, uint32_t addr)
{
  *(volatile uint32_t *)addr = val;
}

static inline uint32_t getreg32(uint32_t addr)
{
  return *(volatile uint32_t *)addr;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: mh22xx_lowsetup
 *
 * Description:
 *   Initialize USART1 for early debug output
 *
 ****************************************************************************/

void mh22xx_lowsetup(void)
{
  /* Configure USART1: 115200 baud @ 108MHz APB1 clock */

  putreg32(940, MH22XX_USART1_BRR);  /* 108000000 / 115200 = 940 */
  putreg32(USART_CR1_UE | USART_CR1_TE, MH22XX_USART1_CR1);
}

/****************************************************************************
 * Name: arm_lowputc
 *
 * Description:
 *   Output a single character to the UART
 *
 ****************************************************************************/

void arm_lowputc(char ch)
{
  /* Wait for TX buffer empty */

  while (!(getreg32(MH22XX_USART1_SR) & USART_SR_TXE))
    {
    }

  /* Write the character */

  putreg32((uint32_t)ch, MH22XX_USART1_DR);
}
