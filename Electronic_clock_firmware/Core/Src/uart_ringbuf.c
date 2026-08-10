#include <string.h>
#include "uart_ringbuf.h"
#include "common.h"

static unsigned char rx_buf[UART_RX_BUF_SIZE];
static volatile unsigned int rx_head = 0;
static volatile unsigned int rx_tail = 0;

void uart_ringbuf_init(void)
{
    rx_head = 0;
    rx_tail = 0;
}

void uart_ringbuf_write(unsigned char data)
{
    unsigned int next = (rx_head + 1) % UART_RX_BUF_SIZE;
    if (next != rx_tail)
    {
        rx_buf[rx_head] = data;
        rx_head = next;
    }
}

int uart_ringbuf_available(void)
{
    return (rx_head - rx_tail + UART_RX_BUF_SIZE) % UART_RX_BUF_SIZE;
}

int uart_ringbuf_read(unsigned char *buf, int len)
{
    int i = 0;
    while (i < len && rx_tail != rx_head)
    {
        buf[i++] = rx_buf[rx_tail];
        rx_tail = (rx_tail + 1) % UART_RX_BUF_SIZE;
    }
    return i;
}

void uart_ringbuf_flush(void)
{
    rx_tail = rx_head;
}

int uart_ringbuf_find(const char *str)
{
    int len = strlen(str);
    int avail = uart_ringbuf_available();
    int i, j;

    if (avail < len)
        return 0;

    for (i = 0; i <= avail - len; i++)
    {
        int idx = (rx_tail + i) % UART_RX_BUF_SIZE;
        int match = 1;
        for (j = 0; j < len; j++)
        {
            int buf_idx = (idx + j) % UART_RX_BUF_SIZE;
            if (rx_buf[buf_idx] != (unsigned char)str[j])
            {
                match = 0;
                break;
            }
        }
        if (match)
            return 1;
    }
    return 0;
}

int uart_ringbuf_readline(unsigned char *buf, int max_len, unsigned int timeout_ms)
{
    int i = 0;
    unsigned int start = get_jiffies();

    while (i < max_len - 1)
    {
        if (rx_tail != rx_head)
        {
            buf[i] = rx_buf[rx_tail];
            rx_tail = (rx_tail + 1) % UART_RX_BUF_SIZE;
            i++;
            if (i >= 2 && buf[i - 1] == '\n' && buf[i - 2] == '\r')
            {
                break;
            }
        }
        else
        {
            if (timeout_ms > 0 && time_after(get_jiffies(), start + timeout_ms))
            {
                break;
            }
        }
    }
    buf[i] = '\0';
    return i;
}
