#ifndef __LED_DIS__
#define __LED_DIS__

int led_dis_num(unsigned int num, unsigned char point);
void led_dis_2_point ( unsigned char en );
void led_dis_handle_per_1ms ( void );
int led_dis_flash ( unsigned char flash_mask, unsigned int flash_time );

#endif
