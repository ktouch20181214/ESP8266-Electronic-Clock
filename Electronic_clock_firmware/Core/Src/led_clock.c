#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "rtc.h"

#include "common.h"
#include "beep_handle.h"
#include "input.h"
#include "led_dis.h"
#include "led_clock.h"

#define DIS_TYPE_TIMEOUT    60000

#define CLOCK_DIS_TIME      0
#define CLOCK_DIS_YEAR      1
#define CLOCK_DIS_DATE      2
#define CLOCK_DIS_SECOND    3

#define KEY_SET             0
#define KEY_SEL             1
#define KEY_S1              2
#define KEY_S2              3

struct _clock_data
{
	unsigned char second_point_flag;
	unsigned int last_dis_time_time;
	unsigned int last_dis_pont_time;
	unsigned int last_dis_type_time;

	unsigned char dis_type;

	unsigned char is_setting;
	unsigned char set_index;

	unsigned char date_time_changed;
	unsigned char need_refresh;

	unsigned char is_24hour;

	RTC_TimeTypeDef sTime;
	RTC_DateTypeDef sDate;

};
struct _clock_data clock_data = {0};

static int clock_set_time ( void )
{
	if ( HAL_RTC_SetTime ( &hrtc, &clock_data.sTime, RTC_FORMAT_BCD ) != HAL_OK )
	{
		return -1;
	}

	if ( HAL_RTC_SetDate ( &hrtc, &clock_data.sDate, RTC_FORMAT_BCD ) != HAL_OK )
	{
		return -2;
	}

	return 0;
}

static void clock_set_flash_handle ( void )
{
	if ( clock_data.dis_type == CLOCK_DIS_YEAR )
	{
		clock_data.set_index = 0;
		led_dis_flash ( 0x0f, 500 );
	}
	else if ( clock_data.dis_type == CLOCK_DIS_DATE )
	{
		if ( clock_data.set_index == 0 )
		{
			led_dis_flash ( 0x0c, 500 );
		}
		else if ( clock_data.set_index == 1 )
		{
			led_dis_flash ( 0x03, 500 );
		}
	}
	else if ( clock_data.dis_type == CLOCK_DIS_SECOND )
	{
		clock_data.set_index = 0;
		led_dis_flash ( 0x0f, 500 );
	}
	else
	{
		if ( clock_data.set_index == 0 )
		{
			led_dis_flash ( 0x0c, 500 );
		}
		else if ( clock_data.set_index == 1 )
		{
			led_dis_flash ( 0x03, 500 );
		}
	}
}

static void clock_add_dec_handle ( unsigned char is_add )
{
	unsigned int tmp_data = 0;
	if ( clock_data.dis_type == CLOCK_DIS_YEAR )
	{
		if ( clock_data.set_index == 0 )
		{
			tmp_data = bcd2dec ( clock_data.sDate.Year );
			if ( is_add > 0 )
			{
				tmp_data++;
			}
			else
			{
				if ( tmp_data > 0 )
				{
					tmp_data--;
				}
			}
			clock_data.sDate.Year = dec2bcd ( tmp_data );
		}
	}
	else if ( clock_data.dis_type == CLOCK_DIS_DATE )
	{
		if ( clock_data.set_index == 0 )
		{
			tmp_data = bcd2dec ( clock_data.sDate.Month );
			if ( is_add > 0 )
			{
				tmp_data++;
				if ( tmp_data > 12 )
				{
					tmp_data = 1;
				}
			}
			else
			{
				if ( tmp_data > 1 )
				{
					tmp_data--;
				}
				else
				{
					tmp_data = 12;
				}
			}
			clock_data.sDate.Month = dec2bcd ( tmp_data );
		}
		else if ( clock_data.set_index == 1 )
		{
			tmp_data = bcd2dec ( clock_data.sDate.Date );
			if ( is_add > 0 )
			{
				tmp_data++;
				if ( tmp_data > 31 )
				{
					tmp_data = 0;
				}
			}
			else
			{
				if ( tmp_data > 0 )
				{
					tmp_data--;
				}
				else
				{
					tmp_data = 31;
				}
			}
			clock_data.sDate.Date = dec2bcd ( tmp_data );
		}
	}
	else if ( clock_data.dis_type == CLOCK_DIS_SECOND )
	{
		if ( clock_data.set_index == 0 )
		{
			tmp_data = bcd2dec ( clock_data.sTime.Seconds );
			if ( is_add > 0 )
			{
				tmp_data++;
				if ( tmp_data > 59 )
				{
					tmp_data = 0;
				}
			}
			else
			{
				if ( tmp_data > 0 )
				{
					tmp_data--;
				}
				else
				{
					tmp_data = 59;
				}
			}
			clock_data.sTime.Seconds = dec2bcd ( tmp_data );
		}
	}
	else
	{
		if ( clock_data.set_index == 0 )
		{
			tmp_data = bcd2dec ( clock_data.sTime.Hours );
			if ( is_add > 0 )
			{
				tmp_data++;
				if ( tmp_data > 23 )
				{
					tmp_data = 0;
				}
			}
			else
			{
				if ( tmp_data > 0 )
				{
					tmp_data--;
				}
				else
				{
					tmp_data = 23;
				}
			}
			clock_data.sTime.Hours = dec2bcd ( tmp_data );
		}
		else if ( clock_data.set_index == 1 )
		{
			tmp_data = bcd2dec ( clock_data.sTime.Minutes );
			if ( is_add > 0 )
			{
				tmp_data++;
				if ( tmp_data > 59 )
				{
					tmp_data = 0;
				}
			}
			else
			{
				if ( tmp_data > 0 )
				{
					tmp_data--;
				}
				else
				{
					tmp_data = 59;
				}
			}
			clock_data.sTime.Minutes = dec2bcd ( tmp_data );
		}
	}
}

