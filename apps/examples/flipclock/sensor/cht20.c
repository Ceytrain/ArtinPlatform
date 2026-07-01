/****************************************************************************
 * apps/examples/flipclock/sensor/cht20.c
 *
 * CHT20 Temperature/Humidity Sensor Driver (I2C via am_i2c)
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>
#include <unistd.h>

#include "am_i2c.h"
#include "cht20.h"
#include "segger_rtt.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define CHT20_I2C_BUS           0
#define CHT20_I2C_SPEED         100000

/****************************************************************************
 * Private Data
 ****************************************************************************/

static am_i2c_t g_cht20_i2c;

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static uint8_t cht20_calc_crc(const uint8_t *data, uint8_t len)
{
  uint8_t crc = 0xFF;
  uint8_t i, j;

  for (i = 0; i < len; i++)
    {
      crc ^= data[i];
      for (j = 0; j < 8; j++)
        {
          if (crc & 0x80)
            {
              crc = (crc << 1) ^ 0x31;
            }
          else
            {
              crc <<= 1;
            }
        }
    }

  return crc;
}

static uint8_t cht20_read_status(uint8_t *status)
{
  uint8_t cmd = CHT20_CMD_STATUS;

  if (am_i2c_write(&g_cht20_i2c, CHT20_I2C_ADDR, &cmd, 1) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] status write NACK\n");
      return CHT20_ERR_NACK;
    }

  if (am_i2c_read(&g_cht20_i2c, CHT20_I2C_ADDR, status, 1) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] status read NACK\n");
      return CHT20_ERR_NACK;
    }

  return CHT20_OK;
}

static uint8_t cht20_reset_reg(uint8_t reg)
{
  uint8_t buf[3];
  uint8_t cmd[3];

  /* Read register */

  cmd[0] = reg;
  cmd[1] = 0x00;
  cmd[2] = 0x00;
  if (am_i2c_write(&g_cht20_i2c, CHT20_I2C_ADDR, cmd, 3) != 0)
    {
      return CHT20_ERR_NACK;
    }

  usleep(5000);

  if (am_i2c_read(&g_cht20_i2c, CHT20_I2C_ADDR, buf, 3) != 0)
    {
      return CHT20_ERR_NACK;
    }

  usleep(10000);

  /* Write back with soft-reset prefix 0xB0 */

  cmd[0] = 0xB0 | reg;
  cmd[1] = buf[1];
  cmd[2] = buf[2];
  if (am_i2c_write(&g_cht20_i2c, CHT20_I2C_ADDR, cmd, 3) != 0)
    {
      return CHT20_ERR_NACK;
    }

  return CHT20_OK;
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

uint8_t cht20_init(void)
{
  uint8_t status;
  uint8_t res;
  uint8_t init_cmd[3] = { CHT20_CMD_INIT, 0x08, 0x00 };

  /* Open I2C bus */

  if (am_i2c_open(&g_cht20_i2c, CHT20_I2C_BUS, CHT20_I2C_SPEED) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] I2C open failed\n");
      return CHT20_ERR_NACK;
    }

  /* Send init command */

  if (am_i2c_write(&g_cht20_i2c, CHT20_I2C_ADDR, init_cmd, 3) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] init cmd NACK\n");
      return CHT20_ERR_NACK;
    }

  usleep(10000);

  /* Check calibration status */

  res = cht20_read_status(&status);
  if (res != CHT20_OK)
    {
      Segger_RTT_printf(0, "[CHT20] read_status failed\n");
      return res;
    }

  Segger_RTT_printf(0, "[CHT20] status=0x%02X\n", status);

  if ((status & CHT20_STATUS_CALIBRATED) != CHT20_STATUS_CALIBRATED)
    {
      Segger_RTT_printf(0, "[CHT20] not calibrated, resetting regs\n");
      cht20_reset_reg(0x1B);
      cht20_reset_reg(0x1C);
      cht20_reset_reg(0x1E);
      usleep(10000);
    }

  Segger_RTT_printf(0, "[CHT20] Init OK\n");
  return CHT20_OK;
}

uint8_t cht20_read(float *temperature, float *humidity)
{
  uint8_t buf[7];
  uint8_t trig_cmd[3] = { CHT20_CMD_TRIGGER, CHT20_CMD_TRIGGER_P1,
                          CHT20_CMD_TRIGGER_P2 };
  uint32_t raw_h, raw_t;
  uint32_t timeout;

  /* Trigger measurement */

  if (am_i2c_write(&g_cht20_i2c, CHT20_I2C_ADDR, trig_cmd, 3) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] trigger NACK\n");
      return CHT20_ERR_NACK;
    }

  /* Wait for measurement */

  usleep(80000);

  /* Poll until not busy */

  timeout = 50;
  do
    {
      if (am_i2c_read(&g_cht20_i2c, CHT20_I2C_ADDR, buf, 1) != 0)
        {
          return CHT20_ERR_NACK;
        }

      if ((buf[0] & CHT20_STATUS_BUSY) == 0)
        {
          break;
        }

      usleep(5000);
      timeout -= 5;
    }
  while (timeout);

  if (buf[0] & CHT20_STATUS_BUSY)
    {
      Segger_RTT_printf(0, "[CHT20] busy timeout\n");
      return CHT20_ERR_BUSY;
    }

  /* Read 7 bytes: status + 6 data + CRC */

  if (am_i2c_read(&g_cht20_i2c, CHT20_I2C_ADDR, buf, 7) != 0)
    {
      Segger_RTT_printf(0, "[CHT20] data read NACK\n");
      return CHT20_ERR_NACK;
    }

  /* Verify CRC over first 6 bytes */

  if (cht20_calc_crc(buf, 6) != buf[6])
    {
      Segger_RTT_printf(0, "[CHT20] CRC error\n");
      return CHT20_ERR_CRC;
    }

  /* Extract raw values */

  raw_h = ((uint32_t)buf[1] << 12) | ((uint32_t)buf[2] << 4) |
          ((uint32_t)buf[3] >> 4);
  raw_t = (((uint32_t)buf[3] & 0x0F) << 16) | ((uint32_t)buf[4] << 8) |
          (uint32_t)buf[5];

  *humidity    = (float)raw_h / 1048576.0f * 100.0f;
  *temperature = (float)raw_t / 1048576.0f * 200.0f - 50.0f;

  return CHT20_OK;
}
