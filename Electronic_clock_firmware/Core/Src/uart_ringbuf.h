#ifndef __UART_RINGBUF_H
#define __UART_RINGBUF_H

#define UART_RX_BUF_SIZE    512

void uart_ringbuf_init(void);
void uart_ringbuf_write(unsigned char data);
int uart_ringbuf_read(unsigned char *buf, int len);
int uart_ringbuf_readline(unsigned char *buf, int max_len, unsigned int timeout_ms);
int uart_ringbuf_find(const char *str);
int uart_ringbuf_available(void);
void uart_ringbuf_flush(void);

#endif
