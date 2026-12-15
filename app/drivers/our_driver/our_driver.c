#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

#define DT_DRV_COMPAT our_driver


LOG_MODULE_REGISTER(our_driver, LOG_LEVEL_INF);

static const struct gpio_dt_spec driver_led = GPIO_DT_SPEC_GET(DT_NODELABEL(green_led), gpios);

static int channel_get_my_impl (const struct device *dev,
								enum sensor_channel chan,
								struct sensor_value *val) {
	gpio_pin_set_dt(&driver_led, 0);
	LOG_INF("Hello From Channel Get, channel %d", chan);
	return 0;
}

/**
 * @typedef sensor_sample_fetch_t
 * @brief Callback API for fetching data from a sensor
 *
 * See sensor_sample_fetch() for argument description
 */
static int sample_fetch_my_impl(const struct device *dev,
								enum sensor_channel chan) {
	gpio_pin_set_dt(&driver_led, 1);
	LOG_INF("sample fetch called");
	return 0;
}



static DEVICE_API(sensor, api_luk) = {
	.channel_get = channel_get_my_impl,
	.sample_fetch = sample_fetch_my_impl,
};


static int init(const struct device* dev) {
	if (!gpio_is_ready_dt(&driver_led)) return -1;

    if (!gpio_pin_configure_dt(&driver_led, GPIO_OUTPUT_ACTIVE))
		return -1;
	LOG_INF("Device Initialized!");
	return 0;
}
DEVICE_DT_INST_DEFINE(0, init, NULL, NULL, NULL, POST_KERNEL, 80, &api_luk);