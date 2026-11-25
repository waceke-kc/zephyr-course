#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>


#include "blink_led.h"



const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(blink_led));


LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
   
    struct sensor_value value;
    if (!device_is_ready(dev)) {
        LOG_ERR("LED device not ready");
        return 0;
    }
    int ret = blink_led_set_delay(dev, 5000);

    if (ret < 0) {
        printk("Failed to set blink delay\n");
        return 0;
    }


    while (1) {
        // Turn the LED on
        sensor_sample_fetch(dev);
        

        // Turn the LED off
        sensor_channel_get(dev, SENSOR_CHAN_ALL, &value);
        k_msleep(1000); // Wait for 1 second
    }
}
