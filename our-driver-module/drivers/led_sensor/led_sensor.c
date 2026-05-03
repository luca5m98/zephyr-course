/* Driver implementation */
#define DT_DRV_COMPAT custom_led_sensor

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <led_sensor/led_sensor.h>

struct led_sensor_config {
    struct gpio_dt_spec led_gpio;
};

/* Enciende el LED cuando se hace el fetch */
static int led_sensor_sample_fetch(const struct device *dev, enum sensor_channel chan)
{
    const struct led_sensor_config *config = dev->config;
    gpio_pin_set_dt(&config->led_gpio, 1);
    return 0;
}

/* Apaga el LED cuando se hace el get */
static int led_sensor_channel_get(const struct device *dev, enum sensor_channel chan, struct sensor_value *val)
{
    const struct led_sensor_config *config = dev->config;
    gpio_pin_set_dt(&config->led_gpio, 0);

    /* Retorna valores en cero ya que no es un sensor real */
    if (val != NULL) {
        val->val1 = 0;
        val->val2 = 0;
    }
    return 0;
}

static const struct sensor_driver_api led_sensor_api = {
    .sample_fetch = led_sensor_sample_fetch,
    .channel_get = led_sensor_channel_get,
};

static int led_sensor_init(const struct device *dev)
{
    const struct led_sensor_config *config = dev->config;

    if (!gpio_is_ready_dt(&config->led_gpio)) {
        return -ENODEV;
    }

    return gpio_pin_configure_dt(&config->led_gpio, GPIO_OUTPUT_INACTIVE);
}

#define LED_SENSOR_DEFINE(inst)                                         \
    static const struct led_sensor_config led_sensor_config_##inst = {  \
        .led_gpio = GPIO_DT_SPEC_INST_GET(inst, gpios),                 \
    };                                                                  \
                                                                        \
    DEVICE_DT_INST_DEFINE(inst, led_sensor_init, NULL, NULL,            \
                          &led_sensor_config_##inst, POST_KERNEL,       \
                          CONFIG_SENSOR_INIT_PRIORITY, &led_sensor_api);

DT_INST_FOREACH_STATUS_OKAY(LED_SENSOR_DEFINE)