#ifndef __ESP8266_H
#define __ESP8266_H

typedef enum
{
    ESP_STATE_INIT = 0,
    ESP_STATE_SET_MODE,
    ESP_STATE_WIFI_CONN,
    ESP_STATE_SNTP_CFG,
    ESP_STATE_IDLE,
    ESP_STATE_QUERY_TIME,
    ESP_STATE_SET_RTC,
    ESP_STATE_DONE,
    ESP_STATE_ERROR,
    ESP_STATE_WIFI_WAIT,
    ESP_STATE_DELAY,
    ESP_STATE_AT_WAIT,
    ESP_STATE_SET_MODE_WAIT,
    ESP_STATE_SNTP_WAIT,
    ESP_STATE_LINE_WAIT,
} esp_state_t;

void esp8266_init(void);
void esp8266_process(void);
esp_state_t esp8266_get_state(void);
int esp8266_is_time_synced(void);
void esp8266_trigger_sync(void);

#endif
