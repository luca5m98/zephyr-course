/* Driver implementation */
#define DT_DRV_COMPAT custom_led_sensor

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <led_sensor/led_sensor.h>
#include <zephyr/shell/shell.h>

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

#if defined(CONFIG_SHELL)

/* El dispositivo es obtenido automáticamente a través del Devicetree */
#define GET_LED_SENSOR_DEV() DEVICE_DT_GET_ANY(custom_led_sensor)
static int cmd_led_sensor_info(const struct shell *sh, size_t argc, char **argv)
{
    const struct device *dev = GET_LED_SENSOR_DEV();

    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (dev == NULL) {
        shell_error(sh, "No led-sensor device found in Devicetree");
        return -ENODEV;
    }

    /* El nombre y el estado del dispositivo son impresos */
    shell_print(sh, "Device name: %s", dev->name);
    shell_print(sh, "Ready state: %s", device_is_ready(dev) ? "true" : "false");

    return 0;
}

static int cmd_led_sensor_fetch(const struct shell *sh, size_t argc, char **argv)
{
    const struct device *dev = GET_LED_SENSOR_DEV();
    int err;

    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(dev)) {
        shell_error(sh, "Device is not ready");
        return -ENODEV;
    }

    /* La función fetch del sensor es invocada */
    err = sensor_sample_fetch(dev);
    if (err < 0) {
        shell_error(sh, "Fetch failed with error: %d", err);
    } else {
        shell_print(sh, "Fetch successful. LED state updated.");
    }

    return err;
}

static int cmd_led_sensor_read(const struct shell *sh, size_t argc, char **argv)
{
    const struct device *dev = GET_LED_SENSOR_DEV();
    struct sensor_value val;
    int err;

    ARG_UNUSED(argc);
    ARG_UNUSED(argv);

    if (!device_is_ready(dev)) {
        shell_error(sh, "Device is not ready");
        return -ENODEV;
    }

    /* La función read del sensor es invocada y el resultado es almacenado en 'val' */
    err = sensor_channel_get(dev, SENSOR_CHAN_ALL, &val);
    if (err < 0) {
        shell_error(sh, "Read failed with error: %d", err);
    } else {
        shell_print(sh, "Read successful. val1 = %d, val2 = %d", val.val1, val.val2);
    }

    return err;
}

/* * Los subcomandos son agrupados y vinculados a sus respectivas funciones.
 * La sintaxis es: SHELL_CMD(nombre_comando, opciones, descripcion, funcion_manejadora)
 */
SHELL_STATIC_SUBCMD_SET_CREATE(sub_led_sensor,
    SHELL_CMD(fetch, NULL, "Calls sensor_sample_fetch()", cmd_led_sensor_fetch),
    SHELL_CMD(read, NULL, "Calls sensor_channel_get() and prints the result", cmd_led_sensor_read),
    SHELL_CMD(info, NULL, "Prints the device name and ready state", cmd_led_sensor_info),
    SHELL_SUBCMD_SET_END
);

/* * El comando raíz (sensor_led) es registrado en el sistema.
 */
SHELL_CMD_REGISTER(sensor_led, &sub_led_sensor, "LED Sensor Shell Commands", NULL);

#endif /* CONFIG_SHELL */