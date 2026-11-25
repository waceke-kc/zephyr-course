
#ifndef BLINK_LED_H
#define BLINK_LED_H

#include <zephyr/device.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/*
 * Custom API function:
 * Change the LED blink delay at runtime.
 */
int blink_led_set_delay(const struct device *dev,
                         uint32_t delay_ms);

#ifdef __cplusplus
}
#endif

#endif