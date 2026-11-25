#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>

#define DT_DRV_COMPAT custom_blink_led // links C code to every DT node with compatible = "blink_led" 

LOG_MODULE_REGISTER(blink_led, CONFIG_SENSOR_LOG_LEVEL);

struct blink_led_config {
    struct gpio_dt_spec gpio;
};

static int blink_led_sample_fetch(const struct device *dev, enum sensor_channel chan)
{

    // this function should turn LED on
    const struct blink_led_config *cfg = dev->config;
    return gpio_pin_set_dt(&cfg->gpio, 1);   // LED on
    
}
static int blink_led_channel_get(const struct device *dev, enum sensor_channel chan, 
    struct sensor_value *val)
{
    // this function should turn LED off
    const struct blink_led_config *cfg = dev->config;
    return gpio_pin_set_dt(&cfg->gpio, 0);   // LED off
}


static const struct sensor_driver_api blink_led_api = {
    .sample_fetch = blink_led_sample_fetch,
    .channel_get = blink_led_channel_get,
};

static int blink_led_init(const struct device *dev)// called during system booy
{
    const struct blink_led_config *cfg = dev->config;
    //Retrieves the read-only configuration data (like which GPIO port and pin number the LED uses) that was defined in the board's Device Tree.
    if (!gpio_is_ready_dt(&cfg->gpio)) {
        LOG_ERR("GPIO device not ready");
        return -ENODEV;
    }
    int ret = gpio_pin_configure_dt(&cfg->gpio, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        LOG_ERR("Failed to configure GPIO pin");
        return ret;
    }
    return 0;
}

#define BLINK_LED_INIT(inst) \
    static const struct blink_led_config blink_led_config_##inst = { \
        .gpio = GPIO_DT_SPEC_INST_GET(inst, gpios), \
    }; \
    DEVICE_DT_INST_DEFINE(inst, blink_led_init, NULL, NULL, &blink_led_config_##inst, POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &blink_led_api);

DT_INST_FOREACH_STATUS_OKAY(BLINK_LED_INIT)
