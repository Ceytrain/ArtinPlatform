/****************************************************************************
 * platforms/megahunt/mh22xx/mh22xx_serial.c
 *
 * MH22xx Serial Driver
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/serial/serial.h>
#include <nuttx/irq.h>

#include "arm_internal.h"
#include "chip.h"
#include "hardware/mh22xx_memorymap.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* USART register offsets */

#define USART_SR    0x00
#define USART_DR    0x04
#define USART_BRR   0x08
#define USART_CR1   0x0C
#define USART_CR2   0x10
#define USART_CR3   0x14

/* USART_CR1 bits */

#define CR1_UE      (1 << 13)
#define CR1_TE      (1 << 3)
#define CR1_RE      (1 << 2)
#define CR1_RXNEIE  (1 << 5)
#define CR1_TCIE    (1 << 6)
#define CR1_TXEIE   (1 << 7)

/* USART_SR bits */

#define SR_TXE      (1 << 7)
#define SR_TC       (1 << 6)
#define SR_RXNE     (1 << 5)

/* Buffer sizes */

#define UART_TXBUFSIZE  256
#define UART_RXBUFSIZE  256

/****************************************************************************
 * Private Data
 ****************************************************************************/

static uint8_t g_uart1txbuffer[UART_TXBUFSIZE];
static uint8_t g_uart1rxbuffer[UART_RXBUFSIZE];
static struct uart_dev_s g_uart1dev;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static inline void mh22xx_putreg32(uint32_t val, uint32_t base, uint32_t offset)
{
  putreg32(val, base + offset);
}

static inline uint32_t mh22xx_getreg32(uint32_t base, uint32_t offset)
{
  return getreg32(base + offset);
}

static int mh22xx_setup(struct uart_dev_s *dev)
{
  /* Enable USART1 clock */

  modifyreg32(MH22XX_RCC_APB2ENR, 0, (1 << 4));

  /* Configure USART1: 115200 baud @ 108MHz APB2 clock */

  mh22xx_putreg32(940, MH22XX_USART1_BASE, USART_BRR);

  /* Enable TX, RX */

  mh22xx_putreg32(CR1_UE | CR1_TE | CR1_RE, MH22XX_USART1_BASE, USART_CR1);

  return OK;
}

static void mh22xx_shutdown(struct uart_dev_s *dev)
{
  /* Disable USART1 */

  mh22xx_putreg32(0, MH22XX_USART1_BASE, USART_CR1);
}

static int mh22xx_attach(struct uart_dev_s *dev)
{
  /* Attach USART1 interrupt */

  irq_attach(MH22XX_IRQ_USART1, mh22xx_interrupt, dev);

  /* Enable USART1 RXNE interrupt */

  modifyreg32(MH22XX_USART1_BASE + USART_CR1, 0, CR1_RXNEIE);

  return OK;
}

static void mh22xx_detach(struct uart_dev_s *dev)
{
  /* Disable USART1 interrupts */

  modifyreg32(MH22XX_USART1_BASE + USART_CR1, CR1_RXNEIE, 0);

  /* Detach USART1 interrupt */

  irq_detach(MH22XX_IRQ_USART1);
}

static int mh22xx_ioctl(struct file *filep, int cmd, unsigned long arg)
{
  int ret = OK;

  switch (cmd)
    {
      default:
        ret = -ENOTTY;
        break;
    }

  return ret;
}

static int mh22xx_receive(struct uart_dev_s *dev, unsigned int *status)
{
  int rbr;

  /* Read the status register */

  *status = mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR);

  /* Read the data register */

  rbr = mh22xx_getreg32(MH22XX_USART1_BASE, USART_DR);

  return rbr;
}

static void mh22xx_rxint(struct uart_dev_s *dev, bool enable)
{
  if (enable)
    {
      modifyreg32(MH22XX_USART1_BASE + USART_CR1, 0, CR1_RXNEIE);
    }
  else
    {
      modifyreg32(MH22XX_USART1_BASE + USART_CR1, CR1_RXNEIE, 0);
    }
}

static bool mh22xx_rxavailable(struct uart_dev_s *dev)
{
  return (mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_RXNE) != 0;
}

static void mh22xx_send(struct uart_dev_s *dev, int ch)
{
  /* Wait for TX buffer empty */

  while ((mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_TXE) == 0)
    {
    }

  /* Write the character */

  mh22xx_putreg32((uint32_t)ch, MH22XX_USART1_BASE, USART_DR);
}

static void mh22xx_txint(struct uart_dev_s *dev, bool enable)
{
  if (enable)
    {
      modifyreg32(MH22XX_USART1_BASE + USART_CR1, 0, CR1_TXEIE);
    }
  else
    {
      modifyreg32(MH22XX_USART1_BASE + USART_CR1, CR1_TXEIE, 0);
    }
}

static bool mh22xx_txready(struct uart_dev_s *dev)
{
  return (mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_TXE) != 0;
}

static bool mh22xx_txempty(struct uart_dev_s *dev)
{
  return (mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_TC) != 0;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: mh22xx_interrupt
 *
 * Description:
 *   USART1 interrupt handler
 *
 ****************************************************************************/

static int mh22xx_interrupt(int irq, void *context, void *arg)
{
  struct uart_dev_s *dev = (struct uart_dev_s *)arg;

  /* Check if RXNE interrupt */

  if (mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_RXNE)
    {
      /* Receive the character */

      uart_recvchars(dev);
    }

  /* Check if TXE interrupt */

  if (mh22xx_getreg32(MH22XX_USART1_BASE, USART_SR) & SR_TXE)
    {
      /* Transmit the next character */

      uart_xmitchars(dev);
    }

  return OK;
}

/****************************************************************************
 * Public Data
 ****************************************************************************/

static const struct uart_ops_s g_uart1ops =
{
  .setup       = mh22xx_setup,
  .shutdown    = mh22xx_shutdown,
  .attach      = mh22xx_attach,
  .detach      = mh22xx_detach,
  .ioctl       = mh22xx_ioctl,
  .receive     = mh22xx_receive,
  .rxint       = mh22xx_rxint,
  .rxavailable = mh22xx_rxavailable,
  .send        = mh22xx_send,
  .txint       = mh22xx_txint,
  .txready     = mh22xx_txready,
  .txempty     = mh22xx_txempty,
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: arm_serialinit
 *
 * Description:
 *   Register serial console and serial ports
 *
 ****************************************************************************/

void arm_serialinit(void)
{
  /* Configure USART1 */

  g_uart1dev.ops = &g_uart1ops;
  g_uart1dev.isconsole = true;
  g_uart1dev.recv.size = UART_RXBUFSIZE;
  g_uart1dev.recv.buffer = g_uart1rxbuffer;
  g_uart1dev.xmit.size = UART_TXBUFSIZE;
  g_uart1dev.xmit.buffer = g_uart1txbuffer;

  /* Register /dev/ttyS0 */

  uart_register("/dev/ttyS0", &g_uart1dev);
}
