#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "common.h"
#include "led_dis.h"

#define MAX_LED_LEN             4
#define LED_DIS_SWITCH_COUNT    2

struct _led_dis_data
{
	unsigned int count;
	unsigned char current_index;
	unsigned char num[MAX_LED_LEN];

	unsigned char flash_mask;
	unsigned char flash_open_status;
	unsigned char flash_time;
	unsigned char flash_count;
};
struct _led_dis_data led_dis_data = {0};

static const unsigned int led_ports[] = {MCU_A_Pin, MCU_B_Pin, MCU_C_Pin, MCU_D_Pin,MCU_E_Pin,MCU_F_Pin,MCU_G_Pin,MCU_DOT_Pin};
static const unsigned int led_dis_ports[] = {MCU_DIC4_Pin, MCU_DIC3_Pin, MCU_DIC2_Pin,MCU_DIC1_Pin};
static const unsigned char led_value[] = {0x3f, 0x06, 0x5b, 0x4f, 0x66,
                                          0x6d, 0x7d, 0x07, 0x7f, 0x6f,
                                         0x00}; //最后一个0x00代表不显示

static int led_dis ( unsigned char num, unsigned char dic )
{
	int i = 0;

	/* 消隐：先关闭所有位选，防止切换时鬼影 */
	for ( i=0; i < sizeof ( led_dis_ports ) /sizeof ( led_dis_ports[0] ); i++ )
	{
		HAL_GPIO_WritePin ( GPIOB, led_dis_ports[i], GPIO_PIN_RESET ); //close
	}

	for ( i=0; i<sizeof ( led_ports ) /sizeof ( led_ports[0] ); i++ )
	{
		if ( ( num & BIT ( i ) ) == BIT ( i ) )
		{
			HAL_GPIO_WritePin ( GPIOA, led_ports[i], GPIO_PIN_RESET ); //open
		}
		else
		{
			HAL_GPIO_WritePin ( GPIOA, led_ports[i], GPIO_PIN_SET ); //close
		}
	}

	for ( i=0; i < sizeof ( led_dis_ports ) /sizeof ( led_dis_ports[0] ); i++ )
	{
		if ( dic == i )
		{
			if ( led_dis_data.flash_mask & BIT ( i ) ) //闪烁处理
			{
				if ( led_dis_data.flash_open_status & BIT ( i ) )
				{
					HAL_GPIO_WritePin ( GPIOB, led_dis_ports[i], GPIO_PIN_SET );    //open
				}
				else
				{
					HAL_GPIO_WritePin ( GPIOB, led_dis_ports[i], GPIO_PIN_RESET );    //close
				}
			}
			else
			{
				HAL_GPIO_WritePin ( GPIOB, led_dis_ports[i], GPIO_PIN_SET );    //open
			}
		}
		else
		{
			HAL_GPIO_WritePin ( GPIOB, led_dis_ports[i], GPIO_PIN_RESET ); //close
		}
	}

	return 0;
}

/*
	num 半个字节，代表：0x1234
	point每个位代表是否有小数点

*/
int led_dis_num ( unsigned int num, unsigned char point )
{
	int i= 0;
	unsigned char num_value[MAX_LED_LEN] = {0};

	num_value[0] = num & 0xf;
	num_value[1] = ( num >> 4 ) & 0xf;
	num_value[2] = ( num >> 8 ) & 0xf;
	num_value[3] = ( num >> 12 ) & 0xf;

	for ( i=0; i<MAX_LED_LEN; i++ )
	{
		if ( num_value[i] > sizeof ( led_value ) /sizeof ( led_value[0] ) )
		{
			return -1;
		}
	}

	for ( i=0; i<MAX_LED_LEN; i++ )
	{
		led_dis_data.num[i] = led_value[num_value[i]];
		if ( ( point & BIT ( i ) ) == BIT ( i ) )
		{
			led_dis_data.num[i] |= 0x80;
		}
	}

	return 0;
}

void led_dis_handle_per_1ms ( void )
{
	if ( led_dis_data.count < LED_DIS_SWITCH_COUNT )
	{
		led_dis_data.count++;
	}

	if ( led_dis_data.count >= LED_DIS_SWITCH_COUNT )
	{
		led_dis_data.count = 0;
		led_dis_data.current_index++;
	}

	if ( led_dis_data.current_index > MAX_LED_LEN - 1 )
	{
		led_dis_data.current_index = 0;
	}

	if ( led_dis_data.flash_mask > 0 )
	{
		if ( led_dis_data.flash_count < led_dis_data.flash_time )
		{
			led_dis_data.flash_count++;
		}

		if ( led_dis_data.flash_count >= led_dis_data.flash_time )
		{
			led_dis_data.flash_count = 0;
			led_dis_data.flash_open_status ^= led_dis_data.flash_mask;
		}
	}

	led_dis ( led_dis_data.num[led_dis_data.current_index], led_dis_data.current_index );
}

void led_dis_2_point ( unsigned char en )
{
	if ( en > 0 )
	{
		HAL_GPIO_WritePin ( MCU_DIC5_P_GPIO_Port, MCU_DIC5_P_Pin, GPIO_PIN_RESET );
	}
	else
	{
		HAL_GPIO_WritePin ( MCU_DIC5_P_GPIO_Port, MCU_DIC5_P_Pin, GPIO_PIN_SET );
	}
}

int led_dis_flash ( unsigned char flash_mask, unsigned int flash_time )
{
	if ((flash_mask > 0) && ( flash_time == 0 ))
	{
		return -1;
	}

	led_dis_data.flash_mask = flash_mask;
	led_dis_data.count = 0;
	led_dis_data.flash_open_status = 0;
	led_dis_data.flash_time = flash_time;

	return 0;
}

