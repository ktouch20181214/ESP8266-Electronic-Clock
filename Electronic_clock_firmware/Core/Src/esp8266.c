#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "main.h"
#include "usart.h"
#include "rtc.h"
#include "common.h"
#include "uart_ringbuf.h"
#include "esp8266.h"
#include "beep_handle.h"

#define ESP_CMD_TIMEOUT     3000
#define ESP_WIFI_TIMEOUT    15000
#define ESP_SYNC_INTERVAL   1800000UL   /* 30 min */
#define ESP_MAX_RETRY       3

#define WIFI_SSID           "yourwifiname"
#define WIFI_PASS           "yourwifipwd"
#define NTP_SERVER          "pool.ntp.org"
#define TIMEZONE            8

static esp_state_t esp_state = ESP_STATE_INIT;
static esp_state_t esp_next_state = ESP_STATE_INIT;
static unsigned int esp_timer = 0;
static unsigned int esp_delay_target = 0;
static unsigned int retry_count = 0;
static unsigned int last_sync_time = 0;
static int time_synced = 0;
static int wifi_beed_done = 0;
static unsigned char esp_rx_line[256];
static int esp_rx_pos = 0;

static const char *month_str[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                   "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

extern UART_HandleTypeDef huart1;
extern RTC_HandleTypeDef hrtc;

static void esp_send_cmd(const char *cmd)
{
    uart_ringbuf_flush();
    HAL_UART_Transmit(&huart1, (unsigned char *)cmd, strlen(cmd), 1000);
}

static int parse_month(const char *s)
{
    int i = 0;
    for (i = 0; i < 12; i++)
    {
        if (strncmp(s, month_str[i], 3) == 0)
        {
            return i + 1;
        }
    }
    return 0;
}

/*
 * AT+CIPSNTPTIME? response: +CIPSNTPTIME:Mon Aug 08 10:30:00 2022
 * Fields: DayOfWeek Month Day HH:MM:SS Year
 */
static int parse_sntp_time(const char *line)
{
    char *p = NULL;
    int day = 0, month = 0, year = 0, hour = 0, minute = 0, second = 0;
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    p = strstr(line, "+CIPSNTPTIME:");
    if (p == NULL)
        return -1;

    p += 13; /* skip "+CIPSNTPTIME:" */

    /* skip day of week */
    while (*p && *p != ' ') p++;
    while (*p && *p == ' ') p++;

    /* month */
    month = parse_month(p);
    if (month == 0) return -2;
    while (*p && *p != ' ') p++;
    while (*p && *p == ' ') p++;

    /* day */
    day = atoi(p);
    while (*p && *p != ' ') p++;
    while (*p && *p == ' ') p++;

    /* HH:MM:SS */
    hour = atoi(p);
    p = strchr(p, ':');
    if (!p) return -3;
    p++;
    minute = atoi(p);
    p = strchr(p, ':');
    if (!p) return -4;
    p++;
    second = atoi(p);
    while (*p && *p != ' ') p++;
    while (*p && *p == ' ') p++;

    /* year */
    year = atoi(p);

    if (year < 2000 || year > 2099) return -5;
    if (day < 1 || day > 31) return -6;
    if (hour < 0 || hour > 23) return -7;

    sTime.Hours = dec2bcd(hour);
    sTime.Minutes = dec2bcd(minute);
    sTime.Seconds = dec2bcd(second);
    sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime.StoreOperation = RTC_STOREOPERATION_RESET;

    /* Zeller formula for day of week (0=Mon in STM32 RTC) */
    {
        int y = year;
        int m = month;
        int d = day;
        if (m < 3) { m += 12; y--; }
        int w = (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400 + 1) % 7;
        /* w: 0=Sun..6=Sat, convert to RTC: 1=Mon..7=Sun */
        sDate.WeekDay = (w == 0) ? 7 : w;
    }

    sDate.Year = dec2bcd(year - 1970);
    sDate.Month = dec2bcd(month);
    sDate.Date = dec2bcd(day);

    HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD);
    HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD);

    return 0;
}

void esp8266_init(void)
{
    uart_ringbuf_init();
    esp_state = ESP_STATE_INIT;
    esp_timer = get_jiffies();
    retry_count = 0;
    time_synced = 0;
    last_sync_time = 0;
    esp_rx_pos = 0;
}

