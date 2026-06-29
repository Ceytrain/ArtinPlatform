#ifndef __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_UART_H
#define __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_UART_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* USART register offsets */

#define MH22XX_USART_SR_OFFSET    0x00
#define MH22XX_USART_DR_OFFSET    0x04
#define MH22XX_USART_BRR_OFFSET   0x08
#define MH22XX_USART_CR1_OFFSET   0x0C
#define MH22XX_USART_CR2_OFFSET   0x10
#define MH22XX_USART_CR3_OFFSET   0x14

/* USART_SR bits */

#define USART_SR_PE        (1 << 0)
#define USART_SR_FE        (1 << 1)
#define USART_SR_NE        (1 << 2)
#define USART_SR_ORE       (1 << 3)
#define USART_SR_IDLE      (1 << 4)
#define USART_SR_RXNE      (1 << 5)
#define USART_SR_TC        (1 << 6)
#define USART_SR_TXE       (1 << 7)
#define USART_SR_LBD       (1 << 8)
#define USART_SR_CTS       (1 << 9)

/* USART_CR1 bits */

#define USART_CR1_RE       (1 << 2)
#define USART_CR1_TE       (1 << 3)
#define USART_CR1_IDLEIE   (1 << 4)
#define USART_CR1_RXNEIE   (1 << 5)
#define USART_CR1_TCIE     (1 << 6)
#define USART_CR1_TXEIE    (1 << 7)
#define USART_CR1_PEIE     (1 << 8)
#define USART_CR1_PS       (1 << 9)
#define USART_CR1_PCE      (1 << 10)
#define USART_CR1_WAKE     (1 << 11)
#define USART_CR1_M        (1 << 12)
#define USART_CR1_UE       (1 << 13)

#endif /* __ARCH_ARM_SRC_MH22XX_HARDWARE_MH22XX_UART_H */
