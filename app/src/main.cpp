#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/sensor.h>

//#define APP_HEARTBEAT_PERIOD_MS 500

#define LED_NODE DT_ALIAS(app_led)

static const struct gpio_dt_spec heartbeatLed = GPIO_DT_SPEC_GET(LED_NODE, gpios);

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);


const struct device* driver = NULL;

namespace {
    void test() {
        driver = DEVICE_DT_GET(DT_NODELABEL(our_driver0));
        struct sensor_value val;
        auto ret = sensor_channel_get(driver, SENSOR_CHAN_AMBIENT_TEMP, &val);
        LOG_INF("Channel ret %d", ret);
    }
}

int main(void)
{
    bool led_state = true;

    test();

//    if (!gpio_is_ready_dt(&heartbeatLed)) return 0;

//    if (gpio_pin_configure_dt(&heartbeatLed, GPIO_OUTPUT_ACTIVE) < 0) return 0;

    while (1) {
        static bool state;

        state = !state;
        if (state)
            sensor_channel_get(driver, SENSOR_CHAN_AMBIENT_TEMP, NULL);
        else
            sensor_sample_fetch(driver);
            
        //gpio_pin_toggle_dt(&heartbeatLed);

        //led_state = !led_state;
        //LOG_INF("LED state: %s", led_state ? "ON" : "OFF");
        k_msleep(CONFIG_APP_HEARTBEAT_PERIOD_MS);
    }
    return 0;
}