void esp8266_trigger_sync(void)
{
    if (esp_state == ESP_STATE_IDLE || esp_state == ESP_STATE_DONE)
    {
        esp_state = ESP_STATE_INIT;
        retry_count = 0;
    }
}

esp_state_t esp8266_get_state(void)
{
    return esp_state;
}

int esp8266_is_time_synced(void)
{
    return time_synced;
}

void esp8266_process(void)
{
    switch (esp_state)
    {
    case ESP_STATE_INIT:
        if (time_after(get_jiffies(), esp_timer + 500))
        {
            esp_timer = get_jiffies();
            esp_send_cmd("AT\r\n");
            esp_timer = get_jiffies();
            esp_state = ESP_STATE_AT_WAIT;
        }
        break;

    case ESP_STATE_AT_WAIT:
        if (uart_ringbuf_find("OK"))
        {
            esp_state = ESP_STATE_SET_MODE;
            retry_count = 0;
        }
        else if (uart_ringbuf_find("ERROR"))
        {
            retry_count++;
            if (retry_count >= ESP_MAX_RETRY)
                esp_state = ESP_STATE_ERROR;
            else
                esp_state = ESP_STATE_INIT;
        }
        else if (time_after(get_jiffies(), esp_timer + ESP_CMD_TIMEOUT))
        {
            retry_count++;
            if (retry_count >= ESP_MAX_RETRY)
                esp_state = ESP_STATE_ERROR;
            else
                esp_state = ESP_STATE_INIT;
        }
        break;

    case ESP_STATE_SET_MODE:
        esp_send_cmd("AT+CWMODE=1\r\n");
        esp_timer = get_jiffies();
        esp_state = ESP_STATE_SET_MODE_WAIT;
        break;

    case ESP_STATE_SET_MODE_WAIT:
        if (uart_ringbuf_find("OK"))
        {
            esp_state = ESP_STATE_WIFI_CONN;
        }
        else if (uart_ringbuf_find("ERROR"))
        {
            esp_state = ESP_STATE_ERROR;
        }
        else if (time_after(get_jiffies(), esp_timer + ESP_CMD_TIMEOUT))
        {
            esp_state = ESP_STATE_ERROR;
        }
        break;

    case ESP_STATE_WIFI_CONN:
    {
        char cmd[128] = {0};
        sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_SSID, WIFI_PASS);
        esp_send_cmd(cmd);
        esp_state = ESP_STATE_WIFI_WAIT;
        esp_timer = get_jiffies();
        break;
    }

    case ESP_STATE_WIFI_WAIT:
        if (uart_ringbuf_find("WIFI GOT IP") || uart_ringbuf_find("OK"))
        {
            if (!wifi_beed_done)
            {
                beep_sound(100);
                wifi_beed_done = 1;
            }
            uart_ringbuf_flush();
            /* 等待10秒�?�ESP8266稳定后再配置SNTP */
            esp_delay_target = get_jiffies() + 10000;
            esp_next_state = ESP_STATE_SNTP_CFG;
            esp_state = ESP_STATE_DELAY;
        }
        else if (uart_ringbuf_find("ERROR") || uart_ringbuf_find("FAIL"))
        {
            retry_count++;
            if (retry_count >= ESP_MAX_RETRY)
                esp_state = ESP_STATE_ERROR;
            else
                esp_state = ESP_STATE_WIFI_CONN;
        }
        else if (time_after(get_jiffies(), esp_timer + ESP_WIFI_TIMEOUT))
        {
            retry_count++;
            if (retry_count >= ESP_MAX_RETRY)
                esp_state = ESP_STATE_ERROR;
            else
                esp_state = ESP_STATE_WIFI_CONN;
        }
        break;

    case ESP_STATE_SNTP_CFG:
    {
        char cmd[128] = {0};
        sprintf(cmd, "AT+CIPSNTPCFG=1,%d,\"%s\"\r\n", TIMEZONE, NTP_SERVER);
        esp_send_cmd(cmd);
        esp_timer = get_jiffies();
        esp_state = ESP_STATE_SNTP_WAIT;
        break;
    }

    case ESP_STATE_SNTP_WAIT:
        if (uart_ringbuf_find("OK"))
        {
            esp_delay_target = get_jiffies() + 5000; /* wait 5s for SNTP sync */
            esp_next_state = ESP_STATE_QUERY_TIME;
            esp_state = ESP_STATE_DELAY;
        }
        else if (uart_ringbuf_find("ERROR"))
        {
            esp_state = ESP_STATE_ERROR;
        }
        else if (time_after(get_jiffies(), esp_timer + ESP_CMD_TIMEOUT))
        {
            esp_state = ESP_STATE_ERROR;
        }
        break;

    case ESP_STATE_DELAY:
        if (time_after(get_jiffies(), esp_delay_target))
        {
            esp_state = esp_next_state;
        }
        break;

    case ESP_STATE_QUERY_TIME:
        esp_send_cmd("AT+CIPSNTPTIME?\r\n");
        esp_timer = get_jiffies();
        esp_rx_pos = 0;
        memset(esp_rx_line, 0, sizeof(esp_rx_line));
        esp_state = ESP_STATE_LINE_WAIT;
        break;

    case ESP_STATE_LINE_WAIT:
        /* non-blocking: read one byte per call to avoid blocking LED refresh */
        while (uart_ringbuf_available() > 0)
        {
            unsigned char ch = 0;
            uart_ringbuf_read(&ch, 1);
            if (esp_rx_pos < (int)sizeof(esp_rx_line) - 1)
            {
                esp_rx_line[esp_rx_pos++] = ch;
                esp_rx_line[esp_rx_pos] = '\0';
            }
            /* check for complete line */
            if (esp_rx_pos >= 2 &&
                esp_rx_line[esp_rx_pos - 1] == '\n' &&
                esp_rx_line[esp_rx_pos - 2] == '\r')
            {
                if (strstr((char *)esp_rx_line, "+CIPSNTPTIME:") != NULL)
                {
                    esp_state = ESP_STATE_SET_RTC;
                    return;
                }
                /* 检测ERROR响应，加速回退到完整初始化 */
                if (strstr((char *)esp_rx_line, "ERROR") != NULL)
                {
                    esp_state = ESP_STATE_ERROR;
                    return;
                }
                /* not the line we want, reset and keep reading */
                esp_rx_pos = 0;
                memset(esp_rx_line, 0, sizeof(esp_rx_line));
            }
        }
        /* timeout check */
        if (time_after(get_jiffies(), esp_timer + ESP_CMD_TIMEOUT))
        {
            esp_state = ESP_STATE_ERROR;
        }
        break;

    case ESP_STATE_SET_RTC:
        if (parse_sntp_time((char *)esp_rx_line) == 0)
        {
            time_synced = 1;
            last_sync_time = get_jiffies();
            esp_state = ESP_STATE_DONE;
        }
        else if (retry_count < ESP_MAX_RETRY * 2)
        {
            /* SNTP返回1970说明还没同�?�好，延时后重新查�?? */
            retry_count++;
            esp_delay_target = get_jiffies() + 3000;
            esp_next_state = ESP_STATE_QUERY_TIME;
            esp_state = ESP_STATE_DELAY;
        }
        else
        {
            esp_state = ESP_STATE_ERROR;
        }
        break;

    case ESP_STATE_DONE:
        time_synced = 1;
        /* auto re-sync every 30 minutes */
        if (time_after(get_jiffies(), last_sync_time + ESP_SYNC_INTERVAL))
        {
            /* 直接查�??SNTP时间，不走完整初始化流程
             * 如果查�?�失�?(超时/ERROR)，回退到INIT重新连接 */
            esp_state = ESP_STATE_QUERY_TIME;
            retry_count = 0;
        }
        break;

    case ESP_STATE_ERROR:
        retry_count++;
        if (retry_count >= ESP_MAX_RETRY * 2)
        {
            /* give up, retry after interval */
            last_sync_time = get_jiffies() - ESP_SYNC_INTERVAL + 60000; /* retry in 1 min */
            esp_state = ESP_STATE_DONE;
        }
        else
        {
            esp_delay_target = get_jiffies() + 2000;
            esp_state = ESP_STATE_DELAY;
            esp_next_state = ESP_STATE_INIT;
        }
        break;

    default:
        esp_state = ESP_STATE_INIT;
        break;
    }
}
