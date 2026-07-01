#ifndef __BUTTON_H
#define __BUTTON_H

#include <stdint.h>

#define BTN_ID_KEY1     0
#define BTN_ID_KEY2     1
#define BTN_ID_KEY3     2
#define BTN_COUNT       3

#define BTN_EVENT_CLICK        0
#define BTN_EVENT_LONG_PRESS   1

typedef void (*button_cb_t)(uint8_t btn_id, uint8_t event);

void button_init(void);
void button_register_callback(button_cb_t cb);
void button_process(void);

#endif /* __BUTTON_H */
