
#define DT_DRV_COMPAT custom_blink_led

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <errno.h>
#include <stdint.h>

#include "blink_led.h"

LOG_MODULE_REGISTER(blink_led, LOG_LEVEL_INF);


/*----------------------------------------------------------
 * 1. Static configuration
 *
 * Hardware configuration obtained from devicetree.
 * This structure does not change at runtime.
 *----------------------------------------------------------*/

struct blink_led_config {
    struct gpio_dt_spec gpio;
};


/*----------------------------------------------------------
 * 2. Dynamic data
 *
 * Runtime parameters that can be changed by the application.
 *----------------------------------------------------------*/

struct blink_led_data {
    uint32_t blink_delay_ms;
};


/*----------------------------------------------------------
 * 3. Initialization function
 *----------------------------------------------------------*/

static int blink_led_init(const struct device *dev)
{
    const struct blink_led_config *config = dev->config;

    if (!gpio_is_ready_dt(&config->gpio)) {
        LOG_ERR("GPIO device not ready");
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(
        &config->gpio,
        GPIO_OUTPUT_INACTIVE
    );

    if (ret < 0) {
        LOG_ERR("Failed to configure LED GPIO");
        return ret;
    }

    LOG_INF("Blink LED driver initialized");

    return 0;
}


/*----------------------------------------------------------
 * 4. sensor_sample_fetch()
 *
 * Turns the LED ON and keeps it on for the configured delay.
 *----------------------------------------------------------*/

static int blink_led_sample_fetch(
    const struct device *dev,
    enum sensor_channel chan)
{
    const struct blink_led_config *config = dev->config;
    const struct blink_led_data *data = dev->data;

    ARG_UNUSED(chan);

    int ret = gpio_pin_set_dt(&config->gpio, 1);

    if (ret < 0) {
        LOG_ERR("Failed to turn LED ON");
        return ret;
    }

    LOG_INF("LED ON");

    /* Use the runtime parameter */
    k_msleep(data->blink_delay_ms);

    return 0;
}


/*----------------------------------------------------------
 * 5. sensor_channel_get()
 *
 * Turns the LED OFF.
 *----------------------------------------------------------*/

static int blink_led_channel_get(
    const struct device *dev,
    enum sensor_channel chan,
    struct sensor_value *val)
{
    const struct blink_led_config *config = dev->config;

    if (chan != SENSOR_CHAN_ALL) {
        return -ENOTSUP;
    }

    int ret = gpio_pin_set_dt(&config->gpio, 0);

    if (ret < 0) {
        LOG_ERR("Failed to turn LED OFF");
        return ret;
    }

    val->val1 = 0;
    val->val2 = 0;

    LOG_INF("LED OFF");

    return 0;
}


/*----------------------------------------------------------
 * 6. Custom API implementation
 *
 * Changes the blink delay in the dynamic data structure.
 *----------------------------------------------------------*/

static int blink_led_set_delay_impl(
    const struct device *dev,
    uint32_t delay_ms)
{
    struct blink_led_data *data = dev->data;

    /* Limit delay to 60 seconds */
    if (delay_ms > 60000U) {
        return -EINVAL;
    }

    data->blink_delay_ms = delay_ms;

    LOG_INF("Blink delay set to %u ms",
            (unsigned int)delay_ms);

    return 0;
}


/*----------------------------------------------------------
 * 7. Custom driver API structure
 *
 * The sensor API must be the first member.
 *----------------------------------------------------------*/

struct blink_led_driver_api {
    struct sensor_driver_api sensor_api;

    int (*set_delay)(
        const struct device *dev,
        uint32_t delay_ms
    );
};


/*----------------------------------------------------------
 * 8. API instance
 *----------------------------------------------------------*/

static const struct blink_led_driver_api blink_led_api = {
    .sensor_api = {
        .sample_fetch = blink_led_sample_fetch,
        .channel_get = blink_led_channel_get,
    },

    .set_delay = blink_led_set_delay_impl,
};


/*----------------------------------------------------------
 * 9. Public custom API function
 *
 * Called from main.c
 *----------------------------------------------------------*/

int blink_led_set_delay(
    const struct device *dev,
    uint32_t delay_ms)
{
    if (dev == NULL) {
        return -EINVAL;
    }

    if (!device_is_ready(dev)) {
        return -ENODEV;
    }

    const struct blink_led_driver_api *api =
        (const struct blink_led_driver_api *)dev->api;

    if (api->set_delay == NULL) {
        return -ENOSYS;
    }

    return api->set_delay(dev, delay_ms);
}


/*----------------------------------------------------------
 * 10. Device instantiation
 *
 * Creates a device for every enabled compatible node.
 *----------------------------------------------------------*/

#define BLINK_LED_INIT(inst)                                      \
                                                                    \
    static const struct blink_led_config blink_led_config_##inst = { \
        .gpio = GPIO_DT_SPEC_INST_GET(inst, gpios),                \
    };                                                              \
                                                                    \
    static struct blink_led_data blink_led_data_##inst = {          \
        .blink_delay_ms = 1000U,                                    \
    };                                                              \
                                                                    \
    DEVICE_DT_INST_DEFINE(                                          \
        inst,                                                        \
        blink_led_init,                                              \
        NULL,                                                         \
        &blink_led_data_##inst,                                      \
        &blink_led_config_##inst,                                    \
        POST_KERNEL,                                                  \
        CONFIG_SENSOR_INIT_PRIORITY,                                  \
        &blink_led_api                                               \
    );


DT_INST_FOREACH_STATUS_OKAY(BLINK_LED_INIT)