#include <nuttx/config.h>
#include <stdio.h>
#include <unistd.h>
#include "am.h"

int main(int argc, char *argv[])
{
    printf("=== FlipClock Boot ===\n");
    
    am_init();
    printf("[INIT] AM framework OK\n");
    
    /* TODO: Initialize modules */
    
    printf("=== Enter Main Loop ===\n");
    for (;;) {
        /* TODO: Process modules */
        usleep(10000);
    }
    
    return 0;
}
