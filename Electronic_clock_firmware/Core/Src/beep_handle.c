#include <string.h>
#include <stdlib.h>

#include "main.h"
#include "beep_handle.h"

struct _beep_data
{
	unsigned char is_open;
	unsigned int current_count;
};

struct _beep_data beep_data = {0};

static void beep_en ( unsigned char en )
{
	if ( en > 0 )
	{
		HAL_GPIO_WritePin ( MCU_BEEP_GPIO_Port, MCU_BEEP_Pin, GPIO_PIN_SET );
	}
	else
	{
		HAL_GPIO_WritePin ( MCU_BEEP_GPIO_Port, MCU_BEEP_Pin, GPIO_PIN_RESET );
	}
}

int beep_sound ( unsigned int delay_ms )
{
	if ( delay_ms > 0 )
	{
		beep_en ( 1 );
		beep_data.is_open = 1;
		beep_data.current_count = delay_ms;

		return 0;
	}

	return -1;
}

void beep_data_handle_per_1ms ( void )
{
	if ( beep_data.is_open > 0 )
	{
		if ( beep_data.current_count > 0 )
		{
			beep_data.current_count--;
			if(beep_data.current_count == 0)
			{
				beep_en(0);
				memset(&beep_data, 0, sizeof(beep_data));
			}
		}
	}
}

