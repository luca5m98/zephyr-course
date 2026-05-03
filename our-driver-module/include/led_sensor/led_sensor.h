/* Public C API definition */
#ifndef ZEPHYR_INCLUDE_DRIVERS_LED_SENSOR_H_
#define ZEPHYR_INCLUDE_DRIVERS_LED_SENSOR_H_

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <stdbool.h>

int led_sensor_set_enabled(const struct device *dev, bool enabled);

#endif /* ZEPHYR_INCLUDE_DRIVERS_LED_SENSOR_H_ */