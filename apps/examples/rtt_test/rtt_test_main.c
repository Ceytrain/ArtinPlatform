#include <nuttx/config.h>
#include <stdio.h>
#include <unistd.h>
#include <segger/segger_rtt.h>

int main(int argc, char *argv[])
{
    int count = 0;

    /* 测试 RTT 输出 */
    Segger_RTT_printf(0, "=== RTT Test Start ===\n");
    Segger_RTT_printf(0, "Board: MH22D3CSU6-FlipClock\n");
    Segger_RTT_printf(0, "Platform: ArtinPlatform\n\n");

    for (int i = 0; i < 10; i++) {
        Segger_RTT_printf(0, "RTT Test #%d - Hello from FlipClock!\n", count++);
        usleep(1000000); /* 1 秒 */
    }

    Segger_RTT_printf(0, "=== RTT Test Complete ===\n");

    return 0;
}
