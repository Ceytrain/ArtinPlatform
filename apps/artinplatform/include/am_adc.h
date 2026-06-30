/****************************************************************************
 * components/drivers/include/am_adc.h
 *
 * ArtinMicro AM ADC API
 *
 ****************************************************************************/

#ifndef __COMPONENTS_DRIVERS_INCLUDE_AM_ADC_H
#define __COMPONENTS_DRIVERS_INCLUDE_AM_ADC_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define AM_ADC_CH0              0
#define AM_ADC_CH1              1
#define AM_ADC_CH2              2
#define AM_ADC_CH3              3
#define AM_ADC_CH4              4
#define AM_ADC_CH5              5
#define AM_ADC_CH6              6
#define AM_ADC_CH7              7
#define AM_ADC_CH8              8
#define AM_ADC_CH9              9
#define AM_ADC_CH10             10
#define AM_ADC_CH11             11
#define AM_ADC_CH12             12
#define AM_ADC_CH13             13
#define AM_ADC_CH14             14
#define AM_ADC_CH15             15
#define AM_ADC_CH_TEMP          16
#define AM_ADC_CH_VREF          17

/****************************************************************************
 * Public Types ****************************************************************************/

typedef struct
{
  int      fd;        /* ADC device file descriptor */
  uint8_t  channel;   /* ADC channel */
  uint32_t resolution; /* ADC resolution in bits (12, 10, 8) */
} am_adc_t;

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int am_adc_open(am_adc_t *adc, int dev, uint8_t channel);
int am_adc_close(am_adc_t *adc);
int am_adc_read(am_adc_t *adc, uint16_t *value);
int am_adc_read_voltage(am_adc_t *adc, uint32_t *mv);

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS_DRIVERS_INCLUDE_AM_ADC_H */
