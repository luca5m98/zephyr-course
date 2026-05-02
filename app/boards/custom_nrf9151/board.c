#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int custom_board_init(void)
{
    printk("Board Initialized\n");
    return 0;
}

SYS_INIT(custom_board_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);