#include <nuttx/config.h>
#include <stdio.h>
#include <unistd.h>

#include "board_config.h"
#include "lcd/lcd_driver.h"
#include "lvgl/lv_port_disp.h"
#include "lvgl/lv_port_indev.h"
#include "lvgl.h"
#include "ui/ui.h"
#include "clock/clock.h"
#include "sensor/temp_humi.h"
#include "sensor/als.h"
#include "input/button.h"
#include "audio/buzzer.h"
#include "fsman/fsman.h"
#include "settings/settings.h"
#include "usb/protocol.h"

int main(int argc, char *argv[])
{
    RTT_LOGI("=== FlipClock Boot ===\n");

    board_init_pins();
    RTT_LOGI("[INIT] Board pins OK\n");

    lcd_init();
    RTT_LOGI("[INIT] LCD OK\n");

    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    RTT_LOGI("[INIT] LVGL OK\n");

    ui_init();
    RTT_LOGI("[INIT] UI OK\n");

    clock_init();
    RTT_LOGI("[INIT] Clock OK\n");

    fs_init();
    RTT_LOGI("[INIT] FS OK\n");

    temp_humi_init();
    RTT_LOGI("[INIT] Temp/Humi OK\n");

    als_init();
    RTT_LOGI("[INIT] ALS OK\n");

    button_init();
    RTT_LOGI("[INIT] Button OK\n");

    buzzer_init();
    RTT_LOGI("[INIT] Buzzer OK\n");

    settings_init();
    RTT_LOGI("[INIT] Settings OK\n");

    protocol_init();
    RTT_LOGI("[INIT] Protocol OK\n");

    buzzer_ding();

    RTT_LOGI("=== Enter Main Loop ===\n");
    for (;;) {
        lv_task_handler();
        clock_process();
        temp_humi_process();
        als_process();
        button_process();
        buzzer_process();
        protocol_process();
        usleep(10000);
    }

    return 0;
}
