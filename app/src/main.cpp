#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

#include <zephyr/shell/shell.h>    

#include "blink_led.h"



const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(blink_led));


LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

static void cmd_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
    //print device name and ready state
    shell_print(sh, "Info: %s", dev->name);
    shell_print(sh, "Ready: %s", device_is_ready(dev) ? "Yes" : "No");
    return;
}
//calls sensor sample fetch

static void cmd_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
    struct sensor_value value;
    int ret = sensor_sample_fetch(dev);
    if (ret < 0) {
        shell_print(sh, "Failed to fetch sensor sample");
        return;
    }
}
//calls sensor channel get and prints the value to the shell
static int cmd_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
    struct sensor_value value;
    int ret = sensor_channel_get(dev, SENSOR_CHAN_ALL, &value);
    if (ret < 0) {
        shell_print(sh, "Failed to get sensor channel value");
        return ret;
    }

    shell_print(sh, "Sensor value: %d.%06d", value.val1);

    return 0;
}
//set delay for the blink led from the shell and use blink_led_set_delay to set the delay
static void cmd_set_delay(const struct shell *sh, size_t argc, char **argv)
{
    if (argc < 2) {
        shell_error(sh, "Missing delay value.");
        return;
    }

    // Convert argument to integer
    char *endptr;
    unsigned long delay_ms = strtoul(argv[1], &endptr, 10);

    // Check for invalid input
    if (*argv[1] == '\0' || *endptr != '\0') {
        shell_error(sh, "Invalid delay value. Please enter a number.");
        return;
    }

    const uint32_t MIN_DELAY_MS = 100;
    const uint32_t MAX_DELAY_MS = 5000;

    // Check minimum and maximum values
    if (delay_ms < MIN_DELAY_MS || delay_ms > MAX_DELAY_MS) {
        shell_error(sh, "Delay must be between %u and %u ms",
                    MIN_DELAY_MS, MAX_DELAY_MS);
        return;
    }
    // Set the delay
    int ret = blink_led_set_delay(dev, (uint32_t)delay_ms);

    if (ret < 0) {
        shell_error(sh, "Failed to set blink delay (error %d)", ret);
        return;
    }

    shell_print(sh, "Blink delay set to %lu ms", delay_ms);

}
SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor,
    SHELL_CMD(info, NULL, "Get sensor info", cmd_sensor_info),
    SHELL_CMD(fetch, NULL, "Fetch sensor sample", cmd_sensor_fetch),
    SHELL_CMD(read, NULL, "Read sensor value", cmd_sensor_read),
    SHELL_CMD_ARG(set_delay, NULL,"Set blink delay in ms",cmd_set_delay, 2, 0),
    SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(sensor, &sub_sensor, "Sensor commands", NULL);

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
        
    }
}
