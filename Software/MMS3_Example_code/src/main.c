/* SPDX-License-Identifier: MIT */
/*
 * MMS3 Hat Relay example.
 *
 * Switches the 5 relays (K1..K5) one after another, like a running light.
 * Only ONE relay is on at a time: each relay draws ~80 mA from 5 V and the
 * chainbus budget is 125 mA per HAT.
 */
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define STEP_MS 1000

static const struct gpio_dt_spec relays[] = {
    GPIO_DT_SPEC_GET(DT_ALIAS(relay1), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(relay2), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(relay3), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(relay4), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(relay5), gpios),
};
#define RELAY_COUNT ARRAY_SIZE(relays)

int main(void) {
    int ret;

    for (size_t i = 0; i < RELAY_COUNT; i++) {
        if (!gpio_is_ready_dt(&relays[i])) {
            LOG_ERR("Relay expander %s is not ready", relays[i].port->name);
            return 0;
        }
        ret = gpio_pin_configure_dt(&relays[i], GPIO_OUTPUT_INACTIVE);
        if (ret < 0) {
            LOG_ERR("Error %d: failed to configure relay K%u", ret, i + 1);
            return 0;
        }
    }
    LOG_INF("Relay HAT ready, %u relays", RELAY_COUNT);

    size_t active = 0;
    while (1) {
        for (size_t i = 0; i < RELAY_COUNT; i++) {
            ret = gpio_pin_set_dt(&relays[i], i == active);
            if (ret < 0) {
                LOG_ERR("Error %d: failed to set relay K%u", ret, i + 1);
            }
        }
        LOG_INF("Relay K%u ON", active + 1);

        active = (active + 1) % RELAY_COUNT;
        k_msleep(STEP_MS);
    }
}
