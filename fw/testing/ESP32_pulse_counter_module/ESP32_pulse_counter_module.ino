#include "driver/pulse_cnt.h"

#define SIGNAL_PIN 36

pcnt_unit_handle_t pcnt_unit = NULL;
pcnt_channel_handle_t pcnt_channel = NULL;

void setup()
{
    Serial.begin(115200);
    delay(500);

    pcnt_unit_config_t unit_config = {};
    unit_config.low_limit = -32768;
    unit_config.high_limit = 32767;

    ESP_ERROR_CHECK(
        pcnt_new_unit(&unit_config, &pcnt_unit)
    );

    pcnt_chan_config_t chan_config = {};
    chan_config.edge_gpio_num = SIGNAL_PIN;
    chan_config.level_gpio_num = -1;

    ESP_ERROR_CHECK(
        pcnt_new_channel(
            pcnt_unit,
            &chan_config,
            &pcnt_channel
        )
    );

    // Count rising edges
    ESP_ERROR_CHECK(
        pcnt_channel_set_edge_action(
            pcnt_channel,
            PCNT_CHANNEL_EDGE_ACTION_INCREASE,
            PCNT_CHANNEL_EDGE_ACTION_HOLD
        )
    );

    ESP_ERROR_CHECK(pcnt_unit_enable(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));

    Serial.println("PCNT started");
}

void loop()
{
    int count = 0;

    pcnt_unit_clear_count(pcnt_unit);

    delay(1000);

    ESP_ERROR_CHECK(
        pcnt_unit_get_count(pcnt_unit, &count)
    );

    Serial.print("Pulses counted in 1 second: ");
    Serial.println(count);
}