int clock_dis_handle ( void )
{
	unsigned int tmp_value_dec = 0;
	unsigned int tmp_value_hex = 0;
//	static unsigned char last_hour = 255;

	RTC_TimeTypeDef sTime = {0};
	RTC_DateTypeDef sDate = {0};

	if ( time_after ( get_jiffies(), clock_data.last_dis_time_time + HZ ) || ( clock_data.need_refresh > 0 ) )
	{
		clock_data.last_dis_time_time = get_jiffies();
		clock_data.need_refresh = 0;

		if ( clock_data.is_setting == 0 )
		{
			HAL_RTC_GetTime ( &hrtc, &sTime, RTC_FORMAT_BCD );
			HAL_RTC_GetDate ( &hrtc, &sDate, RTC_FORMAT_BCD );

			memcpy ( &clock_data.sTime, &sTime, sizeof ( sTime ) );
			memcpy ( &clock_data.sDate, &sDate, sizeof ( sDate ) );
#if 0
			if ( clock_data.sTime.Seconds >= 0x30 )
			{
				if ( last_hour != clock_data.sTime.Hours )
				{
					last_hour = clock_data.sTime.Hours;

					if ( clock_data.sTime.Hours == 0x00 )
					{
						clock_data.sTime.Seconds = 0x24;
						clock_set_time();
					}
				}
			}
#endif			
		}

		if ( clock_data.dis_type == CLOCK_DIS_YEAR )
		{
			tmp_value_dec = 1970 + bcd2dec ( clock_data.sDate.Year );
			tmp_value_hex = ( dec2bcd ( tmp_value_dec/100 ) << 8 ) + dec2bcd ( tmp_value_dec%100 );
			led_dis_num ( tmp_value_hex, 0 );
		}
		else if ( clock_data.dis_type == CLOCK_DIS_DATE )
		{
			led_dis_num ( ( clock_data.sDate.Month << 8 ) + clock_data.sDate.Date, 0x04 );
		}
		else if ( clock_data.dis_type == CLOCK_DIS_SECOND )
		{
			led_dis_num ( clock_data.sTime.Seconds, 0 );
		}
		else
		{
			if ( clock_data.is_setting == 0 )
			{
				if ( clock_data.is_24hour )
				{
					led_dis_num ( ( clock_data.sTime.Hours << 8 ) + clock_data.sTime.Minutes, 0 );
				}
				else
				{
					tmp_value_dec = bcd2dec ( clock_data.sTime.Hours );
					if ( tmp_value_dec > 12 )
					{
						tmp_value_dec -= 12;
					}

					if ( tmp_value_dec < 10 ) //显示一个数字，另外一个不显示
					{
						led_dis_num ( ( ( dec2bcd ( tmp_value_dec ) + 0xA0 ) << 8 ) + clock_data.sTime.Minutes, 0 );
					}
					else
					{
						led_dis_num ( ( dec2bcd ( tmp_value_dec ) << 8 ) + clock_data.sTime.Minutes, 0 );
					}
				}
			}
			else
			{
				led_dis_num ( ( clock_data.sTime.Hours << 8 ) + clock_data.sTime.Minutes, 0 );
			}
		}
	}

	if ( time_after ( get_jiffies(), clock_data.last_dis_pont_time + HZ_500MS ) )
	{
		if ( ( clock_data.dis_type == CLOCK_DIS_SECOND ) || ( clock_data.dis_type == CLOCK_DIS_TIME ) )
		{
			clock_data.last_dis_pont_time = get_jiffies();

			clock_data.second_point_flag = !clock_data.second_point_flag;
			led_dis_2_point ( clock_data.second_point_flag );
		}
		else
		{
			led_dis_2_point ( 0 );
		}
	}

	if ( get_key_press_value_keep_one_loop ( KEY_SET ) )
	{
		beep_sound ( 5 );
		clock_data.need_refresh = 1; //立即显示

		if ( clock_data.is_setting == 0 )
		{
			clock_data.set_index = 0;
			clock_data.is_setting = 1;

			clock_set_flash_handle();
		}
		else
		{
			clock_data.is_setting = 0;
			if ( clock_data.date_time_changed >0 )
			{
				//修改时间
				clock_data.date_time_changed = 0;
				clock_set_time();
			}
			led_dis_flash ( 0, 0 );
		}
	}
	else if ( get_key_press_value_keep_one_loop ( KEY_SEL ) )
	{
		beep_sound ( 5 );
		clock_data.need_refresh = 1; //立即显示
		clock_data.last_dis_type_time = get_jiffies();

		if ( clock_data.is_setting > 0 )
		{
			if ( clock_data.dis_type == CLOCK_DIS_YEAR )
			{
				clock_data.set_index = 0;
			}
			else if ( clock_data.dis_type == CLOCK_DIS_DATE )
			{
				if ( clock_data.set_index < 2 )
				{
					clock_data.set_index++;
					if ( clock_data.set_index >= 2 )
					{
						clock_data.set_index = 0;
					}
				}
			}
			else if ( clock_data.dis_type == CLOCK_DIS_SECOND )
			{
				clock_data.set_index = 0;
			}
			else
			{
				if ( clock_data.set_index < 2 )
				{
					clock_data.set_index++;
					if ( clock_data.set_index >= 2 )
					{
						clock_data.set_index = 0;
					}
				}
			}

			clock_set_flash_handle();
		}
	}
	else if ( get_key_press_value_keep_one_loop ( KEY_S1 ) ) //+
	{
		beep_sound ( 5 );
		if ( clock_data.is_setting > 0 )
		{
			clock_add_dec_handle ( 1 );
			clock_data.date_time_changed = 1;
			clock_data.need_refresh = 1; //立即显示
		}
		else
		{
			clock_data.is_24hour = !clock_data.is_24hour;
		}
	}
	else if ( get_key_press_value_keep_one_loop ( KEY_S2 ) ) //-
	{
		beep_sound ( 5 );
		clock_data.last_dis_type_time = get_jiffies();
		clock_data.need_refresh = 1; //立即显示

		if ( clock_data.is_setting > 0 )
		{
			clock_add_dec_handle ( 0 );
			clock_data.date_time_changed = 1;
			clock_data.need_refresh = 1; //立即显示
		}
		else
		{
			clock_data.dis_type++;
			if ( clock_data.dis_type > CLOCK_DIS_SECOND )
			{
				clock_data.dis_type = 0;
			}
		}
	}

	if ( clock_data.dis_type != CLOCK_DIS_TIME )
	{
		if ( time_after ( get_jiffies(), clock_data.last_dis_type_time + DIS_TYPE_TIMEOUT ) )
		{
			clock_data.is_setting = 0;
			clock_data.date_time_changed = 0;
			clock_data.dis_type = CLOCK_DIS_TIME;
			led_dis_flash ( 0, 0 );
		}
	}

	return 0;
}

