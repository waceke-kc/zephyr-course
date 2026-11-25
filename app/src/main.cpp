#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>



const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(blink_led));

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
   


    if (!device_is_ready(dev)) {
        LOG_ERR("LED device not ready");
        return 0;
    }

    while (1) {
        // Turn the LED on
        sensor_sample_fetch(dev);
        k_msleep(1000); // Wait for 1 second

        // Turn the LED off
        sensor_channel_get(dev, SENSOR_CHAN_ALL, nullptr);
        k_msleep(1000); // Wait for 1 second
    }
}
