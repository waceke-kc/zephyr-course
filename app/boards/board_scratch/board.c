#include <zephyr/kernel.h>
#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int board_init(void)
{
    printk("Board initialized\n");
    return 0;
}

/* Register the initialization function */
SYS_INIT(board_init, APPLICATION, 0);