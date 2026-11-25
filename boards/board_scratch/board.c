#include <zephyr/init.h>
#include <zephyr/kernel.h>

static int board_init(void)
{
    printk("Board initialization complete\n");
    return 0;
}

/* Register the initialization function */
SYS_INIT(board_init, APPLICATION, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT);